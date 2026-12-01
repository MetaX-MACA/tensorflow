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

#include "tensorflow/compiler/xla/service/llvm_ir/fused_ir_emitter.h"

#include <algorithm>
#include <functional>
#include <utility>

#include "llvm/IR/BasicBlock.h"
#include "llvm/IR/IRBuilder.h"
#include "llvm/IR/Module.h"
#include "llvm/IR/Value.h"
#include "tensorflow/compiler/xla/hlo/ir/hlo_computation.h"
#include "tensorflow/compiler/xla/hlo/ir/hlo_instruction.h"
#include "tensorflow/compiler/xla/hlo/ir/hlo_opcode.h"
#include "tensorflow/compiler/xla/service/elemental_ir_emitter.h"
#include "tensorflow/compiler/xla/service/fusion_node_indexing_evaluation.h"
#include "tensorflow/compiler/xla/service/llvm_ir/ir_array.h"
#include "tensorflow/compiler/xla/service/llvm_ir/llvm_util.h"
#include "tensorflow/compiler/xla/service/llvm_ir/tuple_ops.h"
#include "tensorflow/compiler/xla/shape.h"
#include "tensorflow/compiler/xla/shape_util.h"
#include "tensorflow/compiler/xla/status_macros.h"
#include "tensorflow/compiler/xla/statusor.h"
#include "tensorflow/compiler/xla/util.h"
#include "tensorflow/tsl/platform/errors.h"
#include "tensorflow/tsl/platform/logging.h"
#include "tensorflow/tsl/platform/statusor.h"

