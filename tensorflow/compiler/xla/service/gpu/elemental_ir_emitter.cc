// 2026 - Modified by MetaX Integrated Circuits (Shanghai) Co., Ltd. All Rights Reserved.

/* Copyright 2017 The TensorFlow Authors. All Rights Reserved.

Licensed under the Apache License, Version 2.0 (the "License");
you may not use this file except in compliance with the License.
You may obtain a copy of the License at

    http://www.apache.org/licenses/LICENSE-2.0

Unless required by applicable law or agreed to in writing, software
distributed under the License is distributed on an "AS IS" BASIS,
WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
See the License for the specific language governing permissions and
limitations under the License.
==============================================================================*/

#include "tensorflow/compiler/xla/service/gpu/elemental_ir_emitter.h"

#include <stddef.h>

#include <vector>

#include "tensorflow/tsl/platform/logging.h"
// IWYU pragma: no_include "llvm/IR/Attributes.gen.inc"
// IWYU pragma: no_include "llvm/IR/Intrinsics.gen.inc"
#include "absl/strings/str_cat.h"
#include "absl/strings/string_view.h"
#include "llvm/ADT/APInt.h"
#include "llvm/IR/BasicBlock.h"
#include "llvm/IR/DerivedTypes.h"
#include "llvm/IR/Instructions.h"
#include "llvm/IR/Intrinsics.h"
#include "llvm/IR/Module.h"
#include "llvm/IR/Type.h"
#include "llvm/Support/ModRef.h"
#include "tensorflow/compiler/xla/hlo/ir/hlo_opcode.h"
#include "tensorflow/compiler/xla/literal.h"
#include "tensorflow/compiler/xla/primitive_util.h"
#include "tensorflow/compiler/xla/service/gpu/backend_configs.pb.h"
#include "tensorflow/compiler/xla/service/gpu/mctf_xla_gpu.h"
#include "tensorflow/compiler/xla/service/gpu/target_util.h"
#include "tensorflow/compiler/xla/service/llvm_ir/ir_array.h"
#include "tensorflow/compiler/xla/service/llvm_ir/llvm_loop.h"
#include "tensorflow/compiler/xla/service/llvm_ir/llvm_util.h"
#include "tensorflow/compiler/xla/service/llvm_ir/math_ops.h"
#include "tensorflow/compiler/xla/shape_util.h"
#include "tensorflow/compiler/xla/status_macros.h"
#include "tensorflow/compiler/xla/statusor.h"
#include "tensorflow/compiler/xla/types.h"
#include "tensorflow/compiler/xla/util.h"
#include "tensorflow/compiler/xla/window_util.h"
#include "tensorflow/compiler/xla/xla_data.pb.h"
#include "tensorflow/compiler/xla/hlo/ir/dfs_hlo_visitor_with_default.h"


