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

#include "tensorflow/compiler/xla/service/gpu/nvptx_compiler.h"

#include <stdlib.h>

#include <fstream>
#include <string>
#include <tuple>
#include <utility>
#include <variant>

#include "absl/base/call_once.h"
#include "absl/strings/str_format.h"
#include "llvm/IRReader/IRReader.h"
#include "llvm/Support/SourceMgr.h"
#include "llvm/Bitcode/BitcodeWriter.h"
#include "llvm/Support/FileSystem.h"
#include "llvm/IR/LegacyPassManager.h"
#include "llvm/IR/Module.h"
#include "llvm/Pass.h"
#include "llvm/Support/Program.h"
#include "llvm/Support/raw_ostream.h"

#include "tensorflow/compiler/xla/service/algebraic_simplifier.h"
#include "tensorflow/compiler/xla/service/dump.h"
#include "tensorflow/compiler/xla/service/gpu/cudnn_conv_algorithm_picker.h"
#include "tensorflow/compiler/xla/service/gpu/cudnn_conv_pad_for_tensor_cores.h"
#include "tensorflow/compiler/xla/service/gpu/cudnn_conv_padding_legalization.h"
#include "tensorflow/compiler/xla/service/gpu/cudnn_conv_rewriter.h"
#include "tensorflow/compiler/xla/service/gpu/cudnn_fused_conv_rewriter.h"
#include "tensorflow/compiler/xla/service/gpu/cusolver_rewriter.h"
#include "tensorflow/compiler/xla/service/gpu/gemm_algorithm_picker.h"
#include "tensorflow/compiler/xla/service/gpu/gemm_rewriter.h"
#include "tensorflow/compiler/xla/service/gpu/gpu_layout_assignment.h"
#include "tensorflow/compiler/xla/service/gpu/llvm_gpu_backend/gpu_backend_lib.h"
#include "tensorflow/compiler/xla/service/gpu/stream_executor_util.h"
#include "tensorflow/compiler/xla/service/gpu/target_constants.h"
#include "tensorflow/compiler/xla/service/hlo_constant_folding.h"
#include "tensorflow/compiler/xla/service/hlo_cse.h"
#include "tensorflow/compiler/xla/service/hlo_pass_fix.h"
#include "tensorflow/compiler/xla/service/hlo_pass_pipeline.h"
#include "tensorflow/compiler/xla/service/hlo_verifier.h"
#include "tensorflow/compiler/xla/service/llvm_ir/llvm_util.h"
#include "tensorflow/compiler/xla/service/tuple_simplifier.h"
#include "tensorflow/compiler/xla/status_macros.h"
#include "tensorflow/compiler/xla/types.h"
#include "tensorflow/compiler/xla/util.h"
#include "tensorflow/core/lib/core/status.h"
#include "tensorflow/core/lib/io/path.h"
#include "tensorflow/core/platform/cuda_libdevice_path.h"
#include "tensorflow/core/platform/tracing.h"
#include "tensorflow/core/profiler/lib/traceme.h"
#include "tensorflow/stream_executor/cuda/cuda_diagnostics.h"
#include "tensorflow/stream_executor/cuda/ptxas_utils.h"

