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
#include "llvm/Transforms/Utils/Cloning.h"
#include "tensorflow/compiler/xla/hlo/ir/hlo_opcode.h"
#include "tensorflow/compiler/xla/service/algebraic_simplifier.h"
#include "tensorflow/compiler/xla/service/call_inliner.h"
#include "tensorflow/compiler/xla/service/convert_mover.h"
#include "tensorflow/compiler/xla/service/dump.h"
#include "tensorflow/compiler/xla/service/float_normalization.h"
#include "tensorflow/compiler/xla/service/float_support.h"
#include "tensorflow/compiler/xla/service/gpu/cublas_cudnn.h"
#include "tensorflow/compiler/xla/service/gpu/cublas_pad_for_gemms.h"
#include "tensorflow/compiler/xla/service/gpu/cudnn_fused_conv_rewriter.h"
#include "tensorflow/compiler/xla/service/gpu/cudnn_pad_for_convolutions.h"
#include "tensorflow/compiler/xla/service/gpu/cudnn_simplify_padding.h"
#include "tensorflow/compiler/xla/service/gpu/cudnn_vectorize_convolutions.h"
#include "tensorflow/compiler/xla/service/gpu/cusolver_rewriter.h"
#include "tensorflow/compiler/xla/service/gpu/gpu_asm_opts_util.h"
#include "tensorflow/compiler/xla/service/gpu/gpu_conv_padding_legalization.h"
#include "tensorflow/compiler/xla/service/gpu/gpu_conv_rewriter.h"
#include "tensorflow/compiler/xla/service/gpu/gpu_serializable_autotuner.h"
#include "tensorflow/compiler/xla/service/gpu/ir_emission_utils.h"
#include "tensorflow/compiler/xla/service/gpu/llvm_gpu_backend/gpu_backend_lib.h"
#include "tensorflow/compiler/xla/service/gpu/metrics.h"
#include "tensorflow/compiler/xla/service/gpu/target_constants.h"
#include "tensorflow/compiler/xla/service/gpu/triangular_solve_rewriter.h"
#include "tensorflow/compiler/xla/service/hlo_constant_folding.h"
#include "tensorflow/compiler/xla/service/hlo_pass_fix.h"
#include "tensorflow/compiler/xla/service/hlo_pass_pipeline.h"
#include "tensorflow/compiler/xla/service/hlo_verifier.h"
#include "tensorflow/compiler/xla/service/llvm_ir/llvm_util.h"
#include "tensorflow/compiler/xla/service/reshape_mover.h"
#include "tensorflow/compiler/xla/service/tuple_simplifier.h"
#include "tensorflow/compiler/xla/stream_executor/cuda/cuda_diagnostics.h"
#include "tensorflow/compiler/xla/stream_executor/cuda/cuda_platform_id.h"
#include "tensorflow/compiler/xla/stream_executor/device_description.h"
#include "tensorflow/compiler/xla/stream_executor/gpu/asm_compiler.h"
#include "tensorflow/compiler/xla/util.h"
#include "tensorflow/tsl/platform/path.h"
#include "tensorflow/tsl/platform/status.h"
#include "tensorflow/tsl/platform/statusor.h"
#include "tensorflow/tsl/profiler/lib/traceme.h"
#include "tensorflow/tsl/util/env_var.h"

namespace xla {
namespace gpu {
namespace {

class ConvBfloat16Support : public FloatSupport {
 public:
  explicit ConvBfloat16Support(
      se::dnn::VersionInfo cudnn_version,
      se::CudaComputeCapability cuda_compute_capability)
      : FloatSupport(BF16),
        is_conv_bf16_supported_((cudnn_version.major_version() > 8 ||
                                 (cudnn_version.major_version() == 8 &&
                                  cudnn_version.minor_version() >= 2)) &&
                                cuda_compute_capability.IsAtLeast(
                                    se::CudaComputeCapability::AMPERE)) {}

  bool SupportsLowPrecisionOperand(const HloInstruction& hlo,
                                   int64_t operand_index) const override {
    return (hlo.opcode() != HloOpcode::kConvolution) || is_conv_bf16_supported_;
  }

  bool SupportsLowPrecisionOutput(const HloInstruction& hlo) const override {
    return (hlo.opcode() != HloOpcode::kConvolution) || is_conv_bf16_supported_;
  }