namespace xla {

using llvm_ir::IrArray;

StatusOr<FusedIrEmitter::IndexedGenerator> FusedIrEmitter::DefaultAction(
    const HloInstruction& instruction) {
  IndexedGenerator generator = elemental_emitter_.MakeElementGenerator(
      &instruction, indexed_generators_, data_multiple);

  return StatusOr<IndexedGenerator>([&, generator = std::move(generator)](
                                        const IrArray::Index& index)
                                        -> StatusOr<llvm::Value*> {
    ValueCacheKey key{&instruction, index.multidim()};
    llvm::Value* value = value_cache_.insert({key, nullptr}).first->second;

    if (value != nullptr) {
      if (const auto* generated_instruction =
              llvm::dyn_cast<llvm::Instruction>(value)) {
        const llvm::BasicBlock* bb = generated_instruction->getParent();

        // Ideally, we should be able to reuse the cached generated value if it
        // dominates the current insertion block. However, the check for
        // dominance can be expensive and unreliable when the function is being
        // constructed.
        //
        // It's also worth experimenting what if we don't do caching at all.
        // LLVM's CSE or GVN should be able to easily merge common
        // subexpressions that would be regenerated without caching. But this
        // might increase the JIT compilation time.
        llvm::IRBuilder<>* b = elemental_emitter_.b();

        // Temporarily disable cache reuse for bitcasts that are used as operands of
        // Concatenate. Reusing the cached value here may bypass Concatenate's delayed
        // load handling and prevent the operand from being materialized correctly.
        bool is_concat_operand_bitcast = false;

        if (instruction.opcode() == xla::HloOpcode::kBitcast) {
          for (const xla::HloInstruction* user : instruction.users()) {
            if (user->opcode() == xla::HloOpcode::kConcatenate) {
              is_concat_operand_bitcast = true;
              break;
            }
          }
        }

        if (bb == b->GetInsertBlock() && !is_concat_operand_bitcast) {
          VLOG(3) << "The cached generated value is reused.";
          return value;
        }

        VLOG(3)
            << "The cached generated value can't be reused, because it is in "
               "a different BB ("
            << bb->getName().str() << ") from the current insertion block ("
            << b->GetInsertBlock()->getName().str() << ").";
      }
    }

    TF_ASSIGN_OR_RETURN(value, generator(index));
    value_cache_[std::move(key)] = value;
    return value;
  });
}

FusedIrEmitter::IndexedGenerator FusedIrEmitter::HandleConstant(
    const HloInstruction& constant) {
  llvm::Module* module = elemental_emitter_.module();
  llvm::IRBuilder<>* b = elemental_emitter_.b();

  llvm::Constant* initializer =
      llvm_ir::ConvertLiteralToIrConstant(constant.literal(), module);
  llvm::GlobalVariable* global = new llvm::GlobalVariable(
      *b->GetInsertBlock()->getModule(), initializer->getType(),
      /*isConstant=*/true,
      /*Linkage=*/llvm::GlobalValue::PrivateLinkage,
      /*Initializer=*/initializer,
      /*Name=*/"", /*InsertBefore=*/nullptr,
      /*TLMode=*/llvm::GlobalValue::NotThreadLocal,
      /*AddressSpace=*/0,
      /*isExternallyInitialized=*/false);
  global->setUnnamedAddr(llvm::GlobalVariable::UnnamedAddr::Global);

  llvm::Type* shape_type = llvm_ir::ShapeToIrType(constant.shape(), module);
  llvm::Constant* global_with_shape =
      llvm::ConstantExpr::getPointerBitCastOrAddrSpaceCast(
          global, shape_type->getPointerTo());

  IrArray array(global_with_shape, shape_type, constant.shape());

  return [&, b, array = std::move(array)](const IrArray::Index& index) {
    if (data_multiple > 1) {
      llvm::Value* val = array.EmitReadArrayElement(index, b, constant.name());
      return b->CreateVectorSplat(data_multiple, val);
    } else {
      return array.EmitReadArrayElement(index, b, constant.name());
    }
  };
}

StatusOr<FusedIrEmitter::IndexedGenerator> FusedIrEmitter::HandleTuple(
    const HloInstruction& tuple) {
  std::vector<llvm::Type*> element_ir_types;
  element_ir_types.reserve(tuple.operand_count());

  for (const HloInstruction* operand : tuple.operands()) {
    //TODO: temp want in maca
    //llvm::VectorType *Vec4Ty = llvm::VectorType::get(llvm_ir::PrimitiveTypeToIrType(
    //      operand->shape().element_type(), elemental_emitter_.module()), 4, false);
    //element_ir_types.push_back(Vec4Ty);

    element_ir_types.push_back(llvm_ir::PrimitiveTypeToIrType(
        operand->shape().element_type(), elemental_emitter_.module()));
  }

  llvm::IRBuilder<>* b = elemental_emitter_.b();
  llvm::Type* type = llvm::StructType::get(b->getContext(), element_ir_types);

  return StatusOr<IndexedGenerator>(
      [&, b, type](const IrArray::Index& index) -> StatusOr<llvm::Value*> {
        llvm::Value* ret = llvm::UndefValue::get(type);
        bool bChange = true;
        for (size_t i = 0; i < tuple.operand_count(); ++i) {
          TF_ASSIGN_OR_RETURN(llvm::Value * value,
                              indexed_generators_.at(tuple.operand(i))(index));
          // TODO: want to change in maca?
          // type is vector?
          if(bChange && value->getType() != type && value->getType()->isVectorTy()) {
	    llvm::VectorType* vectorType = llvm::dyn_cast<llvm::VectorType>(value->getType());
	    unsigned numElements = vectorType->getArrayNumElements();
            std::vector<llvm::Type*> ir_types;
            ir_types.reserve(tuple.operand_count());
            for (const HloInstruction* operand : tuple.operands()) {
              llvm::VectorType *Vec4Ty = llvm::VectorType::get(llvm_ir::PrimitiveTypeToIrType(
                                 operand->shape().element_type(), elemental_emitter_.module()), numElements, false);
              ir_types.push_back(Vec4Ty);
            }
            llvm::Type* vectype = llvm::StructType::get(b->getContext(), ir_types);
            ret = llvm::UndefValue::get(vectype);
            bChange = false;
          }

	  llvm::Value* insVal = value;
	  if(llvm::StructType* structType = llvm::dyn_cast<llvm::StructType>(ret->getType())) {
	     if(llvm::Type* struct_element_ty = structType->getElementType(i)){
	        if(value->getType() != struct_element_ty && struct_element_ty->isVectorTy()){
		  llvm::VectorType* vectorType = llvm::dyn_cast<llvm::VectorType>(struct_element_ty);
		  insVal = b->CreateVectorSplat(vectorType->getArrayNumElements(), value);
		}
	     }
	  }
          ret = b->CreateInsertValue(ret, insVal, i);
        }
        return ret;
      });
}

StatusOr<FusedIrEmitter::IndexedGenerator> FusedIrEmitter::CreateGenerator(
    const HloInstruction& instruction) {
  switch (instruction.opcode()) {
    case HloOpcode::kConstant:
      return HandleConstant(instruction);
    case HloOpcode::kGetTupleElement:
      return InternalError("Tuple parameters are not supported for fusion");
    case HloOpcode::kParameter:
      return InvalidArgument("Unbound parameter: %s", instruction.ToString());
    case HloOpcode::kTuple:
      return HandleTuple(instruction);
    default:
      return DefaultAction(instruction);
  }
}

StatusOr<FusedIrEmitter::IndexedGenerator> FusedIrEmitter::GetGenerator(
    const HloInstruction& instruction) {
  std::vector<const HloInstruction*> stack = {&instruction};
  while (!stack.empty()) {
    const HloInstruction& instr = *stack.back();
    stack.pop_back();

    IndexedGenerator& indexed_generator = indexed_generators_[&instr];
    if (indexed_generator != nullptr) continue;

    stack.insert(stack.end(), instr.operands().begin(), instr.operands().end());
    TF_ASSIGN_OR_RETURN(indexed_generator, CreateGenerator(instr));
  }
  return indexed_generators_[&instruction];
}

}  // namespace xla