namespace xla {
namespace gpu {

namespace {

namespace tracing = tensorflow::tracing;

static std::vector<std::string> CandidateCudaRoots(
    const HloModuleConfig& config) {
  return tensorflow::CandidateCudaRoots(
      config.debug_options().xla_gpu_cuda_data_dir());
}

void PrintCantFindCudaMessage(absl::string_view msg,
                              const HloModuleConfig& hlo_module_config) {
  LOG(WARNING) << msg;
  LOG(WARNING) << "Searched for CUDA in the following directories:";

  for (const auto& dir : CandidateCudaRoots(hlo_module_config)) {
    LOG(WARNING) << "  " << dir;
  }
  LOG(WARNING)
      << "You can choose the search directory by setting xla_gpu_cuda_data_dir "
         "in HloModule's DebugOptions.  For most apps, setting the environment "
         "variable XLA_FLAGS=--xla_gpu_cuda_data_dir=/path/to/cuda will work.";
}

// Returns the directory containing nvvm libdevice files.
string GetLibdeviceDir(const HloModuleConfig& hlo_module_config) {
  for (const string& cuda_root : CandidateCudaRoots(hlo_module_config)) {
    string libdevice_dir =
        tensorflow::io::JoinPath(cuda_root, "nvvm", "libdevice");
    VLOG(2) << "Looking for libdevice at " << libdevice_dir;
    if (tensorflow::Env::Default()->IsDirectory(libdevice_dir).ok()) {
      VLOG(2) << "Found libdevice dir " << libdevice_dir;
      return libdevice_dir;
    }
  }
  PrintCantFindCudaMessage(
      "Can't find libdevice directory ${CUDA_DIR}/nvvm/libdevice. This may "
      "result in compilation or runtime failures, if the program we try to run "
      "uses routines from libdevice.",
      hlo_module_config);

  // GetCudaRootCandidates always inclues ".", but but if everything fails, we
  // return it anyway.  Better than returning the empty string.
  return ".";
}

}  // namespace

Status NVPTXCompiler::OptimizeHloConvolutionCanonicalization(
    HloModule* hlo_module, se::StreamExecutor* stream_exec,
    se::DeviceMemoryAllocator* device_allocator) {
  // Convert convolutions into CustomCalls to cudnn, then canonicalize them
  // (CudnnConvPaddingLegalization). Also expand cuSolver calls.
  HloPassPipeline pipeline("conv_canonicalization");
  pipeline.AddInvariantChecker<HloVerifier>(/*layout_sensitive=*/false,
                                            /*allow_mixed_precision=*/false);
  pipeline.AddPass<CusolverRewriter>();
  pipeline.AddPass<CudnnConvRewriter>();
  pipeline.AddPass<CudnnFusedConvRewriter>();
  pipeline.AddPass<CudnnConvPaddingLegalization>();
  if (IsVoltaOrLater(*stream_exec)) {
    pipeline.AddPass<CudnnConvPadForTensorCores>();
    // CudnnConvPadForTensorCores leaves behind unnecessary
    // tuple/get-tuple-element pairs that TupleSimplifier fixes.
    pipeline.AddPass<TupleSimplifier>();
  }
  // CudnnConvRewriter, CudnnConvPaddingLegalization and
  // CudnnConvPadForTensorCores may add instructions which can be simplified
  // by constant folding.
  pipeline.AddPass<HloConstantFolding>();
  TF_RETURN_IF_ERROR(pipeline.Run(hlo_module).status());

  return Status::OK();
}

Status NVPTXCompiler::OptimizeHloPostLayoutAssignment(
    HloModule* hlo_module, se::StreamExecutor* stream_exec,
    se::DeviceMemoryAllocator* device_allocator) {
  HloPassPipeline pipeline("post-layout_assignment");
  /* TODO(b/117531509): Use LayoutAssignment::InstructionCanChangeLayout after
   * fixing the ticket. */
  pipeline.AddInvariantChecker<HloVerifier>(
      /*layout_sensitive=*/true,
      /*allow_mixed_precision=*/false,
      LayoutAssignment::InstructionCanChangeLayout);

  // The LayoutAssignment pass may leave behind kCopy instructions which are
  // duplicate or NOPs, so remove them with algebraic simplification and CSE.
  AlgebraicSimplifierOptions options;
  options.set_is_layout_sensitive(true);
  pipeline.AddPass<HloPassFix<AlgebraicSimplifier>>(options);

  // Rewrite GEMMs into custom calls.
  pipeline.AddPass<GemmRewriter>();

  // Choose the fastest algorithm for each conv.
  //
  // We pick the algorithm before fusion so we can generate better HLO. After
  // CudnnConvRewriter, our convolutions are CustomCalls which return a
  // tuple (conv_result, scratch_memory), and the each conv uses 0 bytes of
  // scratch:
  //
  //   customcall = (f32[...], f32[0])
  //   return gte(customcall, 0)
  //
  // The algorithm picker then chooses the best algorithm, and potentially
  // increases the scratch space.  It replaces customcall with new_tuple,
  // giving us the following:
  //
  //   new_customcall = (f32[...], f32[N])
  //   new_tuple = tuple(gte(new_customcall, 0), constant f32[0])
  //   return gte(new_tuple, 0)
  //
  // The new tuple and gte instructions then be simplified away, because
  // nobody is expected to use the scratch value.
  //
  // However, if we were to run CudnnConvAlgorithmPicker after fusion
  // the gte(customcall, 0) would probably already be into a fusion node.  We
  // can't simplify across HloComputation boundaries, so in this case we
  // wouldn't be able to simplify away the new_tuple bits.
  pipeline.AddPass<CudnnConvAlgorithmPicker>(stream_exec, device_allocator);

  // Find the fastest algorithm for GEMMs.
  pipeline.AddPass<GemmAlgorithmPicker>(stream_exec, device_allocator);

  // Clean up new_tuple described above.
  pipeline.AddPass<TupleSimplifier>();

  pipeline.AddPass<HloCSE>(/*is_layout_sensitive=*/true);
  TF_RETURN_IF_ERROR(pipeline.Run(hlo_module).status());

  return Status::OK();
}

namespace {
absl::optional<bool> CanShareBufferHint(const HloInstruction* user,
                                        const HloInstruction* operand,
                                        const ShapeIndex& user_index) {
  // Share the bias buffer with the parent instruction.
  if (IsCublasGemm(*user)) {
    if (user->operand_count() == 3 && user->operand(2) == operand) {
      return true;
    }
  }
  // The operand of cholesky can be shared with the first output.
  if (user->opcode() == HloOpcode::kCustomCall &&
      user->custom_call_target() == kCusolverCholeskyCallTarget) {
    return user_index.size() == 1 && user_index[0] == 0;
  }
  return absl::nullopt;
}

// Prints a warning if the ptx->sass JIT in the driver has known bugs.
//
// Using such a driver only a problem if we fail to use ptxas to compile our ptx
// and have to use the driver instead, so you should only call this function if
// we're going to use the driver JIT.
//
// Only prints a warning the first time it's called.
void WarnIfBadDriverJITVersion() {
  static std::once_flag run_once;
  std::call_once(run_once, [] {
    auto version_or_status = se::cuda::Diagnostician::FindKernelDriverVersion();
    if (!version_or_status.ok()) {
      LOG(WARNING) << "Couldn't read CUDA driver version.";
      return;
    }
    se::cuda::DriverVersion version = version_or_status.ValueOrDie();

    // The following versions of the driver JIT miscompile some address
    // calculations with large offsets (e.g. "load ptr + large_constant"),
    // b/70245379:
    //
    //  - 384.x before 384.108
    //  - 387.x before 387.40
    //  - 390.x before 390.10.
    //
    // In addition, only >= 396.20 contains ptxas >= 9.2.88, which contains the
    // fix for the "large multioutput fusions" miscompile, b/111107644.
    if (version < std::make_tuple(396, 20, 0)) {
      LOG(WARNING)
          << "*** WARNING *** Invoking the PTX->SASS JIT from driver version "
          << se::cuda::DriverVersionToString(version)
          << ", which is older than 396.20.0. These versions are known to "
             "miscompile XLA code, leading to incorrect results or "
             "invalid-address errors.\nXLA only uses the driver JIT if it "
             "cannot find ptxas; you don't need to update your driver if "
             "you can point XLA to ptxas 9.2.88 or newer.";
    }
  });
}

// Try to load ptx from files defined in the FLAGS. If successful, return true.
bool MaybeLoadPtxFromFile(const HloModule* module, std::string* ptx) {
  // If the xla_gpu_ptx_file options is set, be explicit when a file is used
  // and warn when a file is not used to ease catching typo in filename.
  std::string prefix = xla::FilenameFor(*module, *ptx);
  std::string matched_filename;
  for (const string filename :
       module->config().debug_options().xla_gpu_ptx_file()) {
    // To ease comparing many PTX versions, accept different suffixes then
    // the original filename.
    if (absl::StartsWith(filename, prefix)) {
      matched_filename = filename;
      VLOG(0) << "RunBackend() - Will load PTX from file: " << filename;
      break;
    }
  }
  if (module->config().debug_options().xla_gpu_ptx_file().size() > 0 &&
      matched_filename.empty()) {
    VLOG(0) << "RunBackend() - For module with prefix '" << prefix
            << "', we did not found a PTX file to load.";
  }

  if (!matched_filename.empty()) {
    std::ifstream ifs(matched_filename, std::ifstream::in);
    *ptx = std::string(std::istreambuf_iterator<char>(ifs),
                       std::istreambuf_iterator<char>());
    CHECK(!ptx->empty()) << "Empty or non existing PTX file: "
                         << matched_filename;
    return true;
  }
  return false;
}

}  // namespace

NVPTXCompiler::NVPTXCompiler()
    : GpuCompiler(stream_executor::cuda::kCudaPlatformId, nvptx::kTargetTriple,
                  nvptx::kDataLayout) {}

HloDataflowAnalysis::CanShareBuffer NVPTXCompiler::GetCanShareBuffer() {
  return &CanShareBufferHint;
}

GpuVersion NVPTXCompiler::GetGpuVersion(se::StreamExecutor* stream_exec) {
  int cc_major, cc_minor;
  if (!stream_exec->GetDeviceDescription().cuda_compute_capability(&cc_major,
                                                                   &cc_minor)) {
    LOG(WARNING)
        << "Couldn't get compute capability for device; assuming sm_20.";
    cc_major = 2;
    cc_minor = 0;
  }

  return std::make_pair(cc_major, cc_minor);
}

static std::string FindMACATool(const std::string &name) {
  if (auto maca_clang_path = std::getenv("MACA_LLVM19_CLANG_PATH")) {
    return std::string(maca_clang_path) + "/" + name;
  }

  if (auto maca_path = std::getenv("MACA_PATH")) {
    return std::string(maca_path) + "/mxgpu_llvm/bin/" + name;
  }

  return {};
}

struct ForceReplaceToMACA : llvm::ModulePass {
  inline static char ID = 0;
  ForceReplaceToMACA() : ModulePass(ID) {}