 private:
  bool is_conv_bf16_supported_;
};

}  // namespace

Status NVPTXCompiler::OptimizeHloConvolutionCanonicalization(
    HloModule* hlo_module, GpuVersion gpu_version,
    se::dnn::VersionInfo dnn_version,
    se::DeviceMemoryAllocator* device_allocator) {
  auto cuda_compute_capability =
      std::get<se::CudaComputeCapability>(gpu_version);
  // Convert convolutions into CustomCalls to cudnn, then canonicalize them
  // (GpuConvPaddingLegalization). Also expand cuSolver calls.
  HloPassPipeline pipeline("conv_canonicalization");
  pipeline.AddInvariantCheckerDebug<HloVerifier>(
      /*layout_sensitive=*/false,
      /*allow_mixed_precision=*/false);

  // Convert upsupported bf16 convolutions to f32.
  ConvBfloat16Support conv_bf16_support(dnn_version, cuda_compute_capability);
  pipeline.AddPass<FloatNormalization>(&conv_bf16_support);

  pipeline.AddPass<GpusolverRewriter>();
  pipeline.AddPass<GpuConvRewriter>();
  pipeline.AddPass<CudnnFusedConvRewriter>(cuda_compute_capability);
  pipeline.AddPass<GpuConvPaddingLegalization>();
  pipeline.AddPass<CudnnPadForConvolutions>(cuda_compute_capability);
  pipeline.AddPass<CudnnVectorizeConvolutions>(cuda_compute_capability,
                                               dnn_version);
  // The conv padding/vectorization passes which we need to get rid of.  They
  // also leave behind unnecessary tuple/get-tuple-element pairs that
  // TupleSimplifier fixes.
  pipeline.AddPass<CallInliner>();
  pipeline.AddPass<TupleSimplifier>();

  AlgebraicSimplifierOptions algsimp_options;
  algsimp_options.set_enable_conv_operand_swap(false);
  algsimp_options.set_unconditionally_simplify_reduce_of_transpose_or_reshape(
      true);
  pipeline.AddPass<HloPassFix<AlgebraicSimplifier>>(algsimp_options);

  // CudnnSimplifyPadding gets rid of some padding introduced by
  // CudnnPadForConvolutions and used by CudnnVectorizeConvolutions.  The
  // pattern-matches in this pass need to be run after inlining and simplifying
  // tuples from CudnnVectorizeConvolutions.  We also need to run algsimp to
  // e.g. clean up unnecessary nop `convert`s.
  pipeline.AddPass<CudnnSimplifyPadding>();

  // tf2xla bridge, DepthwiseConvolutionConverter, GpuConvRewriter, and
  // CudnnSimplifyPadding introduce reshapes and transposes.
  pipeline.AddPass<HloPassFix<ReshapeMover>>();
  // The reshapes and transposes can possibly be eliminated using
  // AlgebraicSimplifier. ConvertMover and ReshapeMover fight with each other.
  // ConvertMover wants to move some converts down the graph, but ReshapeMover
  // wants to move them up the graph. We run ConvertMover and algsimp to a fixed
  // point.
  [&, &pipeline = pipeline.AddPass<HloPassFix<HloPassPipeline>>(
          "simplify_after_conv_canonicalization")] {
    pipeline.AddPass<ConvertMover>();
    pipeline.AddPass<AlgebraicSimplifier>(algsimp_options);
  }();

  // GpuConvRewriter, GpuConvPaddingLegalization and
  // CudnnConvPadForTensorCores may add instructions which can be simplified
  // by constant folding.
  pipeline.AddPass<HloConstantFolding>();
  TF_RETURN_IF_ERROR(pipeline.Run(hlo_module).status());

  return OkStatus();
}

Status NVPTXCompiler::OptimizeHloPostLayoutAssignment(
    HloModule* hlo_module, se::StreamExecutor* stream_exec,
    const CompileOptions& options, const GpuTargetConfig& gpu_target_config,
    const AutotuneResults* autotune_results) {
  HloPassPipeline pre_pipeline("nvptx post-layout_assignment part 1");

  // This needs to run before GemmRewriter, which is part of
  // OptimizeHloPostLayoutAssignment().
  auto cuda_compute_capability =
      std::get<se::CudaComputeCapability>(gpu_target_config.gpu_version);
  if (cuda_compute_capability.IsAtLeast(se::CudaComputeCapability::AMPERE)) {
    pre_pipeline.AddPass<CublasPadForGemms>(cuda_compute_capability,
                                            PrimitiveType::BF16,
                                            /*pad_to_multiple_of=*/8);
  }
  if (cuda_compute_capability.IsAtLeast(se::CudaComputeCapability::VOLTA)) {
    // Pad gemms over S8 to multiples of 4 so cuBLAS can run them.
    pre_pipeline.AddPass<CublasPadForGemms>(cuda_compute_capability,
                                            PrimitiveType::S8,
                                            /*pad_to_multiple_of=*/4);

    // Pad the dimensions of matrices in dot operations to multiples of 8.
    pre_pipeline.AddPass<CublasPadForGemms>(cuda_compute_capability,
                                            PrimitiveType::F16,
                                            /*pad_to_multiple_of=*/8);
  }
  // Padding a gemm operand that's a constant results in pad(constant).  Run
  // constant-folding to simplify this into a new constant.
  pre_pipeline.AddPass<HloConstantFolding>();
  TF_RETURN_IF_ERROR(pre_pipeline.Run(hlo_module).status());

  TF_RETURN_IF_ERROR(GpuCompiler::OptimizeHloPostLayoutAssignment(
      hlo_module, stream_exec, options, gpu_target_config, autotune_results));

  HloPassPipeline post_pipeline("nvptx post-layout_assignment part 2");

  // Transform TriangularSolve ops into custom-calls, so we can add temp
  // memory.
  post_pipeline.AddPass<TriangularSolveRewriter>();

  TF_RETURN_IF_ERROR(post_pipeline.Run(hlo_module).status());

  return OkStatus();
}

namespace {
std::optional<bool> CanShareBufferHint(const HloInstruction* user,
                                       const HloInstruction* operand,
                                       const ShapeIndex& user_index) {
  switch (user->opcode()) {
    case HloOpcode::kAllReduce:
      // NCCL all-reduce can be performed in-place.
      return user->operand_count() == 1 ||
             (user_index.size() == 1 &&
              user->operand(user_index[0]) == operand);
    case HloOpcode::kCustomCall:
      // The matrix bias operand can be overwritten in-place.
      if (user->custom_call_target() == kCublasLtMatmulCallTarget) {
        GemmBackendConfig config =
            std::move(user->backend_config<GemmBackendConfig>()).value();
        return (config.beta() != 0.) && user->operand(2) == operand;
      }
      // The operand of cholesky can be shared with the first output.
      if (user->custom_call_target() == kCusolverCholeskyCallTarget) {
        return user_index.size() == 1 && user_index[0] == 0;
      }
      return false;
    default:
      return std::nullopt;
  }
}

// Try to load ptx from files defined in the FLAGS. If successful, return true.
bool MaybeLoadPtxFromFile(const HloModuleConfig module_config,
                          const HloModule* module, std::string* ptx) {
  // If the xla_gpu_ptx_file option is set, be explicit if a file is used
  // and warn when a file is not used to ease catching typo in filename.
  std::string prefix = xla::FilenameFor(*module, "", *ptx);
  std::string matched_filename;
  for (const std::string& full_filename :
       module_config.debug_options().xla_gpu_ptx_file()) {
    // To ease comparing many PTX versions, accept different suffixes then
    // the original filename.
    auto filename = tsl::io::Basename(full_filename);
    if (absl::StartsWith(filename, prefix)) {
      matched_filename = full_filename;
      VLOG(1) << "RunBackend() - Will load PTX from file: " << full_filename;
      break;
    }
  }
  if (!module_config.debug_options().xla_gpu_ptx_file().empty() &&
      matched_filename.empty()) {
    VLOG(1) << "RunBackend() - For module with prefix '" << prefix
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

// Try to load textual LLVM IR from files defined in the FLAGS. If
// successful, return the llvm::Module, otherwise return nullptr.
std::unique_ptr<llvm::Module> MaybeLoadLLVMFromFile(const HloModule* module,
                                                    llvm::Module* llvm_module) {
  // If the xla_gpu_llvm_ir_file option is set, be explicit if a file is used
  // and warn when a file is not used to ease catching typo in filename.
  if (module == nullptr) {
    return nullptr;
  }

  std::string prefix = xla::FilenameFor(*module, "", "");
  auto xla_gpu_llvm_ir_file =
      module->config().debug_options().xla_gpu_llvm_ir_file();
  auto matched_filename = absl::c_find_if(
      xla_gpu_llvm_ir_file, [prefix](const std::string& full_filename) {
        // To ease comparing many LLVM versions, accept different suffixes then
        // the original filename.
        return absl::StartsWith(tsl::io::Basename(full_filename), prefix);
      });
  if (!xla_gpu_llvm_ir_file.empty() &&
      matched_filename == std::end(xla_gpu_llvm_ir_file)) {
    VLOG(1) << "RunBackend() - For module with prefix '" << prefix
            << "', we did not found a LLVM file to load.";
  }

  if (matched_filename != std::end(xla_gpu_llvm_ir_file)) {
    VLOG(1) << "RunBackend() - Will load LLVM from file: " << *matched_filename;
    llvm::LLVMContext& context = llvm_module->getContext();
    llvm::SMDiagnostic err;
    std::unique_ptr<llvm::Module> loaded_module =
        llvm::parseIRFile(*matched_filename, err, context);

    if (!loaded_module) {
      err.print("ERR", llvm::errs());
      LOG(FATAL) << "Failed to load an LLVM file. It is probably invalid LLVM.";
    }
    // Overwrite the dumped not optimized LLVM to show which one will be used.
    llvm_ir::DumpIrIfEnabled(*module, *loaded_module, /*optimized=*/false);
    return loaded_module;
  }
  return nullptr;
}

}  // namespace

// Prints a warning if the ptx->sass JIT in the driver has known bugs.
//
// Using such a driver only a problem if we fail to use ptxas to compile our ptx
// and have to use the driver instead, so you should only call this function if
// we're going to use the driver JIT.
//
// Only prints a warning the first time it's called.
void WarnIfBadDriverJITVersion() {
  static absl::once_flag run_once;
  absl::call_once(run_once, [] {
    auto version_or_status = se::cuda::Diagnostician::FindKernelDriverVersion();
    if (!version_or_status.ok()) {
      LOG(WARNING) << "Couldn't read CUDA driver version.";
      return;
    }
    se::cuda::DriverVersion version = version_or_status.value();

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

NVPTXCompiler::NVPTXCompiler()
    : GpuCompiler(stream_executor::cuda::kCudaPlatformId, nvptx::TargetTriple(),
                  nvptx::DataLayout()) {}

HloDataflowAnalysis::CanShareBuffer NVPTXCompiler::GetCanShareBuffer() {
  return &CanShareBufferHint;
}

GpuVersion NVPTXCompiler::GetGpuVersion(se::StreamExecutor* stream_exec) {
  return stream_exec->GetDeviceDescription().cuda_compute_capability();
}

constexpr const uint8_t kPtxPrefix[] = {'P', 'T', 'X', ':', ' '};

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
  std::string xcore;
  ForceReplaceToMACA(std::string xcore) : ModulePass(ID) {
    this->xcore = xcore;
  }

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
    changed |= replaceFunc(m, "__nv_atan2", "mc_math_func_atan2");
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
    return replaceFunc(m, old_name, new_name, [](auto v) { return v; }, [](auto v) { return v; });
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
        // we cannot use metaxgpu_kernel without
        // changing the source code of LLVM,
        // so here we use PTX_Kernel instead as a mark
        func->setCallingConv(llvm::CallingConv::PTX_Kernel);
        func->addFnAttr("target-cpu", xcore);
        std::string target_features = "+" + xcore;
        func->addFnAttr("target-features", target_features);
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

      NewAI->setAlignment(AI->getAlign());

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

struct BFloat16LoweringPass : public llvm::PassInfoMixin<BFloat16LoweringPass> {
  llvm::FunctionCallee getOrInsertFloatToBFloat16(llvm::Module &M) {
    llvm::LLVMContext &Ctx = M.getContext();
    llvm::FunctionType *FTy = llvm::FunctionType::get(
        llvm::Type::getInt16Ty(Ctx), {llvm::Type::getFloatTy(Ctx)}, false);
    return M.getOrInsertFunction("mc_math_func___float2bfloat16", FTy);
  }

  llvm::FunctionCallee getOrInsertBFloat16ToFloat(llvm::Module &M) {
    llvm::LLVMContext &Ctx = M.getContext();
    llvm::FunctionType *FTy = llvm::FunctionType::get(
        llvm::Type::getFloatTy(Ctx), {llvm::Type::getInt16Ty(Ctx)}, false);
    return M.getOrInsertFunction("mc_math_func___bfloat162float", FTy);
  }

  llvm::PreservedAnalyses run(llvm::Module &M, llvm::ModuleAnalysisManager &) {
    llvm::LLVMContext &Ctx = M.getContext();

    llvm::FunctionCallee FloatToBF16Func = getOrInsertFloatToBFloat16(M);
    llvm::FunctionCallee BF16ToFloatFunc = getOrInsertBFloat16ToFloat(M);

    llvm::SmallVector<llvm::Instruction *> ToErase;

    for (llvm::Function &F : M) {
      for (llvm::BasicBlock &BB : F) {
        for (auto It = BB.begin(), End = BB.end(); It != End;) {
          llvm::Instruction *I = &*It++;
          llvm::IRBuilder<> B(I);

          if (auto *LI = llvm::dyn_cast<llvm::LoadInst>(I)) {
            if (LI->getType()->isBFloatTy()) {
              llvm::Value *NewLoad =
                  B.CreateLoad(llvm::Type::getInt16Ty(Ctx), LI->getPointerOperand());
              LI->replaceAllUsesWith(NewLoad);
              ToErase.push_back(LI);
            }
          } else if (auto *SI = llvm::dyn_cast<llvm::StoreInst>(I)) {
            if (SI->getValueOperand()->getType()->isBFloatTy()) {
              llvm::Value *Val = SI->getValueOperand();
              llvm::Value *IntVal = B.CreateBitCast(Val, llvm::Type::getInt16Ty(Ctx));
              B.CreateStore(IntVal, SI->getPointerOperand());
              ToErase.push_back(SI);
            }
          } else if (auto *Cast = llvm::dyn_cast<llvm::FPExtInst>(I)) {
            if ((Cast->getSrcTy()->isBFloatTy() || Cast->getSrcTy()->isIntegerTy(16)) && Cast->getDestTy()->isFloatTy()) {
              llvm::Value *Input = Cast->getOperand(0);
              if (Input->getType()->isBFloatTy()) Input = B.CreateBitCast(Input, llvm::Type::getInt16Ty(Ctx));
              llvm::Value *Call = B.CreateCall(BF16ToFloatFunc, {Input});
              Cast->replaceAllUsesWith(Call);
              ToErase.push_back(Cast);
            }
          } else if (auto *Cast = llvm::dyn_cast<llvm::FPTruncInst>(I)) {
            if (Cast->getSrcTy()->isFloatTy() && (Cast->getDestTy()->isBFloatTy() || Cast->getDestTy()->isIntegerTy(16))) {
              llvm::Value *Input = Cast->getOperand(0);
              llvm::Value *Call = B.CreateCall(FloatToBF16Func, {Input});
              Cast->replaceAllUsesWith(Call);
              ToErase.push_back(Cast);
            }
          } else if (auto *Phi = llvm::dyn_cast<llvm::PHINode>(I)) {
            if (Phi->getType()->isBFloatTy()) {
              llvm::PHINode *NewPhi = llvm::PHINode::Create(
                  llvm::Type::getInt16Ty(Ctx), Phi->getNumIncomingValues(), "", Phi);

              for (unsigned i = 0; i < Phi->getNumIncomingValues(); ++i) {
                llvm::Value *InVal = Phi->getIncomingValue(i);
                llvm::BasicBlock *InBB = Phi->getIncomingBlock(i);
                llvm::IRBuilder<> BBBuilder(InBB->getTerminator());

                if (InVal->getType()->isBFloatTy()) InVal = BBBuilder.CreateBitCast(InVal, llvm::Type::getInt16Ty(Ctx));
                NewPhi->addIncoming(InVal, InBB);
              }

              Phi->replaceAllUsesWith(NewPhi);
              ToErase.push_back(Phi);
            }
          } else if (auto *Sel = llvm::dyn_cast<llvm::SelectInst>(I)) {
            if (Sel->getType()->isBFloatTy()) {
              llvm::Value *TrueVal = Sel->getTrueValue();
              if (TrueVal->getType()->isBFloatTy()) TrueVal = B.CreateBitCast(TrueVal, llvm::Type::getInt16Ty(Ctx));
              llvm::Value *FalseVal = Sel->getFalseValue();
              if (FalseVal->getType()->isBFloatTy()) FalseVal = B.CreateBitCast(FalseVal, llvm::Type::getInt16Ty(Ctx));
              llvm::Value *NewSel = B.CreateSelect(Sel->getCondition(), TrueVal, FalseVal);
              Sel->replaceAllUsesWith(NewSel);
              ToErase.push_back(Sel);
            }
          } else if (auto *SI2F = llvm::dyn_cast<llvm::SIToFPInst>(I)) {
            if (SI2F->getDestTy()->isBFloatTy()) {
              llvm::Value *IntVal = SI2F->getOperand(0);
              llvm::Value *FloatVal = B.CreateSIToFP(IntVal, llvm::Type::getFloatTy(Ctx));
              llvm::Value *BFloatInt = B.CreateCall(FloatToBF16Func, {FloatVal});
              SI2F->replaceAllUsesWith(BFloatInt);
              ToErase.push_back(SI2F);
            }
          } else if (auto *FP2SI = llvm::dyn_cast<llvm::FPToSIInst>(I)) {
            if (FP2SI->getOperand(0)->getType()->isBFloatTy() || FP2SI->getOperand(0)->getType()->isIntegerTy(16)) {
              llvm::Value *BFloatVal = FP2SI->getOperand(0);
              if (BFloatVal->getType()->isBFloatTy()) BFloatVal = B.CreateBitCast(BFloatVal, llvm::Type::getInt16Ty(Ctx));
              llvm::Value *AsFloat = B.CreateCall(BF16ToFloatFunc, {BFloatVal});
              llvm::Value *IntVal = B.CreateFPToSI(AsFloat, FP2SI->getType());
              FP2SI->replaceAllUsesWith(IntVal);
              ToErase.push_back(FP2SI);
            }
          } else if (auto *UI2F = llvm::dyn_cast<llvm::UIToFPInst>(I)) {
            if (UI2F->getDestTy()->isBFloatTy()) {
              llvm::Value *IntVal = UI2F->getOperand(0);
              llvm::Value *FloatVal = B.CreateUIToFP(IntVal, llvm::Type::getFloatTy(Ctx));
              llvm::Value *BFloatInt = B.CreateCall(FloatToBF16Func, {FloatVal});
              UI2F->replaceAllUsesWith(BFloatInt);
              ToErase.push_back(UI2F);
            }
          } else if (auto *FP2UI = llvm::dyn_cast<llvm::FPToUIInst>(I)) {
            if (FP2UI->getOperand(0)->getType()->isBFloatTy() || FP2UI->getOperand(0)->getType()->isIntegerTy(16)) {
              llvm::Value *BFloatVal = FP2UI->getOperand(0);
              if (BFloatVal->getType()->isBFloatTy()) BFloatVal = B.CreateBitCast(BFloatVal, llvm::Type::getInt16Ty(Ctx));
              llvm::Value *AsFloat = B.CreateCall(BF16ToFloatFunc, {BFloatVal});
              llvm::Value *IntVal = B.CreateFPToUI(AsFloat, FP2UI->getType());
              FP2UI->replaceAllUsesWith(IntVal);
              ToErase.push_back(FP2UI);
            }
          } else if (auto *FC = llvm::dyn_cast<llvm::FCmpInst>(I)) {
            llvm::Type *Ty = FC->getOperand(0)->getType();
            if (Ty->isBFloatTy() || Ty->isIntegerTy(16)) {
              llvm::Value *A = FC->getOperand(0);
              llvm::Value *BVal = FC->getOperand(1);

              if (A->getType()->isBFloatTy()) A = B.CreateBitCast(A, llvm::Type::getInt16Ty(Ctx));
              if (BVal->getType()->isBFloatTy()) BVal = B.CreateBitCast(BVal, llvm::Type::getInt16Ty(Ctx));

              llvm::Value *AFloat = B.CreateCall(BF16ToFloatFunc, {A});
              llvm::Value *BFloat = B.CreateCall(BF16ToFloatFunc, {BVal});

              llvm::Value *NewCmp = B.CreateFCmp(FC->getPredicate(), AFloat, BFloat);
              FC->replaceAllUsesWith(NewCmp);
              ToErase.push_back(FC);
            }
          } else if (auto *Insert = llvm::dyn_cast<llvm::InsertElementInst>(I)) {
            auto *VecTy = llvm::dyn_cast<llvm::VectorType>(Insert->getType());
            if (VecTy && VecTy->getElementType()->isBFloatTy()) {
              llvm::Value *Vec = Insert->getOperand(0);
              llvm::Value *Elem = Insert->getOperand(1);
              llvm::Value *Index = Insert->getOperand(2);

              auto *NewVecTy = llvm::VectorType::get(llvm::Type::getInt16Ty(Ctx), VecTy->getElementCount());
              if (llvm::isa<llvm::ConstantAggregateZero>(Vec)) {
                Vec = llvm::ConstantAggregateZero::get(NewVecTy);
              } else if (llvm::Constant *C = llvm::dyn_cast<llvm::Constant>(Vec)) {
                Vec = llvm::ConstantExpr::getBitCast(C, NewVecTy);
              } else {
                Vec = B.CreateBitCast(Vec, NewVecTy);
              }
              if (Elem->getType()->isBFloatTy()) Elem = B.CreateBitCast(Elem, llvm::Type::getInt16Ty(Ctx));

              llvm::Value *NI = B.CreateInsertElement(Vec, Elem, Index);
              Insert->replaceAllUsesWith(NI);
              ToErase.push_back(Insert);
            }
          }
        }
      }
    }

    for (llvm::Instruction *I : ToErase) {
      I->eraseFromParent();
    }

    std::vector<llvm::Function *> ToProcess;
    for (llvm::Function &F : M) {
      if (F.isDeclaration()) continue;
      if (F.getReturnType()->isBFloatTy()) {
        ToProcess.push_back(&F);
      }
    }

    for (auto *F : ToProcess) {
      auto *I16 = llvm::Type::getInt16Ty(Ctx);
      auto *NewFTy = llvm::FunctionType::get(I16, F->getFunctionType()->params(), F->isVarArg());
      auto *NewF = llvm::Function::Create(NewFTy, F->getLinkage(), F->getAddressSpace(), F->getName(), F->getParent());

      llvm::ValueToValueMapTy VMap;
      auto NewArgIt = NewF->arg_begin();
      for (llvm::Argument &OldArg : F->args()) {
        llvm::Argument &NewArg = *NewArgIt++;
        NewArg.setName(OldArg.getName());
        VMap[&OldArg] = &NewArg;
      }

      llvm::SmallVector<llvm::ReturnInst *, 4> Returns;
      llvm::CloneFunctionInto(NewF, F, VMap, llvm::CloneFunctionChangeType::DifferentModule, Returns);

      for (llvm::User *U : F->users()) {
        if (llvm::CallInst *CI = llvm::dyn_cast<llvm::CallInst>(U)) {
          llvm::IRBuilder<> Builder(CI);
          std::vector<llvm::Value *> Args(CI->arg_begin(), CI->arg_end());

          llvm::CallInst *NewCI = Builder.CreateCall(NewF, Args);
          CI->replaceAllUsesWith(NewCI);
          CI->eraseFromParent();
        }
      }
      F->eraseFromParent();
    }

    return llvm::PreservedAnalyses::none();
  }
};

struct BFloat16LoweringLegacyPass : public llvm::ModulePass {
  inline static char ID = 0;
  BFloat16LoweringLegacyPass() : llvm::ModulePass(ID) {}

  bool runOnModule(llvm::Module &M) override {
    BFloat16LoweringPass P;
    llvm::ModuleAnalysisManager DummyAM;
    P.run(M, DummyAM);
    return true;
  }
};

StatusOr<std::pair<std::string, std::vector<uint8_t>>>
NVPTXCompiler::CompileTargetBinary(const HloModuleConfig& module_config,
                                   llvm::Module* llvm_module,
                                   GpuVersion gpu_version, bool relocatable,
                                   const HloModule* debug_module) {
  std::unique_ptr<llvm::Module> loaded_module =
      MaybeLoadLLVMFromFile(debug_module, llvm_module);
  llvm::Module* selected_module = nullptr;
  if (loaded_module) {
    selected_module = loaded_module.get();
  } else {
    selected_module = llvm_module;
  }

  auto ccMACA = std::get<se::CudaComputeCapability>(gpu_version);
  std::string xcore = "xcore" + std::to_string(ccMACA.maca_major) + "00";

  selected_module->setTargetTriple("mxc-metax-macahca");
  selected_module->setDataLayout("e-p:64:64-p1:64:64-p2:32:32-p3:32:32-p4:64:64-p5:32:32-p6:32:32-i64:64-v16:16-v24:32-v32:32-v48:64-v96:128-v192:256-v256:256-v512:512-v1024:1024-v2048:2048-n32:64-S32-A5-G1-ni:7");

  auto maca_path = std::getenv("MACA_PATH");
  if (!maca_path) {
    return absl::Status(absl::StatusCode::kInternal,
                        "failed to find MACA_PATH");
  }

  llvm::legacy::PassManager pm;
  pm.add(new AllocaAddrSpace5Pass{});
  pm.add(new ForceReplaceToMACA{xcore});
  pm.add(new BFloat16LoweringLegacyPass{});
  pm.run(*selected_module);

  llvm::SmallString<128> llvm_filename;

  std::error_code ec;
  // use absolute path for modify IR
  const char *path = getenv("KERNEL_TEMP_IR_PATH");
  if (path && path[0] != '\0') {
    llvm_filename.assign(path);
  } else {
    ec = llvm::sys::fs::createTemporaryFile("xla_maca_llvm", "ll",
                                            llvm_filename);
    llvm::raw_fd_ostream llvm_bc_os(llvm_filename, ec, llvm::sys::fs::OF_None);
    selected_module->print(llvm_bc_os, nullptr);
  }

  LOG(WARNING) << "[XLA-MACA] llvm module written to: " << llvm_filename.c_str();

  // add metaxgpu_kernel attr to kernel
  llvm::sys::ExecuteAndWait("/bin/sed", {
    "/bin/sed", "-i",
    "s/ptx_kernel/metaxgpu_kernel/g", llvm_filename
  });

  auto llvm_link = FindMACATool("llvm-link");
  if (llvm_link.empty()) {
    return absl::Status(absl::StatusCode::kInternal,
                        "failed to find llvm-link");
  }

  llvm::SmallString<128> linked_llvm_filename;
  std::string devicelib_filename = std::string(maca_path) + "/mxgpu_llvm/lib/libmaca_" + xcore + "_device_intrinsic.bc";
  
  ec = llvm::sys::fs::createTemporaryFile("xla_maca_llvm", "linked.ll", linked_llvm_filename);
  std::vector<llvm::StringRef> llvm_link_args {
    llvm_link, "--only-needed", llvm_filename, devicelib_filename,
    "-o", linked_llvm_filename,
  };

  std::string llvm_link_cmd;
  for (const auto &i : llvm_link_args) llvm_link_cmd += std::string(i) + " ";
  LOG(WARNING) << "[XLA-MACA] executing: " << llvm_link_cmd;

  std::string err_msg;
  if (llvm::sys::ExecuteAndWait(llvm_link, llvm_link_args, std::nullopt, {}, 0, 0, &err_msg) != 0) {
    return absl::Status(absl::StatusCode::kInternal,
                        "failed to execute llvm-link to link LLVM IR: " + err_msg);
  }

  auto mxcc = FindMACATool("mxcc");
  if (mxcc.empty()) {
    return absl::Status(absl::StatusCode::kInternal,
                        "failed to find mxcc");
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

  if (llvm::sys::ExecuteAndWait(mxcc, mxcc_args, std::nullopt, {}, 0, 0, &err_msg) != 0) {
    return absl::Status(absl::StatusCode::kInternal,
                        "failed to execute mxcc to compile LLVM IR: " + err_msg);
  }

  std::vector<uint8_t> cubin;
  llvm::ErrorOr<std::unique_ptr<llvm::MemoryBuffer>> ownedBuffer =
    llvm::MemoryBuffer::getFileOrSTDIN(object_filename, /* Is<Binary> */ true);

  if (std::error_code E = ownedBuffer.getError()) {
    llvm::errs() << "Error reading file: " << object_filename << "\n";
    return absl::Status(absl::StatusCode::kInternal,
      "failed to read the compiled object file");
  }

  llvm::MemoryBuffer* mb = ownedBuffer->get();

  const uint8_t* start = reinterpret_cast<const uint8_t*>(mb->getBufferStart());
  const uint8_t* end = reinterpret_cast<const uint8_t*>(mb->getBufferEnd());

  cubin.assign(start, end);

  return std::pair<std::string, std::vector<uint8_t>>(std::move(""),
                                                      std::move(cubin));
}

std::vector<uint8_t> NVPTXCompiler::CompileGpuAsmOrGetCachedResult(
    const std::string& ptx, se::CudaComputeCapability cc,
    const HloModuleConfig& hlo_module_config, absl::string_view module_name,
    bool relocatable) {
  XLA_SCOPED_LOGGING_TIMER(absl::StrCat(
      "NVPTXCompiler::CompileGpuAsmOrGetCachedResult for ", module_name));
  tsl::profiler::TraceMe activity("PTX->CUBIN",
                                  tsl::profiler::TraceMeLevel::kInfo);
  bool inserted;
  decltype(compilation_cache_.begin()) iter;
  // Pointers into compilation_cache_ where the ptx and (optional) cubin are
  // stored.
  const std::string* cache_ptx = nullptr;
  CompilationCacheValue* cache_value = nullptr;

  {
    absl::MutexLock lock(&mutex_);
    std::tie(iter, inserted) = compilation_cache_.emplace(
        std::piecewise_construct,
        std::forward_as_tuple(ptx, cc.major, cc.minor, relocatable),
        std::forward_as_tuple());
    cache_ptx = &iter->first.ptx;
    cache_value = &iter->second;
  }

  // Compile the ptx if it wasn't in the cache before we called this function.
  // Other threads asking for the same compilation key will block on
  // cache_value->mutex_ until compilation is done.
  {
    absl::MutexLock lock(&cache_value->mutex);
    if (inserted) {
      CHECK(!cache_value->compilation_done);
      if (!ptx.empty()) {
        se::GpuAsmOpts ptxas_config =
            PtxOptsFromDebugOptions(hlo_module_config.debug_options());
        if (relocatable) {
          ptxas_config.extra_flags.push_back("-c");
        }
        uint64_t start_usecs = tsl::Env::Default()->NowMicros();

        StatusOr<std::vector<uint8_t>> maybe_cubin = se::CompileGpuAsm(
            cc.major, cc.minor, cache_ptx->c_str(), ptxas_config);

        if (maybe_cubin.ok()) {
          uint64_t end_usecs = tsl::Env::Default()->NowMicros();
          // This won't record values for calls that error out (because if they
          // error out we have no way of telling how far through the process we
          // got).
          RecordPtxToCubinDuration(end_usecs - start_usecs);
          cache_value->cubin_data = std::move(maybe_cubin).value();
          VLOG(1) << "Compiled PTX size:" << ptx.size()
                  << " CUBIN size: " << cache_value->cubin_data.size();
        } else {
          if (maybe_cubin.status().code() == absl::StatusCode::kNotFound) {
            if (!hlo_module_config.debug_options()
                     .xla_gpu_unsafe_fallback_to_driver_on_ptxas_not_found()) {
              LOG(WARNING) << nvptx::CantFindCudaMessage(
                  "Can't find ptxas binary in ${CUDA_DIR}/bin.  Custom ptxas "
                  "location can be specified using $PATH.",
                  hlo_module_config.debug_options().xla_gpu_cuda_data_dir());
              LOG(FATAL)
                  << "Can't find ptxas binary.  You can pass the flag "
                     "--xla_gpu_unsafe_fallback_to_driver_on_ptxas_not_found "
                     "to use the GPU driver for compiling ptx instead. However "
                     "this option is discouraged and can lead to increased "
                     "memory consumptions and other subtle runtime issues.";
            }
            // Missing ptxas is expected in some environments where CUDA SDK
            // binaries are not available. We don't want to spam logs with
            // identical warnings in this case.

            LOG_FIRST_N(WARNING, 1) << nvptx::CantFindCudaMessage(
                "Can't find ptxas binary in ${CUDA_DIR}/bin.  Will back to "
                "the GPU driver for PTX -> sass compilation.  This is OK so "
                "long as you don't see a warning below about an out-of-date "
                "driver version. Custom ptxas location can be specified "
                "using $PATH.",
                hlo_module_config.debug_options().xla_gpu_cuda_data_dir());
          } else if (maybe_cubin.status().code() !=
                     absl::StatusCode::kUnimplemented) {
            // If unimplemented is returned, we fallback to the driver.
            LOG(FATAL) << "ptxas returned an error during compilation of ptx "
                          "to sass: '"
                       << maybe_cubin.status() << "'  "
                       << "If the error message indicates that a file could "
                          "not be written, please verify that sufficient "
                          "filesystem space is provided.";
          }

          // We're going to use the driver to JIT our PTX->SASS, so warn if
          // the JIT in the driver has known bugs.
          WarnIfBadDriverJITVersion();
        }
      }
      cache_value->compilation_done = true;
      cache_value->compilation_done_cv.SignalAll();
    } else {
      while (!cache_value->compilation_done) {
        cache_value->compilation_done_cv.Wait(&cache_value->mutex);
      }
    }
  }

  CHECK(cache_value != nullptr);
  CHECK(cache_value->compilation_done);
  return cache_value->cubin_data;
}

static bool UseNvlink(const std::string& preferred_cuda_dir) {
  const bool use_nvlink_by_default =
#ifdef TF_DISABLE_NVLINK_BY_DEFAULT
      false;
#else
      true;
#endif
  bool use_nvlink;
  TF_CHECK_OK(tsl::ReadBoolFromEnvVar("TF_USE_NVLINK_FOR_PARALLEL_COMPILATION",
                                      /*default_val=*/
                                      use_nvlink_by_default, &use_nvlink));

  if (!use_nvlink) {
    return false;
  }

  // Make sure nvlink exists and is executable.
  const std::string bin_path =
      se::FindCudaExecutable("nvlink", preferred_cuda_dir);
  return se::GetToolVersion(bin_path).ok();
}

StatusOr<bool> NVPTXCompiler::CanUseLinkModules(
    const HloModuleConfig& hlo_module_config) {
  // TODO(phawkins): rather than comparing version numbers, it might be more
  // robust if we simply tried to link something the first time we compile.
  auto ptxas_config =
      PtxOptsFromDebugOptions(hlo_module_config.debug_options());

  static const bool use_nvlink = UseNvlink(ptxas_config.preferred_cuda_dir);
  if (use_nvlink) {
    return true;
  }

  TF_ASSIGN_OR_RETURN(
      auto ptxas_version_tuple,
      se::GetAsmCompilerVersion(ptxas_config.preferred_cuda_dir));
  int ptxas_version = std::get<0>(ptxas_version_tuple) * 1000 +
                      std::get<1>(ptxas_version_tuple) * 10;
  int driver_version;
  if (!se::gpu::GpuDriver::GetDriverVersion(&driver_version)) {
    return FailedPrecondition("Unable to get CUDA driver version");
  }
  bool ok = driver_version >= ptxas_version;
  if (!ok) {
    LOG_FIRST_N(WARNING, 1)
        << "The NVIDIA driver's CUDA version is "
        << absl::StrFormat("%d.%d", driver_version / 1000,
                           (driver_version % 1000) / 10)
        << " which is older than the ptxas CUDA version "
        << absl::StrFormat("(%d.%d.%d)", std::get<0>(ptxas_version_tuple),
                           std::get<1>(ptxas_version_tuple),
                           std::get<2>(ptxas_version_tuple))
        << ". Because the driver is older than the ptxas version, XLA is "
           "disabling parallel compilation, which may slow down compilation. "
           "You should update your NVIDIA driver or use the NVIDIA-provided "
           "CUDA forward compatibility packages.";
  }
  return ok;
}

StatusOr<std::vector<uint8_t>> NVPTXCompiler::LinkModules(
    se::StreamExecutor* stream_exec, std::vector<std::vector<uint8_t>> modules,
    const DebugOptions& debug_options) {
  auto ptxas_config = PtxOptsFromDebugOptions(debug_options);

  std::vector<stream_executor::CubinOrPTXImage> images;
  images.reserve(modules.size());
  for (std::vector<uint8_t>& module : modules) {
    images.push_back({"", std::move(module)});
  }
  auto context = static_cast<se::gpu::GpuContext*>(
      stream_exec->implementation()->GpuContextHack());
  if (UseNvlink(ptxas_config.preferred_cuda_dir)) {
    return LinkUsingNvlink(debug_options.xla_gpu_cuda_data_dir(), context,
                           images);
  }
  return LinkGpuAsm(context, images);
}

}  // namespace gpu
}  // namespace xla