namespace xla {
namespace gpu {

using absl::StrAppend;
using llvm_ir::IrArray;
using llvm_ir::IrName;
using llvm_ir::SetToFirstInsertPoint;

namespace {
// Returns whether operand is a floating-point literal with the given value.
bool IsFPLiteralWithValue(const HloInstruction* operand, float value) {
  if (operand->opcode() == HloOpcode::kConstant &&
      operand->literal().IsAllFloat(value)) {
    return true;
  }
  return operand->opcode() == HloOpcode::kBroadcast &&
         IsFPLiteralWithValue(operand->operand(0), value);
}

bool IsOnePlusExp(const HloInstruction* operand) {
  if (operand->opcode() != HloOpcode::kAdd ||
      !primitive_util::IsFloatingPointType(
          operand->shape().element_type())) {
    return false;
  }
  return (IsFPLiteralWithValue(operand->operand(0), 1.0f) &&
          operand->operand(1)->opcode() == HloOpcode::kExp) ||
         (IsFPLiteralWithValue(operand->operand(1), 1.0f) &&
          operand->operand(0)->opcode() == HloOpcode::kExp);
}

int RedundantExpLowerBoundOperand(const HloInstruction* maximum) {
  if (!primitive_util::IsFloatingPointType(
          maximum->shape().element_type())) {
    return -1;
  }
  for (int value_operand = 0; value_operand < 2; ++value_operand) {
    const HloInstruction* candidate = maximum->operand(value_operand);
    const HloInstruction* lower_bound = maximum->operand(1 - value_operand);
    if (IsOnePlusExp(candidate) &&
        IsFPLiteralWithValue(lower_bound, 1.0e-7f)) {
      return value_operand;
    }
  }
  return -1;
}
}  // namespace

GpuElementalIrEmitter::GpuElementalIrEmitter(
    const HloModuleConfig& hlo_module_config, llvm::Module* module,
    llvm::IRBuilder<>* b, NestedComputer compute_nested)
    : ElementalIrEmitter(module, b),
      hlo_module_config_(hlo_module_config),
      compute_nested_(std::move(compute_nested)) {
}

StatusOr<llvm::Value *> GpuElementalIrEmitter::EmitDeviceMathCall(
    TargetDeviceFunctionID funcid, absl::Span<llvm::Value *const> operands,
    absl::Span<const PrimitiveType> input_types, PrimitiveType output_type,
    absl::string_view name) {
  if (operands.size() != input_types.size()) {
    return Unimplemented(
        "Bad type: the length of operands and input_types is not equal.");
  }
  // TODO: want to opt in maca.
  bool isVec = operands[0]->getType()->isVectorTy();
  if (isVec) {
    llvm::Type *element_type;
    switch (output_type) {
    case F16:
      element_type = b()->getHalfTy();
      break;
    case F32:
      element_type = b()->getFloatTy();
      break;
    case F64:
      element_type = b()->getDoubleTy();
      break;
    default:
      return Unimplemented("Bad type for device math call: %s",
                           PrimitiveType_Name(output_type));
    };

    llvm::VectorType* vectorType = llvm::dyn_cast<llvm::VectorType>(operands[0]->getType());
    unsigned numElements = vectorType->getArrayNumElements();
    llvm::Value *result =
        llvm::UndefValue::get(llvm::VectorType::get(element_type, numElements, false));
    for (int i = 0; i < numElements; i++) {
      // Device functions dont have f16 math functions, so we convert the
      // operands
      // to f32 before calling the function and then convert the result back to
      // f16.
      bool cast_result_to_fp16 = false;
      std::vector<llvm::Value *> converted_operands;
      std::vector<PrimitiveType> converted_input_types(input_types.begin(),
                                                       input_types.end());

      for (auto operand : operands) {
        // operand
        auto extractVal = b()->CreateExtractElement(operand, i);
        converted_operands.push_back(extractVal);
      }

      PrimitiveType converted_output_type = output_type;

      switch (output_type) {
      case F16:
        cast_result_to_fp16 = true;
        for (int64_t i = 0; i < operands.size(); ++i) {
          if (input_types[i] == F16) {
            converted_operands[i] =
                FPCast(converted_operands[i], b()->getFloatTy());
            converted_input_types[i] = F32;
          }
        }
        converted_output_type = F32;
        [[fallthrough]];
      case F32:
        break;
      case F64:
        break;
      default:
        return Unimplemented("Bad type for device math call: %s",
                             PrimitiveType_Name(converted_output_type));
      }
      const std::string &munged_callee =
          ObtainDeviceFunctionName(funcid, converted_output_type, b());
      llvm::Value *mathRet =
          EmitMathCall(munged_callee, converted_operands, converted_input_types,
                       converted_output_type, name)
              .value();
      if (cast_result_to_fp16) {
        mathRet = FPCast(mathRet, b()->getHalfTy());
      }
      // insert value
      result = b()->CreateInsertElement(result, mathRet, b()->getInt32(i));
    }
    return result;

  } else {
    // Device functions dont have f16 math functions, so we convert the operands
    // to f32 before calling the function and then convert the result back to
    // f16.
    bool cast_result_to_fp16 = false;
    std::vector<llvm::Value *> converted_operands(operands.begin(),
                                                  operands.end());
    std::vector<PrimitiveType> converted_input_types(input_types.begin(),
                                                     input_types.end());
    switch (output_type) {
    case F16:
      cast_result_to_fp16 = true;
      for (int64_t i = 0; i < operands.size(); ++i) {
        if (input_types[i] == F16) {
          converted_operands[i] =
              FPCast(converted_operands[i], b()->getFloatTy());
          converted_input_types[i] = F32;
        }
      }
      output_type = F32;
      [[fallthrough]];
    case F32:
      break;
    case F64:
      break;
    default:
      return Unimplemented("Bad type for device math call: %s",
                           PrimitiveType_Name(output_type));
    }
    const std::string &munged_callee =
        ObtainDeviceFunctionName(funcid, output_type, b());
    llvm::Value *result = EmitMathCall(munged_callee, converted_operands,
                                       converted_input_types, output_type, name)
                              .value();
    if (cast_result_to_fp16) {
      result = FPCast(result, b()->getHalfTy());
    }
    return result;
  }
}

StatusOr<llvm::Value*> GpuElementalIrEmitter::EmitLlvmIntrinsicMathCall(
    const std::string& callee_name, absl::Span<llvm::Value* const> operands,
    absl::Span<const PrimitiveType> input_types, PrimitiveType output_type) {
  // llvm intrinsics differentiate between half/float/double functions via
  // the suffixes ".f16", ".f32" and ".f64".
  std::string munged_callee = callee_name;
  switch (output_type) {
    case F16:
      StrAppend(&munged_callee, ".f16");
      break;
    case F32:
      StrAppend(&munged_callee, ".f32");
      break;
    case F64:
      StrAppend(&munged_callee, ".f64");
      break;
    default:
      return Unimplemented("Bad type for llvm intrinsic math call: %s",
                           PrimitiveType_Name(output_type));
  }
  return EmitMathCall(munged_callee, operands, input_types, output_type);
}

StatusOr<llvm::Value*> GpuElementalIrEmitter::EmitMathCall(
    const std::string& callee_name, absl::Span<llvm::Value* const> operands,
    absl::Span<const PrimitiveType> input_types, PrimitiveType output_type,
    absl::string_view name) {

  std::vector<llvm::Value*> converted_operands(operands.begin(),
                                               operands.end());
  std::vector<PrimitiveType> converted_input_types(input_types.begin(),
                                                   input_types.end());

  llvm::Type* target_type =
      (output_type == F64) ? b()->getDoubleTy() : b()->getFloatTy();


  // According to output type,  convert input type upper to F32 or F64
  for (int i = 0; i < converted_input_types.size(); i++) {
    if (converted_input_types[i] != output_type) {
      converted_operands[i] = b()->CreateFPExt(converted_operands[i], target_type);
      converted_input_types[i] = output_type;
    }
  }

  // Binary math functions transform are of type [T] -> T.
  for (PrimitiveType input_type : converted_input_types) {
    if (output_type != input_type) {
      return Unimplemented("Input type != output type: %s != %s",
                           PrimitiveType_Name(input_type),
                           PrimitiveType_Name(output_type));
    }
  }

  return EmitDeviceFunctionCall(callee_name, converted_operands, converted_input_types, output_type,
                                llvm::AttrBuilder(b()->getContext())
                                    .addMemoryAttr(llvm::MemoryEffects::none())
                                    .addAttribute(llvm::Attribute::NoUnwind),
                                b(), name);
}

llvm_ir::IrArray::Index GpuElementalIrEmitter::GetSourceIndexOfBitcast(
    const llvm_ir::IrArray::Index& index, const HloInstruction* hlo) {
  Shape shape = hlo->shape();
  Shape operand_shape = hlo->operand(0)->shape();

  // Decode the layout of the shape from the Protobugs attached to
  // backend_config_.
  BitcastBackendConfig bitcast_config;
  CHECK(bitcast_config.ParseFromString(hlo->raw_backend_config_string()));

  *shape.mutable_layout() =
      xla::Layout::CreateFromProto(bitcast_config.result_layout());
  *operand_shape.mutable_layout() =
      xla::Layout::CreateFromProto(bitcast_config.source_layout());
  return index.SourceIndexOfBitcast(shape, operand_shape, b());
}

StatusOr<llvm::Value*> GpuElementalIrEmitter::EmitFloatBinaryOp(
    const HloInstruction* op, llvm::Value* lhs_value, llvm::Value* rhs_value) {
  PrimitiveType lhs_input_type = op->operand(0)->shape().element_type();
  PrimitiveType rhs_input_type = op->operand(1)->shape().element_type();
  PrimitiveType output_type = op->shape().element_type();
  HloOpcode opcode = op->opcode();

  if (opcode == HloOpcode::kMaximum) {
    int value_operand = RedundantExpLowerBoundOperand(op);
    if (value_operand >= 0 &&
        !hlo_module_config_.debug_options().xla_gpu_enable_fast_min_max()) {
      return value_operand == 0 ? lhs_value : rhs_value;
    }
  }

  if (hlo_module_config_.debug_options().xla_gpu_enable_fast_min_max() &&
      (opcode == HloOpcode::kMaximum || opcode == HloOpcode::kMinimum)) {
    return llvm_ir::EmitCallToIntrinsic(
        opcode == HloOpcode::kMaximum ? llvm::Intrinsic::maxnum
                                      : llvm::Intrinsic::minnum,
        {lhs_value, rhs_value}, {lhs_value->getType()}, b());
  }

  switch (op->opcode()) {
    case HloOpcode::kRemainder: {
      return EmitDeviceMathCall(TargetDeviceFunctionID::kFmod,
                                {lhs_value, rhs_value},
                                {lhs_input_type, rhs_input_type}, output_type);
    }
    case HloOpcode::kPower: {
      return EmitPowerOp(op, lhs_value, rhs_value);
    }
    default:
      return ElementalIrEmitter::EmitFloatBinaryOp(op, lhs_value, rhs_value);
  }
}

StatusOr<llvm::Value*> GpuElementalIrEmitter::EmitPowerOp(
    const HloInstruction* op, llvm::Value* lhs_value, llvm::Value* rhs_value) {
  CHECK_EQ(op->opcode(), HloOpcode::kPower);
  PrimitiveType lhs_input_type = op->operand(0)->shape().element_type();
  PrimitiveType rhs_input_type = op->operand(1)->shape().element_type();
  PrimitiveType output_type = op->shape().element_type();
  return EmitDeviceMathCall(TargetDeviceFunctionID::kPow,
                            {lhs_value, rhs_value},
                            {lhs_input_type, rhs_input_type}, output_type);
}

StatusOr<llvm::Value*> GpuElementalIrEmitter::EmitLog(PrimitiveType prim_type,
                                                      llvm::Value* value) {
  return EmitDeviceMathCall(TargetDeviceFunctionID::kLog, {value}, {prim_type},
                            prim_type);
}

StatusOr<llvm::Value*> GpuElementalIrEmitter::EmitLog1p(PrimitiveType prim_type,
                                                        llvm::Value* value) {
  return EmitDeviceMathCall(TargetDeviceFunctionID::kLog1p, {value},
                            {prim_type}, prim_type);
}

StatusOr<llvm::Value*> GpuElementalIrEmitter::EmitSin(PrimitiveType prim_type,
                                                      llvm::Value* value) {
  return EmitDeviceMathCall(TargetDeviceFunctionID::kSin, {value}, {prim_type},
                            prim_type);
}

StatusOr<llvm::Value*> GpuElementalIrEmitter::EmitCos(PrimitiveType prim_type,
                                                      llvm::Value* value) {
  return EmitDeviceMathCall(TargetDeviceFunctionID::kCos, {value}, {prim_type},
                            prim_type);
}

StatusOr<llvm::Value*> GpuElementalIrEmitter::EmitTan(PrimitiveType prim_type,
                                                      llvm::Value* value) {
  return EmitDeviceMathCall(TargetDeviceFunctionID::kTan, {value}, {prim_type},
                            prim_type);
}

StatusOr<llvm::Value*> GpuElementalIrEmitter::EmitExp(
    PrimitiveType prim_type, llvm::Value* value, absl::string_view /*name*/) {
  return EmitDeviceMathCall(TargetDeviceFunctionID::kExp, {value}, {prim_type},
                            prim_type);
}

StatusOr<llvm::Value*> GpuElementalIrEmitter::EmitExpm1(PrimitiveType prim_type,
                                                        llvm::Value* value) {
  return EmitDeviceMathCall(TargetDeviceFunctionID::kExpm1, {value},
                            {prim_type}, prim_type);
}

StatusOr<llvm::Value*> GpuElementalIrEmitter::EmitPow(PrimitiveType prim_type,
                                                      llvm::Value* lhs,
                                                      llvm::Value* rhs,
                                                      absl::string_view name) {
  return EmitDeviceMathCall(TargetDeviceFunctionID::kPow, {lhs, rhs},
                            {prim_type, prim_type}, prim_type, name);
}

StatusOr<llvm::Value*> GpuElementalIrEmitter::EmitSqrt(PrimitiveType prim_type,
                                                       llvm::Value* value) {
  return EmitDeviceMathCall(TargetDeviceFunctionID::kSqrt, {value}, {prim_type},
                            prim_type);
}

StatusOr<llvm::Value*> GpuElementalIrEmitter::EmitRsqrt(PrimitiveType prim_type,
                                                        llvm::Value* value) {
  return EmitDeviceMathCall(TargetDeviceFunctionID::kRsqrt, {value},
                            {prim_type}, prim_type);
}

StatusOr<llvm::Value*> GpuElementalIrEmitter::EmitAtan2(
    PrimitiveType prim_type, llvm::Value* lhs, llvm::Value* rhs,
    absl::string_view name) {
  return EmitDeviceMathCall(TargetDeviceFunctionID::kAtan2, {lhs, rhs},
                            {prim_type, prim_type}, prim_type, name);
}

StatusOr<llvm::Value*> GpuElementalIrEmitter::EmitTanh(PrimitiveType prim_type,
                                                       llvm::Value* value) {
  // When F64 is being requested, assume performance is less important and use
  // the more numerically precise tanh function.
  if (prim_type == F64) {
    return EmitDeviceMathCall(TargetDeviceFunctionID::kTanh, {value},
                              {prim_type}, prim_type);
  }

  // Emit a fast approximation of tanh instead of calling __nv_tanh.
  // __nv_tanh is particularly bad because it contains branches, thus
  // preventing LLVM's load-store vectorizer from working its magic across a
  // function which contains tanh calls.
  //
  // This routine isn't numerically precise, but it's good enough for ML.

  llvm::Value* input = value;
  if (prim_type == F16) {
    // cast half to float，cast <N x half> to <N x float>
    input = llvm_ir::FPCastPreservingVectorShape(value, b()->getFloatTy(), b());
  }
  llvm::Type* type = input->getType();

  // If |value| >= kMaxValue, tanh() is set to -1.0 or 1.0.
  constexpr double kMaxValue = 20.0;
  auto max_value = llvm::ConstantFP::get(type, kMaxValue);
  llvm::Value* abs_value =
      llvm_ir::EmitCallToIntrinsic(llvm::Intrinsic::fabs, {input}, {type}, b());

  llvm::Value* fast_tanh = llvm_ir::EmitFastTanh(b(), input);
  auto one = llvm::ConstantFP::get(type, 1.0);
  auto one_with_sign = llvm_ir::EmitCallToIntrinsic(llvm::Intrinsic::copysign,
                                                    {one, input}, {type}, b());
  return FPCast(Select(FCmpULT(abs_value, max_value), fast_tanh, one_with_sign),
                value->getType(), "tanh");
}

StatusOr<llvm::Value*> GpuElementalIrEmitter::EmitComplexAbs(
    PrimitiveType prim_type, llvm::Value* value) {
  return EmitDeviceMathCall(TargetDeviceFunctionID::kHypot,
                            {EmitExtractReal(value), EmitExtractImag(value)},
                            {prim_type, prim_type}, prim_type);
}

llvm::Value* GpuElementalIrEmitter::EmitThreadId() {
  llvm::Value* block_id = IntCast(
      EmitCallToTargetIntrinsic(TargetIntrinsicID::kBlockIdx, {}, {}, b()),
      b()->getIntNTy(128), /*isSigned=*/true, "block.id");
  llvm::Value* thread_id_in_block = IntCast(
      EmitCallToTargetIntrinsic(TargetIntrinsicID::kThreadIdx, {}, {}, b()),
      b()->getIntNTy(128), /*isSigned=*/true, "thread.id");
  llvm::Value* threads_per_block = IntCast(
      EmitCallToTargetIntrinsic(TargetIntrinsicID::kBlockDimx, {}, {}, b()),
      b()->getIntNTy(128), /*isSigned=*/true, "threads_per_block");
  return NSWAdd(NSWMul(block_id, threads_per_block), thread_id_in_block);
}

static bool enable_concat_opt = [] {
  if (auto dis = std::getenv("MCTF_DISABLE_CONCAT_OPT"); dis && dis[0]) {
    return false;
  }
  return true;
}();


static bool enable_pad_opt = [] {
  if (auto dis = std::getenv("MCTF_DISABLE_PAD_OPT"); dis && dis[0]) {
    return false;
  }
  return true;
}();


struct DeferredVectorLoadInfo {
  llvm::Value* base_gep = nullptr;
  llvm::Type* base_type = nullptr;
  int64_t vector_size = 0;
  std::vector<llvm::Instruction*> instructions_to_erase;
};

struct ConcatOperandEmission {
  const HloInstruction* operand;
  int64_t start_offset;
  std::vector<int64_t> uniform_operand_indices;
};

bool rewrite_load_for_aligned_vector(DeferredVectorLoadInfo& load_info,
                                     llvm::Value* value) {
  if (llvm::LoadInst* load_inst = llvm::dyn_cast<llvm::LoadInst>(value)) {
    // get GEP inst
    llvm::GetElementPtrInst* load_gep =
        llvm::dyn_cast<llvm::GetElementPtrInst>(load_inst->getPointerOperand());
    if (load_gep == nullptr) {
      return false;
    }

    load_info.base_type = value->getType();
    load_info.base_gep = load_gep;
    load_info.instructions_to_erase.clear();
    load_info.instructions_to_erase.push_back(load_inst);
    load_info.vector_size = 1;

    return true;
  }
  return false;
}

bool rewrite_load_for_misaligned_vector(DeferredVectorLoadInfo& load_info,
                                        llvm::Value* value) {
  llvm::FixedVectorType* vector_type =
      llvm::dyn_cast<llvm::FixedVectorType>(value->getType());
  if (vector_type == nullptr) {
    return false;
  }

  llvm::Type* base_type = vector_type->getElementType();
  int vector_size = vector_type->getNumElements();

  std::vector<llvm::Instruction*> instructions_to_erase;

  int64_t expected_index = vector_size - 1;


  llvm::Value* base_gep = nullptr;
  llvm::Value* current = value;
  while (llvm::InsertElementInst* insert =
             llvm::dyn_cast<llvm::InsertElementInst>(current)) {
    llvm::ConstantInt* index_const =
        llvm::dyn_cast<llvm::ConstantInt>(insert->getOperand(2));
    if (index_const == nullptr ||
        index_const->getSExtValue() != expected_index) {
      return false;
    }
    expected_index--;

    // get load inst
    llvm::LoadInst* load =
        llvm::dyn_cast<llvm::LoadInst>(insert->getOperand(1));
    if (load == nullptr) {
      return false;
    }

    // get GEP inst
    llvm::Value* load_ptr = load->getPointerOperand();
    llvm::GetElementPtrInst* load_gep =
        llvm::dyn_cast<llvm::GetElementPtrInst>(load_ptr);
    if (load_gep == nullptr) {
      return false;
    }

    if (!base_gep) {
      base_gep = load_gep->getPointerOperand();
    }

    instructions_to_erase.push_back(insert);
    instructions_to_erase.push_back(load);
    instructions_to_erase.push_back(load_gep);
    current = insert->getOperand(0);
  }

  if (instructions_to_erase.size() == 0) {
    return false;
  }

  load_info.base_gep = base_gep;
  load_info.base_type = base_type;
  load_info.vector_size = vector_size;
  load_info.instructions_to_erase = std::move(instructions_to_erase);

  return true;
}

llvm::Value* gen_deferred_load(
    llvm::IRBuilder<>* builder, llvm::Type* actual_data_type,
    llvm::Value* concat_index, llvm::Value* end_val, llvm::Value* in_range,
    llvm::Value* pre_load_ptr, llvm::Value* pre_index_start_val,
    llvm::Value* pre_load_in_range, llvm::Value* retval_for_write,
    const DeferredVectorLoadInfo& defered_load_info) {
  llvm::Value* gernerated_load;
  if (defered_load_info.vector_size > 1) {
    gernerated_load = llvm::UndefValue::get(llvm::VectorType::get(
        defered_load_info.base_type, defered_load_info.vector_size, false));

    for (int i = 0; i < defered_load_info.vector_size; i++) {
      llvm::Value* each_address = builder->CreateGEP(
          defered_load_info.base_type, pre_load_ptr, builder->getInt32(i));
      llvm::LoadInst* load =
          builder->CreateLoad(defered_load_info.base_type, each_address);
      gernerated_load = builder->CreateInsertElement(gernerated_load, load,
                                                     builder->getInt32(i));
    }
  } else {
    gernerated_load = builder->CreateLoad(actual_data_type, pre_load_ptr);
  }

  llvm::Value* in_range_local = pre_load_in_range;
  if (in_range_local == nullptr) {
    in_range_local =
        pre_index_start_val
            ? builder->CreateAnd(
                  builder->CreateICmpUGE(concat_index, pre_index_start_val),
                  builder->CreateICmpULT(concat_index, end_val))
            : in_range;
  }
  return retval_for_write
             ? builder->CreateSelect(in_range_local, gernerated_load,
                                     retval_for_write)
             : gernerated_load;
}

bool should_concat_hlo_be_flatten(const HloInstruction* hlo) {
  std::vector<const HloInstruction*> worklist;
  std::vector<const HloInstruction*> visited;

  for (const HloInstruction* operand : hlo->operands()) {
    worklist.push_back(operand);
  }

  while (!worklist.empty()) {
    const HloInstruction* node = worklist.back();
    worklist.pop_back();

    if (std::find(visited.begin(), visited.end(), node) != visited.end()) {
      continue;
    }
    visited.push_back(node);

    HloOpcode opcode = node->opcode();
    if (opcode != HloOpcode::kParameter && opcode != HloOpcode::kBitcast &&
        opcode != HloOpcode::kMultiply && opcode != HloOpcode::kAdd &&
        opcode != HloOpcode::kBroadcast) {
      return false;
    }

    for (const HloInstruction* operand : node->operands()) {
      worklist.push_back(operand);
    }
  }
  return true;
}

bool has_compatible_nested_concat_shape(const HloInstruction* hlo,
                                        const HloInstruction* instruction,
                                        int64_t concat_dim) {
  if (instruction->shape().rank() != hlo->shape().rank() ||
      instruction->shape().element_type() != hlo->shape().element_type()) {
    return false;
  }
  for (int64_t dim = 0; dim < hlo->shape().rank(); ++dim) {
    if (dim == concat_dim) {
      continue;
    }
    if (instruction->shape().dimensions(dim) != hlo->shape().dimensions(dim)) {
      return false;
    }
  }
  return true;
}

std::vector<const HloInstruction*> collect_nested_concat_leaf_operands(
    const HloInstruction* hlo,
    const ElementalIrEmitter::HloToElementGeneratorMap& operand_to_generator,
    int64_t concat_dim) {
  std::vector<const HloInstruction*> nested_concat_leaf_operands;
  if (!enable_concat_opt || !hlo->shape().IsArray() ||
      hlo->shape().element_type() != F16) {
    return nested_concat_leaf_operands;
  }

  bool saw_nested_concat = false;
  int64_t nested_concat_leaf_dim_size = 0;
  std::vector<const HloInstruction*> worklist;
  for (int64_t i = hlo->operand_count(); i > 0; --i) {
    worklist.push_back(hlo->operand(i - 1));
  }

  while (!worklist.empty()) {
    const HloInstruction* operand = worklist.back();
    worklist.pop_back();

    if (!has_compatible_nested_concat_shape(hlo, operand, concat_dim)) {
      nested_concat_leaf_operands.clear();
      return nested_concat_leaf_operands;
    }
    if (operand->opcode() == HloOpcode::kConcatenate &&
        operand->dimensions(0) == concat_dim) {
      saw_nested_concat = true;
      for (int64_t i = operand->operand_count(); i > 0; --i) {
        worklist.push_back(operand->operand(i - 1));
      }
      continue;
    }
    if (operand_to_generator.find(operand) == operand_to_generator.end()) {
      nested_concat_leaf_operands.clear();
      return nested_concat_leaf_operands;
    }

    nested_concat_leaf_operands.push_back(operand);
    nested_concat_leaf_dim_size += operand->shape().dimensions(concat_dim);
  }

  if (!saw_nested_concat ||
      nested_concat_leaf_operands.size() <= hlo->operand_count() ||
      nested_concat_leaf_dim_size != hlo->shape().dimensions(concat_dim)) {
    nested_concat_leaf_operands.clear();
  }
  return nested_concat_leaf_operands;
}

const HloInstruction* emitted_concat_operand(
    const HloInstruction* hlo,
    const std::vector<const HloInstruction*>& nested_concat_leaf_operands,
    int64_t i) {
  return nested_concat_leaf_operands.empty() ? hlo->operand(i)
                                             : nested_concat_leaf_operands[i];
}

int64_t emitted_concat_operand_count(
    const HloInstruction* hlo,
    const std::vector<const HloInstruction*>& nested_concat_leaf_operands) {
  return nested_concat_leaf_operands.empty()
             ? hlo->operand_count()
             : nested_concat_leaf_operands.size();
}

bool should_use_uniform_index_codegen_for_concat(
    const HloInstruction* hlo,
    const std::vector<const HloInstruction*>& nested_concat_leaf_operands,
    int64_t concat_dim, int64_t num_operands,
    int64_t* uniform_operand_dim_size) {
  if (!enable_concat_opt || num_operands <= 16 ||
      hlo->shape().element_type() != F16) {
    return false;
  }

  *uniform_operand_dim_size =
      emitted_concat_operand(hlo, nested_concat_leaf_operands, 0)
          ->shape()
          .dimensions(concat_dim);
  if (*uniform_operand_dim_size <= 0) {
    return false;
  }
  for (int i = 1; i < num_operands; ++i) {
    if (emitted_concat_operand(hlo, nested_concat_leaf_operands, i)
            ->shape()
            .dimensions(concat_dim) != *uniform_operand_dim_size) {
      return false;
    }
  }
  return true;
}

bool can_use_uniform_index_concat_codegen_with_data_multiple() {
  return xla::gpu::mctf_data_multiple != 1;
}

std::vector<ConcatOperandEmission> build_concat_operand_emissions(
    const HloInstruction* hlo,
    const std::vector<const HloInstruction*>& nested_concat_leaf_operands,
    bool should_use_uniform_index_codegen, int64_t concat_dim,
    int64_t num_operands) {
  std::vector<ConcatOperandEmission> emissions;
  emissions.reserve(num_operands);

  const bool deduplicate_nested_concat_leaf_operands =
      !nested_concat_leaf_operands.empty() && should_use_uniform_index_codegen;
  int64_t current_offset = 0;
  for (int i = 0; i < num_operands; ++i) {
    const HloInstruction* operand =
        emitted_concat_operand(hlo, nested_concat_leaf_operands, i);
    if (deduplicate_nested_concat_leaf_operands) {
      ConcatOperandEmission* existing_emission = nullptr;
      for (ConcatOperandEmission& emission : emissions) {
        if (emission.operand == operand) {
          existing_emission = &emission;
          break;
        }
      }
      if (existing_emission != nullptr) {
        existing_emission->uniform_operand_indices.push_back(i);
      } else {
        emissions.push_back({operand, current_offset, {i}});
      }
    } else {
      emissions.push_back({operand, current_offset, {i}});
    }
    current_offset += operand->shape().dimensions(concat_dim);
  }
  return emissions;
}

StatusOr<llvm::Value*> GpuElementalIrEmitter::EmitElementalConcatenate(
    const HloInstruction* hlo,
    const ElementalIrEmitter::HloToElementGeneratorMap& operand_to_generator,
    const llvm_ir::IrArray::Index& source_index) {
  const int64_t concat_dim = hlo->dimensions(0);
  const int64_t rank = hlo->shape().rank();
  const std::vector<const HloInstruction*> nested_concat_leaf_operands =
      collect_nested_concat_leaf_operands(hlo, operand_to_generator,
                                          concat_dim);
  const int64_t num_operands =
      emitted_concat_operand_count(hlo, nested_concat_leaf_operands);

  bool should_use_uniform_index_codegen = false;
  int64_t uniform_operand_dim_size = 0;
  should_use_uniform_index_codegen =
      should_use_uniform_index_codegen_for_concat(
          hlo, nested_concat_leaf_operands, concat_dim, num_operands,
          &uniform_operand_dim_size);
  const bool should_use_uniform_index_select_codegen =
      should_use_uniform_index_codegen &&
      can_use_uniform_index_concat_codegen_with_data_multiple();
  bool flatten = should_concat_hlo_be_flatten(hlo);
  bool should_use_select_codegen =
      enable_concat_opt && ((flatten && hlo->operand_count() <= 16) ||
                              should_use_uniform_index_select_codegen);

  if (enable_concat_opt && should_use_select_codegen) {
    VLOG(1) << "Should use select codegen for concat ...";
    llvm::Value* concat_index = source_index[concat_dim];
    llvm::Type* index_type = concat_index->getType();
    llvm::Value* uniform_operand_index = nullptr;
    llvm::Value* uniform_local_idx = nullptr;
    if (should_use_uniform_index_select_codegen) {
      llvm::Value* operand_dim_size =
          llvm::ConstantInt::get(index_type, uniform_operand_dim_size);
      if (uniform_operand_dim_size == 1) {
        uniform_operand_index = concat_index;
        uniform_local_idx = llvm::ConstantInt::get(index_type, 0);
      } else {
        uniform_operand_index = b()->CreateUDiv(concat_index, operand_dim_size);
        uniform_local_idx = b()->CreateURem(concat_index, operand_dim_size);
      }
    }

    llvm::Type* element_type =
        llvm_ir::PrimitiveTypeToIrType(hlo->shape().element_type(), module());

    llvm::Value* retval_for_write = nullptr;

    llvm::Value* pre_load_ptr = nullptr;
    llvm::Value* pre_index_start_val = nullptr;
    llvm::Value* pre_load_in_range = nullptr;

    int data_multiples = -1;

    // info for gen load
    DeferredVectorLoadInfo defered_load_info;

    const std::vector<ConcatOperandEmission> emissions =
        build_concat_operand_emissions(hlo, nested_concat_leaf_operands,
                                       should_use_uniform_index_select_codegen,
                                       concat_dim, num_operands);

    for (size_t emission_index = 0; emission_index < emissions.size();
         ++emission_index) {
      const ConcatOperandEmission& emission = emissions[emission_index];
      const bool is_last_emission = emission_index == emissions.size() - 1;
      llvm::Value* zero_index = llvm::ConstantInt::get(index_type, 0);

      const HloInstruction* operand = emission.operand;
      int64_t operand_dim_size = operand->shape().dimensions(concat_dim);

      llvm::Value* start_val =
          llvm::ConstantInt::get(index_type, emission.start_offset);
      llvm::Value* end_val = llvm::ConstantInt::get(
          index_type, emission.start_offset + operand_dim_size);

      llvm::Value* in_range = nullptr;
      if (should_use_uniform_index_select_codegen) {
        for (int64_t uniform_operand_index_value :
             emission.uniform_operand_indices) {
          llvm::Value* operand_in_range = b()->CreateICmpEQ(
              uniform_operand_index,
              llvm::ConstantInt::get(index_type, uniform_operand_index_value));
          in_range = in_range ? b()->CreateOr(in_range, operand_in_range)
                              : operand_in_range;
        }
      } else {
        in_range = b()->CreateAnd(b()->CreateICmpUGE(concat_index, start_val),
                                  b()->CreateICmpULT(concat_index, end_val));
      }

      llvm::Value* raw_local_idx =
          should_use_uniform_index_select_codegen
              ? uniform_local_idx
              : b()->CreateSub(concat_index, start_val);

      llvm::Value* safe_local_idx =
          b()->CreateSelect(in_range, raw_local_idx, zero_index);

      std::vector<llvm::Value*> operand_multi_index = source_index.multidim();
      operand_multi_index[concat_dim] = safe_local_idx;

      llvm_ir::IrArray::Index operand_index(
          operand_multi_index, operand->shape(), source_index.GetType());

      TF_ASSIGN_OR_RETURN(llvm::Value * val,
                          operand_to_generator.at(operand)(operand_index));

      llvm::Type* actual_data_type = val->getType();

      if (rewrite_load_for_aligned_vector(defered_load_info, val) ||
          rewrite_load_for_misaligned_vector(defered_load_info, val)) {
        // For simple load operands, record addr and eliminate the load inst

        if (data_multiples < 0) {
          // record data_multiples
          data_multiples = defered_load_info.vector_size;
        }

        llvm::Value* pre_gep = defered_load_info.base_gep;

        pre_load_ptr = pre_load_ptr
                           ? b()->CreateSelect(in_range, pre_gep, pre_load_ptr)
                           : pre_gep;

        // erase load inst
        for (llvm::Instruction* instruction :
             defered_load_info.instructions_to_erase) {
          instruction->eraseFromParent();
        }

        if (is_last_emission) {
          if (should_use_uniform_index_select_codegen) {
            pre_load_in_range = pre_load_in_range
                                    ? b()->CreateOr(pre_load_in_range, in_range)
                                    : in_range;
          }
          // Do codegen for load in the last operand
          retval_for_write = gen_deferred_load(
              b(), actual_data_type, concat_index, end_val, in_range,
              pre_load_ptr, pre_index_start_val, pre_load_in_range,
              retval_for_write, defered_load_info);
        } else if (should_use_uniform_index_select_codegen) {
          pre_load_in_range = pre_load_in_range
                                  ? b()->CreateOr(pre_load_in_range, in_range)
                                  : in_range;
        } else if (pre_index_start_val == nullptr) {
          pre_index_start_val = start_val;
        }
      } else {
        // For other operands, keep the original insts
        if (pre_load_ptr != nullptr) {
          retval_for_write = gen_deferred_load(
              b(), actual_data_type, concat_index, end_val, in_range,
              pre_load_ptr, pre_index_start_val, pre_load_in_range,
              retval_for_write, defered_load_info);
          pre_load_ptr = nullptr;
          pre_index_start_val = nullptr;
          pre_load_in_range = nullptr;
        }

        retval_for_write =
            retval_for_write
                ? b()->CreateSelect(in_range, val, retval_for_write)
                : val;
      }
    }

    return retval_for_write;
  }

  // Emit generic concatenate implementation
  return ElementalIrEmitter::EmitElementalConcatenate(hlo, operand_to_generator,
                                                      source_index);
}

bool should_pad_hlo_be_flatten(const HloInstruction* hlo) {
  // std::vector<HloOpcode> op_list;
  // int64_t total_nested_operands = 0;
  // ConstFunctionVisitor operand_counter(
  //     [&total_nested_operands,&op_list](const HloInstruction* inst) -> Status {
  //       total_nested_operands += inst->operand_count();
  //       op_list.push_back(inst->opcode());
  //       return OkStatus();
  //     });
  // TF_CHECK_OK(hlo->Accept(&operand_counter));

  // std::string op_list_str;
  // for (HloOpcode op_code : op_list) {
  //   op_list_str += " ";
  //   op_list_str += HloOpcodeString(op_code);
  // }

  // LOG(WARNING) << "===================== num_operands: "
  //              << total_nested_operands
  //              << " ============= op list: " << op_list_str;

  return true;
}

StatusOr<llvm::Value*> GpuElementalIrEmitter::EmitElementalPad(
    const HloInstruction* hlo,
    const ElementalIrEmitter::HloToElementGeneratorMap& operand_to_generator,
    const llvm_ir::IrArray::Index& padded_index) {
      
  if (enable_pad_opt && should_pad_hlo_be_flatten(hlo)) {
    std::vector<llvm::Value*> multi_index = padded_index.multidim();
    llvm::Value* in_bounds = b()->getTrue();
    for (size_t i = 0; i < multi_index.size(); ++i) {
      auto index_typed_const = [=](int64_t n) {
        return padded_index.GetConstantWithIndexType(n);
      };
      const auto& pad_dim = hlo->padding_config().dimensions(i);
      multi_index[i] =
          Sub(multi_index[i], index_typed_const(pad_dim.edge_padding_low()));
      in_bounds = And(in_bounds, ICmpSGE(multi_index[i], index_typed_const(0)),
                      "in_bounds");
      in_bounds =
          And(in_bounds,
              ICmpEQ(index_typed_const(0),
                     URem(multi_index[i],
                          index_typed_const(pad_dim.interior_padding() + 1))),
              "in_bounds");
      multi_index[i] = SDiv(multi_index[i],
                            index_typed_const(pad_dim.interior_padding() + 1));
      in_bounds = And(
          in_bounds,
          ICmpSLT(multi_index[i],
                  index_typed_const(hlo->operand(0)->shape().dimensions(i))),
          "in_bounds");
    }

    // Prepare Padding Value
    TF_ASSIGN_OR_RETURN(llvm::Value * padding_value,
                        operand_to_generator.at(hlo->operand(1))(
                            IrArray::Index(padded_index.GetType())));

    unsigned int data_multiple = 1;
    if (auto* VecTy =
            llvm::dyn_cast<llvm::VectorType>(padding_value->getType())) {
      data_multiple = VecTy->getElementCount().getKnownMinValue();
    }

    std::vector<llvm::Value*> clamped_multi_index;
    for (size_t i = 0; i < multi_index.size(); ++i) {
      llvm::Value* dim_size = padded_index.GetConstantWithIndexType(
          hlo->operand(0)->shape().dimensions(i));
      llvm::Value* zero = padded_index.GetConstantWithIndexType(0);

      // clamped_idx = max(0, min(idx, dim_size - data_multiple))
      llvm::Value* max_idx =
          Sub(dim_size, padded_index.GetConstantWithIndexType(
                            i == (multi_index.size() - 1) ? data_multiple : 1));
      llvm::Value* clamped = b()->CreateSelect(ICmpSLT(multi_index[i], zero),
                                               zero, multi_index[i]);
      clamped = b()->CreateSelect(ICmpSGE(clamped, dim_size), max_idx, clamped);
      clamped_multi_index.push_back(clamped);
    }

    llvm_ir::IrArray::Index safe_index(
        clamped_multi_index, hlo->operand(0)->shape(), padded_index.GetType());

    // Read with safe index
    TF_ASSIGN_OR_RETURN(llvm::Value * operand_value,
                        operand_to_generator.at(hlo->operand(0))(safe_index));

    llvm::Value* val_for_write =
        b()->CreateSelect(in_bounds, operand_value, padding_value);

    return val_for_write;
  }

  // Emit generic pad implementation
  return ElementalIrEmitter::EmitElementalPad(hlo, operand_to_generator,
                                              padded_index);
}

}  // namespace gpu
}  // namespace xla