  bool runOnModule(llvm::Module &m) override {
    bool changed = false;

    changed |= replaceFunc(m, "llvm.nvvm.read.ptx.sreg.tid.x", "llvm.mxc.thread.id.x");
    changed |= replaceFunc(m, "llvm.nvvm.read.ptx.sreg.tid.y", "llvm.mxc.thread.id.y");
    changed |= replaceFunc(m, "llvm.nvvm.read.ptx.sreg.tid.z", "llvm.mxc.thread.id.z");

    changed |= replaceFunc(m, "llvm.nvvm.read.ptx.sreg.ctaid.x", "llvm.mxc.block.id.x");
    changed |= replaceFunc(m, "llvm.nvvm.read.ptx.sreg.ctaid.y", "llvm.mxc.block.id.y");
    changed |= replaceFunc(m, "llvm.nvvm.read.ptx.sreg.ctaid.z", "llvm.mxc.block.id.z");

    changed |= replaceFunc(m, "__nv_sinf", "mc_math_func_sinf");
    changed |= replaceFunc(m, "__nv_sin", "mc_math_func_sin");
    changed |= replaceFunc(m, "__nv_atan2f", "mc_math_func_atan2f");
    changed |= replaceFunc(m, "__nv_atan2", "mc_math_func_atan");
    changed |= replaceFunc(m, "__nv_cosf", "mc_math_func_cosf");
    changed |= replaceFunc(m, "__nv_cos", "mc_math_func_cos");
    changed |= replaceFunc(m, "__nv_expf", "mc_math_func_expf");
    changed |= replaceFunc(m, "__nv_exp", "mc_math_func_exp");
    changed |= replaceFunc(m, "__nv_expm1f", "mc_math_func_expm1f");
    changed |= replaceFunc(m, "__nv_expm1", "mc_math_func_expm1");
    changed |= replaceFunc(m, "__nv_fmodf", "mc_math_func_fmodf");
    changed |= replaceFunc(m, "__nv_fmod", "mc_math_func_fmod");
    changed |= replaceFunc(m, "__nv_logf", "mc_math_func_logf");
    changed |= replaceFunc(m, "__nv_log", "mc_math_func_log");
    changed |= replaceFunc(m, "__nv_log1pf", "mc_math_func_log1pf");
    changed |= replaceFunc(m, "__nv_log1p", "mc_math_func_log1p");
    changed |= replaceFunc(m, "__nv_powf", "mc_math_func_powf");
    changed |= replaceFunc(m, "__nv_pow", "mc_math_func_pow");
    changed |= replaceFunc(m, "__nv_rsqrtf", "mc_math_func_rsqrtf");
    changed |= replaceFunc(m, "__nv_rsqrt", "mc_math_func_rsqrt");
    changed |= replaceFunc(m, "__nv_sqrtf", "mc_math_func_sqrtf");
    changed |= replaceFunc(m, "__nv_sqrt", "mc_math_func_sqrt");
    changed |= replaceFunc(m, "__nv_tanf", "mc_math_func_tanf");
    changed |= replaceFunc(m, "__nv_tan", "mc_math_func_tan");
    changed |= replaceFunc(m, "__nv_tanhf", "mc_math_func_tanhf");
    changed |= replaceFunc(m, "__nv_tanh", "mc_math_func_tanh");
    changed |= replaceFunc(m, "__nv_cbrtf", "mc_math_func_cbrtf");
    changed |= replaceFunc(m, "__nv_cbrt", "mc_math_func_cbrt");
    changed |= replaceFunc(m, "__nv_fabsf", "mc_math_func_fabsf");
    changed |= replaceFunc(m, "__nv_fabs", "mc_math_func_fabs");
    changed |= replaceFunc(m, "__nv_copysignf", "mc_math_func_copysignf");
    changed |= replaceFunc(m, "__nv_copysign", "mc_math_func_copysign");
    changed |= replaceFunc(m, "__nv_fmaf", "mc_math_func_fmaf");
    changed |= replaceFunc(m, "__nv_fma", "mc_math_func_fma");
    changed |= replaceFunc(m, "__nv_erff", "mc_math_func_erff");
    changed |= replaceFunc(m, "__nv_erf", "mc_math_func_erf");
    changed |= replaceFunc(m, "__nv_floorf", "mc_math_func_floorf");
    changed |= replaceFunc(m, "__nv_floor", "mc_math_func_floor");
    changed |= replaceFunc(m, "__nv_ceilf", "mc_math_func_ceilf");
    changed |= replaceFunc(m, "__nv_ceil", "mc_math_func_ceil");
    changed |= replaceFunc(m, "__nv_roundf", "mc_math_func_roundf");
    changed |= replaceFunc(m, "__nv_round", "mc_math_func_round");
    changed |= replaceFunc(m, "__nv_rintf", "mc_math_func_rintf");
    changed |= replaceFunc(m, "__nv_rint", "mc_math_func_rint");
    changed |= replaceFunc(m, "__nv_hypot", "mc_math_func_hypot");
    changed |= replaceFunc(m, "__nv_hypotf", "mc_math_func_hypotf");
    changed |= replaceFunc(m, "__nv_erfcinv", "mc_math_func_erfcinv");
    changed |= replaceFunc(m, "__nv_erfcinvf", "mc_math_func_erfcinvf");
    changed |= replaceFunc(m, "__nv_erfc", "mc_math_func_erfc");
    changed |= replaceFunc(m, "__nv_erfcf", "mc_math_func_erfcf");
    changed |= replaceFunc(m, "__nv_erfinv", "mc_math_func_erfinv");
    changed |= replaceFunc(m, "__nv_erfinvf", "mc_math_func_erfinvf");

    // TODO: add fence before and after the barrier
    changed |= replaceFunc(m, "llvm.nvvm.barrier0", "llvm.mxc.barrier");

    changed |= replaceShfl(m, "llvm.nvvm.shfl.sync.down.f32", "__shfl_down_sync_f32");
    changed |= replaceShfl(m, "llvm.nvvm.shfl.sync.down.f64", "__shfl_down_sync_f64");
    changed |= replaceShfl(m, "llvm.nvvm.shfl.sync.down.i32", "__shfl_down_sync_i32");
    changed |= replaceShfl(m, "llvm.nvvm.shfl.sync.down.i64", "__shfl_down_sync_i64");

    changed |= addKernelAttr(m);

    return changed;
  }

  bool replaceShfl(llvm::Module &m, llvm::StringRef old_name, llvm::StringRef new_name) {
    return replaceFunc(m, old_name, new_name,
      [&](llvm::FunctionType *v) {
        std::vector<llvm::Type *> params = v->params();
        params[0] = llvm::IntegerType::get(m.getContext(), 64);
        return llvm::FunctionType::get(v->getReturnType(), params, v->isVarArg());
      }, [&](std::vector<llvm::Value *> v) {
        llvm::IRBuilder<> builder(m.getContext());
        v[0] = builder.CreateSExt(v[0], llvm::Type::getInt64Ty(m.getContext()), "sext");
        v[3] = llvm::ConstantInt::get(llvm::Type::getInt32Ty(m.getContext()), 64);
        return v;
      });
  }

  bool replaceFunc(llvm::Module &m, llvm::StringRef old_name, llvm::StringRef new_name) {
    return replaceFunc(m, old_name, new_name, [](llvm::FunctionType *v) { return v; }, [](std::vector<llvm::Value *> v) { return v; });
  }

  template <typename F, typename G>
  bool replaceFunc(llvm::Module &m, llvm::StringRef old_name, llvm::StringRef new_name,
    F arg_type_conv, G arg_conv) {
    auto old_func = m.getFunction(old_name);
    if (!old_func) return false;

    auto new_func = m.getFunction(new_name);
    if (!new_func) {
        auto func_type = old_func->getFunctionType();
        new_func = llvm::Function::Create(arg_type_conv(func_type),
          llvm::Function::ExternalLinkage, new_name, &m);
    }

    bool changed = false;
    for (llvm::Function &func : m) {
      for (llvm::BasicBlock &bb : func) {
        for (auto it = bb.begin(); it != bb.end(); ) {
          llvm::Instruction *inst = &*it++;
          if (auto *call = llvm::dyn_cast<llvm::CallInst>(inst)) {
            if (call->getCalledFunction() == old_func) {
              llvm::IRBuilder<> builder(call);
              std::vector<llvm::Value *> args(call->args().begin(), call->args().end());
              llvm::CallInst *new_call = builder.CreateCall(new_func, arg_conv(args));
              call->replaceAllUsesWith(new_call);
              call->eraseFromParent();

              changed = true;
            }
          }
        }
      }
    }
    return changed;
  }

  bool addKernelAttr(llvm::Module &m) {
    auto *nvvm_ann = m.getNamedMetadata("nvvm.annotations");
    if (!nvvm_ann) return false;

    bool changed = false;
    for (auto *md : nvvm_ann->operands()) {
      if (md->getNumOperands() < 3) continue;

      auto *val = llvm::dyn_cast<llvm::ValueAsMetadata>(md->getOperand(0));
      if (!val) continue;

      auto *func = llvm::dyn_cast<llvm::Function>(val->getValue());
      if (!func) continue;

      auto *str = llvm::dyn_cast<llvm::MDString>(md->getOperand(1));
      if (!str) continue;

      if (str->getString() == "kernel") {
        // we cannot use enum type `llvm::CallingConv::MetaXGPU_KERNEL` without changing the source code of LLVM,
        // so here we directly use the real unsigned integer value `101` of the enum type llvm::CallingConv::MetaXGPU_KERNEL.
        func->setCallingConv(101);
        func->addFnAttr("metaxgpu-max-block-size", "1024");
        changed = true;
      }
    }

    return changed;
  }
};

struct AllocaAddrSpace5Pass : public llvm::FunctionPass {
  inline static char ID = 0;
  AllocaAddrSpace5Pass() : FunctionPass(ID) {}

  bool runOnFunction(llvm::Function &F) override {
    llvm::SmallVector<llvm::AllocaInst*, 8> Allocas;
    for (auto &BB : F)
      for (auto &I : BB)
        if (auto *AI = llvm::dyn_cast<llvm::AllocaInst>(&I))
          Allocas.push_back(AI);

    if (Allocas.empty())
      return false;

    bool Changed = false;
    for (auto *AI : Allocas) {
      llvm::IRBuilder<> Builder(AI);

      auto *ElemTy    = AI->getAllocatedType();
      auto *NumElems = AI->getArraySize();

      auto *NewAI =
        Builder.CreateAlloca(ElemTy, /*AddressSpace=*/5, NumElems);

      NewAI->setAlignment(AI->getAlignment());

      auto *CastBack = Builder.CreateAddrSpaceCast(
        NewAI,
        AI->getType()
      );

      AI->replaceAllUsesWith(CastBack);
      AI->eraseFromParent();

      Changed = true;
    }

    return Changed;
  }
};

StatusOr<std::pair<std::string, std::vector<uint8>>>
NVPTXCompiler::CompileTargetBinary(const HloModule* module,
                                   llvm::Module* llvm_module,
                                   GpuVersion gpu_version,
                                   se::StreamExecutor* stream_exec) {
  llvm::Module* selected_module = llvm_module;
  selected_module->setTargetTriple("mxc-metax-macahca");
  /* The completely correct datalayout should be `e-p:64:64-p1:64:64-p2:32:32-p3:32:32-p4:64:64-p5:32:32-p6:32:32-i64:64-v16:16-v24:32-v32:32-v48:64-v96:128-v192:256-v256:256-v512:512-v1024:1024-v2048:2048-n32:64-S32-A5-G1-ni:7`, but LLVM 10 does not support it, so we are using `e-p:64:64-p1:64:64-p2:32:32-p3:32:32-p4:64:64-p5:32:32-p6:32:32-i64:64-v16:16-v24:32-v32:32-v48:64-v96:128-v192:256-v256:256-v512:512-v1024:1024-v2048:2048-n32:64-S32-A5-ni:7` instead. This may cause issues later (to be tested).*/
  selected_module->setDataLayout("e-p:64:64-p1:64:64-p2:32:32-p3:32:32-p4:64:64-p5:32:32-p6:32:32-i64:64-v16:16-v24:32-v32:32-v48:64-v96:128-v192:256-v256:256-v512:512-v1024:1024-v2048:2048-n32:64-S32-A5-ni:7");

  llvm::legacy::PassManager pm;
  pm.add(new AllocaAddrSpace5Pass{});
  pm.add(new ForceReplaceToMACA{});
  pm.run(*selected_module);

  llvm::SmallString<128> llvm_bc_filename;
  std::error_code ec = llvm::sys::fs::createTemporaryFile("xla_maca_llvm", "bc", llvm_bc_filename);
  llvm::raw_fd_ostream llvm_bc_os(llvm_bc_filename, ec, llvm::sys::fs::OF_None);

  llvm::WriteBitcodeToFile(*selected_module, llvm_bc_os);
  llvm_bc_os.flush();

  LOG(WARNING) << "[XLA-MACA] llvm module written to: " << llvm_bc_filename.c_str();

  auto llvm_link = FindMACATool("llvm-link");
  if (llvm_link.empty()) {
    return xla::InternalError("failed to find llvm-link");
  }
  auto maca_path = std::getenv("MACA_PATH");
  if (!maca_path) {
    return xla::InternalError("failed to find MACA_PATH");
  }
  llvm::SmallString<128> linked_llvm_filename;
  std::string devicelib_filename = std::string(maca_path) + "/mxgpu_llvm/lib/libmaca_device_intrinsic.bc";
  std::string mathlib_filename = std::string(maca_path) + "/lib/maca_mathlib.bc";

  ec = llvm::sys::fs::createTemporaryFile("xla_maca_llvm", "linked.bc", linked_llvm_filename);
  std::vector<llvm::StringRef> llvm_link_args {
    llvm_link, "--only-needed", llvm_bc_filename, devicelib_filename, mathlib_filename,
    "-o", linked_llvm_filename,
  };

  std::string llvm_link_cmd;
  for (const auto &i : llvm_link_args) llvm_link_cmd += std::string(i) + " ";
  LOG(WARNING) << "[XLA-MACA] executing: " << llvm_link_cmd;

  std::string err_msg;
  if (llvm::sys::ExecuteAndWait(llvm_link, llvm_link_args, llvm::None, {}, 0, 0, &err_msg) != 0) {
    return xla::InternalError("failed to execute llvm-link to link LLVM IR: ", err_msg);
  }

  auto mxcc = FindMACATool("mxcc");
  if (mxcc.empty()) {
    return xla::InternalError("failed to find mxcc");
  }

  llvm::SmallString<128> object_filename;
  ec = llvm::sys::fs::createTemporaryFile("xla_maca_llvm", "o", object_filename);

  std::vector<llvm::StringRef> mxcc_args {
    mxcc, "--maca-path", maca_path, "--input-is-device",
    "--maca-link", "-fgpu-rdc", "--device-obj", linked_llvm_filename,
    "-o", object_filename,
  };

  std::string mxcc_cmd;
  for (const auto &i : mxcc_args) mxcc_cmd += std::string(i) + " ";
  LOG(WARNING) << "[XLA-MACA] executing: " << mxcc_cmd;

  if (llvm::sys::ExecuteAndWait(mxcc, mxcc_args, llvm::None, {}, 0, 0, &err_msg) != 0) {
    return xla::InternalError("failed to execute mxcc to compile LLVM IR: ", err_msg);
  }

  std::vector<uint8_t> cubin;
  llvm::ErrorOr<std::unique_ptr<llvm::MemoryBuffer>> ownedBuffer =
    llvm::MemoryBuffer::getFileOrSTDIN(object_filename);

  if (std::error_code E = ownedBuffer.getError()) {
    llvm::errs() << "Error reading file: " << object_filename << "\n";
    return xla::InternalError("failed to read the compiled object file");
  }

  llvm::MemoryBuffer* mb = ownedBuffer->get();

  const uint8_t* start = reinterpret_cast<const uint8_t*>(mb->getBufferStart());
  const uint8_t* end = reinterpret_cast<const uint8_t*>(mb->getBufferEnd());

  cubin.assign(start, end);

  return std::pair<std::string, std::vector<uint8_t>>(std::move(""),
                                                      std::move(cubin));
}

std::vector<uint8> NVPTXCompiler::CompilePtxOrGetCachedResult(
    se::StreamExecutor* stream_exec, const string& ptx, int cc_major,
    int cc_minor, const HloModuleConfig& hlo_module_config) {
  XLA_SCOPED_LOGGING_TIMER("NVPTXCompiler::CompilePtxOrGetCachedResult");
  tensorflow::profiler::TraceMe activity(
      "PTX->CUBIN", tensorflow::profiler::TraceMeLevel::kInfo);
  bool inserted;
  decltype(compilation_cache_.begin()) iter;
  // Pointers into compilation_cache_ where the ptx and (optional) cubin are
  // stored.
  const string* cache_ptx = nullptr;
  CompilationCacheValue* cache_value = nullptr;

  {
    tensorflow::mutex_lock lock(mutex_);
    std::tie(iter, inserted) = compilation_cache_.emplace(
        std::piecewise_construct,
        std::forward_as_tuple(ptx, cc_major, cc_minor),
        std::forward_as_tuple());
    cache_ptx = &iter->first.ptx;
    cache_value = &iter->second;
  }

  // Compile the ptx if it wasn't in the cache before we called this function.
  // Other threads asking for the same compilation key will block on
  // cache_value->mutex_ until compilation is done.
  {
    tensorflow::mutex_lock lock(cache_value->mutex_);
    if (inserted) {
      CHECK(!cache_value->compilation_done);
      if (!ptx.empty()) {
        StatusOr<std::vector<uint8>> maybe_cubin = se::cuda::CompilePtx(
            stream_exec->device_ordinal(), cache_ptx->c_str(),
            PtxOptsFromConfig(hlo_module_config));
        if (maybe_cubin.ok()) {
          cache_value->cubin_data = std::move(maybe_cubin).ValueOrDie();
          VLOG(2) << "Compiled PTX size:" << ptx.size()
                  << " CUBIN size: " << cache_value->cubin_data.size();
        } else {
          bool log_warning = true;
          if (maybe_cubin.status().code() ==
              tensorflow::error::Code::NOT_FOUND) {
            // Missing ptxas is expected in some environments where CUDA SDK
            // binaries are not available. We don't want to spam logs with
            // identical warnings in this case.

            // TODO(jlebar): we should implement a LOG_FIRST_N and LOG_EVERY_N
            // for more general usage.
            static std::atomic<bool> warning_done(false);
            log_warning = !warning_done.exchange(true);
          }
          if (log_warning) {
            PrintCantFindCudaMessage(
                "Can't find ptxas binary in ${CUDA_DIR}/bin.  Will back to the "
                "GPU driver for PTX -> sass compilation.  This is OK so long "
                "as you don't see a warning below about an out-of-date driver "
                "version.",
                hlo_module_config);
          }

          // We're going to use the driver to JIT our PTX->SASS, so warn if
          // the JIT in the driver has known bugs.
          WarnIfBadDriverJITVersion();
        }
      }
      cache_value->compilation_done = true;
      cache_value->compilation_done_cv_.notify_all();
    } else {
      while (!cache_value->compilation_done) {
        cache_value->compilation_done_cv_.wait(lock);
      }
    }
  }

  CHECK(cache_value != nullptr);
  CHECK(cache_value->compilation_done);
  return cache_value->cubin_data;
}

}  // namespace gpu
}  // namespace xla
