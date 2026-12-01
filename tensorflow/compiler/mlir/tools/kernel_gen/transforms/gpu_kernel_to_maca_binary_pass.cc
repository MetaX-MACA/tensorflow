// 2026 - Modified by MetaX Integrated Circuits (Shanghai) Co., Ltd. All Rights Reserved.

/* Copyright 2020 The TensorFlow Authors. All Rights Reserved.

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

#include "mlir/Dialect/Func/IR/FuncOps.h"      // from @llvm-project
#include "mlir/Target/LLVMIR/Export.h"         // from @llvm-project
#include "mlir/Transforms/DialectConversion.h" // from @llvm-project
#include "tensorflow/compiler/mlir/tools/kernel_gen/transforms/passes.h"
#include "tensorflow/compiler/xla/debug_options_flags.h"
#include "tensorflow/compiler/xla/mlir_hlo/mhlo/IR/hlo_ops.h"
#include "tensorflow/compiler/xla/service/gpu/gpu_asm_opts_util.h"
#include "tensorflow/compiler/xla/service/gpu/llvm_gpu_backend/gpu_backend_lib.h"
#include "tensorflow/compiler/xla/service/gpu/target_constants.h"
#include "tensorflow/compiler/xla/service/hlo_module_config.h"
#include "tensorflow/core/platform/errors.h"
#include "tensorflow/core/platform/logging.h"
#include "tensorflow/core/platform/path.h"
#include "tensorflow/core/platform/status.h"
#include "tensorflow/core/platform/statusor.h"
#include "tensorflow/tsl/platform/cuda_libdevice_path.h"
#include "llvm/Transforms/Utils/Cloning.h"

#include "llvm/Support/FileSystem.h"
#include "llvm/Support/FileUtilities.h"
#include "llvm/Support/FormatVariadic.h"
#include "llvm/Support/MemoryBuffer.h"
#include "llvm/Support/Path.h"
#include "llvm/Support/Process.h"
#include "llvm/Support/Program.h"
#include "llvm/Support/TargetSelect.h"
#include "llvm/Support/raw_ostream.h"
#include "mlir/IR/IRMapping.h"

#if GOOGLE_CUDA
#include "tensorflow/compiler/xla/stream_executor/gpu/asm_compiler.h"
#elif TENSORFLOW_USE_ROCM
#include "tensorflow/compiler/xla/stream_executor/gpu/asm_compiler.h"
#include "tensorflow/core/platform/rocm_rocdl_path.h"
#endif

#define __DEFAULT_MACATOOLKIT_PATH__ ""

namespace mlir {
namespace kernel_gen {
namespace transforms {
namespace {

#define GEN_PASS_DEF_GPUKERNELTOMACABINARYPASS
#include "tensorflow/compiler/mlir/tools/kernel_gen/transforms/kernel_gen_passes.h.inc"

class GpuKernelToMacaBinaryPass
    : public impl::GpuKernelToMacaBinaryPassBase<GpuKernelToMacaBinaryPass> {
public:
  GpuKernelToMacaBinaryPass(StringRef blob_annotation,
                            llvm::ArrayRef<std::string> architectures,
                            bool print_llvmir, bool enable_ftz) {
    if (!blob_annotation.empty())
      blob_annotation_ = blob_annotation.str();
    architectures_ = architectures;
    print_llvmir_ = print_llvmir;
    enable_ftz_ = enable_ftz;
  }

  void runOnOperation() override {
    gpu::GPUModuleOp gpu_module = getOperation();

    auto blob_or = GetGpuBinaryBlob(gpu_module);
    if (blob_or.ok()) {
      const auto &blob = blob_or.value();
      std::string blob_string(blob.begin(), blob.end());
      gpu_module->setAttr(blob_annotation_,
                          StringAttr::get(&getContext(), blob_string));
      return;
    }
    // Forward the error by attaching the message to the gpu module.
    gpu_module.emitError(blob_or.status().message());
    return signalPassFailure();
  }

  tensorflow::StatusOr<std::vector<uint8_t>>
  GetGpuBinaryBlob(gpu::GPUModuleOp gpu_module) {
    
    if (architectures_.empty()) {
      return tensorflow::errors::Internal(
          "Expected at least one GPU architecture.");
    }

    // replace gpu.module with builtin.module to make it pass verification
    OpBuilder builder(&getContext());
    auto module = builder.create<ModuleOp>(gpu_module->getLoc());
    IRMapping mapping;
    module.getRegion().front().erase();
    gpu_module.getBodyRegion().cloneInto(&module.getRegion(), mapping);
    // remove gpu.module_end in builtin.module
    auto& gpu_module_end = module.getRegion().back().back();
    gpu_module_end.erase();

    // call mxcc translate mlir file to binary
    auto obj = moduleToMACAObject(module);
    if (!obj) {
      return tensorflow::errors::Internal("failed to convert GPU kernel to MACA binary");
    }
    return std::vector<uint8_t>(obj->begin(), obj->end());

  }

private:
  using TmpFile = std::pair<llvm::SmallString<128>, llvm::FileRemover>;

  // Search for the MACA toolkit path.
  StringRef getMACAToolkitPath() {
    if (const char *var = std::getenv("MACA_ROOT"))
      return var;
    if (const char *var = std::getenv("MACA_HOME"))
      return var;
    if (const char *var = std::getenv("MACA_PATH"))
      return var;
    return __DEFAULT_MACATOOLKIT_PATH__;
  }

  std::optional<TmpFile> createTemp(StringRef name, StringRef suffix) {
    llvm::SmallString<128> filename;
    std::error_code ec =
        llvm::sys::fs::createTemporaryFile(name, suffix, filename);
    if (ec) {
      getOperation().emitError()
          << "Couldn't create the temp file: `" << filename
          << "`, error message: " << ec.message();
      return std::nullopt;
    }
    return TmpFile(filename, llvm::FileRemover(filename.c_str(), false));
  }

  std::optional<std::string> findTool(StringRef tool) {
    // Find the `tool` path.
    // 1. Check the toolkit path given in the command line.
    StringRef pathRef = std::getenv("MACA_PATH");
    // StringRef pathRef = "/opt/maca"; // targetOptions.getToolkitPath();
    SmallVector<char, 256> path;
    if (pathRef.size()) {
      path.insert(path.begin(), pathRef.begin(), pathRef.end());
      llvm::sys::path::append(path, "bin", tool);
      if (llvm::sys::fs::can_execute(path))
        return StringRef(path.data(), path.size()).str();
    }

    // 2. Check MACA_CLANG_PATH used in check in environment
    if (std::optional<std::string> toolPath =
            llvm::sys::Process::FindInEnvPath("MACA_CLANG_PATH", tool)) {
      // llvm::errs() << "Tool found: " << toolPath.value() << "\n";
      return *toolPath;
    }

    // 3. Check `getMACAToolkitPath()`.
    pathRef = getMACAToolkitPath();
    path.clear();
    if (pathRef.size()) {
      path.insert(path.begin(), pathRef.begin(), pathRef.end());
      llvm::sys::path::append(path, "mxgpu_llvm", "bin", tool);
      if (llvm::sys::fs::can_execute(path)) {
        // llvm::errs() << "MACA compiler tool found successfully: "
        //              << StringRef(path.data(), path.size()).str() << "\n";
        return StringRef(path.data(), path.size()).str();
      }
    }
    getOperation().emitError()
        << "Couldn't find the `" << tool
        << "` binary. Please specify the toolkit "
           "path, add the compiler to $PATH, or set one of the environment "
           "variables in `MACA::getMACAToolkitPath()`.";
    return std::nullopt;
  }

  std::optional<SmallVector<char, 0>>
  moduleToMACAObject(ModuleOp &module) {

    std::string str;
    llvm::raw_string_ostream os(str);
    OpPrintingFlags flags;
    // mlir::AsmState state;
    // gpu_module.print(os, flags, state);
    module.print(os, flags);
    // llvm::outs() << "------------------ kernel\n" << os.str() << "\n";

    // Return LLVM IR if the compilation target is offload.
    // if (targetOptions.getCompilationTarget() ==
    // gpu::CompilationTarget::Offload)
    //   return SerializeGPUModuleBase::moduleToMACAObject(operation);

    return compileToBinary(os.str());
  }

  std::optional<SmallVector<char, 0>>
  compileToBinary(const std::string &macaCode) {
    // Determine if the serializer should create a mxccary with the MACA embeded
    // or a simple MCBIN binary.
    const bool createMxcc = true;
    // targetOptions.getCompilationTarget() == gpu::CompilationTarget::Fatbin;

    // Find the `mlir-translate`, `mxcc`, `lld` & `clang_offload_bundler` tools.
    std::optional<std::string> macaMlirTranslate = findTool("mlir-translate");
    if (!macaMlirTranslate)
      return std::nullopt;
    std::optional<std::string> llvmLink = findTool("llvm-link");
    if (!llvmLink)
      return std::nullopt;
    std::optional<std::string> mxccTool = findTool("mxcc");
    if (createMxcc && !mxccTool)
      return std::nullopt;
    std::optional<std::string> macaLLD = findTool("lld");
    if (!macaLLD)
      return std::nullopt;
    std::optional<std::string> macaClangOffloadBunder =
        findTool("clang-offload-bundler");
    if (!macaClangOffloadBunder)
      return std::nullopt;
    // mxcc is in $MACA_PATH/mxgpu_llvm/bin
    StringRef macaPath = getMACAToolkitPath();
    SmallVector<char, 256> path;
    if (!macaPath.size()) {
      return std::nullopt;
    }
    SmallVector<char, 256> mxgpuLLVMPath;
    path.insert(path.begin(), macaPath.begin(), macaPath.end());
    llvm::sys::path::append(path, "mxgpu_llvm");
    StringRef mxgpuLLVMLib{path.data(), path.size()};
    llvm::sys::path::append(path, "lib");
    llvm::sys::path::append(path, "/LLVMgold.so");
    StringRef mxgpuLLVMGoldSo{path.data(), path.size()};

    Location loc = getOperation().getLoc();

    // Base name for all temp files: mlir-<module name>-<target triple>-<chip>.
    std::string basename = llvm::formatv(
        "mlir-{0}-{1}-{2}", getOperation().getNameAttr().getValue(),
        "maca-mxc-metax-macahca", "xcore1000");
    // getTarget().getTriple(), getTarget().getChip());

    // Create temp files:
    std::optional<TmpFile> macaFile = createTemp(basename, "maca");
    if (!macaFile)
      return std::nullopt;
    std::optional<TmpFile> logFile = createTemp(basename, "log");
    if (!logFile)
      return std::nullopt;
    std::optional<TmpFile> deviceObjectFile = createTemp(basename, "o");
    if (!deviceObjectFile)
      return std::nullopt;
    TmpFile deviceBitCodeFile;
    if (createMxcc) {
      Twine deviceBitCodeFilename = macaFile->first + ".ll";
      deviceBitCodeFile = TmpFile(deviceBitCodeFilename.str(),
                                  llvm::FileRemover(deviceBitCodeFilename, false));
    } else {
      deviceBitCodeFile.first = deviceObjectFile->first;
    }
    std::optional<TmpFile> mergedBcFile = createTemp(basename, "merged.bc");
    if (!mergedBcFile)
      return std::nullopt;
    std::optional<TmpFile> linkedObjectFile = createTemp(basename, "o");
    if (!linkedObjectFile)
      return std::nullopt;
    std::optional<TmpFile> mcfbFile = createTemp(basename, "mcfb");
    if (!mcfbFile)
      return std::nullopt;

    std::error_code ec;
    // Dump the MACA to a temp file.
    {
      llvm::raw_fd_ostream macaStream(macaFile->first, ec);
      if (ec) {
        emitError(loc) << "Couldn't open the file: `" << macaFile->first
                       << "`, error message: " << ec.message();
        return std::nullopt;
      }
      macaStream << macaCode;
      if (macaStream.has_error()) {
        emitError(loc) << "An error occurred while writing the MACA to: `"
                       << macaFile->first << "`.";
        return std::nullopt;
      }
      macaStream.flush();
    }

    // Command redirects.
    std::optional<StringRef> redirects[] = {
        std::nullopt,
        logFile->first,
        logFile->first,
    };

    // Get any extra args passed in `targetOptions`.
    std::pair<llvm::BumpPtrAllocator, SmallVector<const char *>> cmdOpts;
    // = targetOptions.tokenizeCmdOptions();

    // Create mlir-translate args.
    std::string optLevel = "0"; // std::to_string(this->optLevel);
    SmallVector<StringRef, 12> macaMlirTranslateArgs(
        {StringRef("mlir-translate"), StringRef("-mlir-to-llvmir"),
         StringRef(macaFile->first), StringRef("-o"),
         StringRef(deviceBitCodeFile.first)});
    bool useMxcc32 = false;
    for (auto cArg : cmdOpts.second) {
      // All `cmdOpts` are for `mlir-translate` except `-32` which passes `-32`
      // to `mxcc`, indicating a 32-bit target. By default a 64-bit target is
      // assumed.
      if (StringRef arg(cArg); arg != "-32")
        macaMlirTranslateArgs.push_back(arg);
      else
        useMxcc32 = true;
    }

    std::string mathLibPath = llvm::formatv("{0}/lib/maca_mathlib.bc", macaPath);
    SmallVector<StringRef, 5> llvmLinkArgs({
      StringRef("llvm-link"), "--only-needed", deviceBitCodeFile.first, StringRef(mathLibPath),
      StringRef("-o"), mergedBcFile->first});

    // Create the `mxcc` args.
    StringRef chip = "xcore1000"; // getTarget().getChip();
    // Remove the arch prefix to obtain the compute capability.
    chip.consume_front("sm_"), chip.consume_front("compute_");
    // Embed the mcbin object.
    std::string mcbinArg = llvm::formatv("--image3=kind=elf,sm={0},file={1}",
                                         chip, deviceBitCodeFile.first)
                               .str();
    // Embed the MACA file so the driver can JIT if needed.
    std::string macaArg = llvm::formatv("--image3=kind=maca,sm={0},file={1}",
                                        chip, macaFile->first)
                              .str();
    // mxcc --maca-path=%maca_path --input-is-device --maca-link -fgpu-rdc
    // --device-obj %t.ll -o %t.o
    std::string dashMACAPath = "--maca-path";
    SmallVector<StringRef, 9> mxccArgs(
        {StringRef("mxcc"), "--maca-path", macaPath, "--input-is-device",
         "--maca-link", "-fgpu-rdc", "--device-obj",
         StringRef(mergedBcFile->first), "-o", deviceObjectFile->first});

    // Create the `lld` args.
    // [lld, "-flavor", "gnu", "--no-undefined", "-shared",
    // "-plugin-opt=-metaxgpu-internalize-symbols", "-plugin", lib_dir +
    // "/LLVMgold.so", "-plugin-opt=mcpu=xcore1000", "-plugin-opt=O3", "-o",
    // dev_out, dev_o],
    SmallVector<StringRef, 13> macaLLDArgs(
        {StringRef("lld"), "-flavor", "gnu", "--no-undefined", "--shared",
         "-plugin-opt=-metaxgpu-internalize-symbols", "-plugin",
         mxgpuLLVMGoldSo, "-plugin-opt=mcpu=xcore1000", "-plugin-opt=O3",
         StringRef(deviceObjectFile->first), "-o", linkedObjectFile->first});

    StringRef inputsDevNull = "-inputs=/dev/null,";
    SmallVector<char, 256> inputFilePath;

    inputFilePath.insert(inputFilePath.begin(), inputsDevNull.begin(),
                         inputsDevNull.end());
    inputFilePath.append(mergedBcFile->first);
    SmallVector<char, 256> comma{','};
    inputFilePath.append(comma);
    llvm::sys::path::append(inputFilePath, linkedObjectFile->first);
    StringRef clangOffloadBundlerInputsArg{inputFilePath.data(),
                                           inputFilePath.size()};

    StringRef outputsEqual = "-outputs=";
    SmallVector<char, 256> outputFilePath;
    outputFilePath.insert(outputFilePath.begin(), outputsEqual.begin(),
                          outputsEqual.end());
    llvm::sys::path::append(outputFilePath, mcfbFile->first);
    StringRef clangOffloadBundlerOutputArg{outputFilePath.data(),
                                           outputFilePath.size()};
    // Create the `clang-offload-bundler` args.
    // [clang_offload_bundler, "-type=o", "-bundle-align=4096",
    // "-targets=host-x86_64-unknown-linux,maca-mxc-metax-macahca--xcore1000-bc,maca-mxc-metax-macahca--xcore1000",
    // "-inputs=/dev/null," + dev_bc + "," + dev_out, "-outputs=" + hcfb],
    SmallVector<StringRef, 6> clangOffloadBundlerArgs(
        {StringRef("clang-offload-bundler"), "-type=o", "-bundle-align=4096",
         "-targets=host-x86_64-unknown-linux,maca-mxc-metax-macahca--xcore1000-"
         "bc,maca-mxc-metax-macahca--xcore1000",
         clangOffloadBundlerInputsArg, clangOffloadBundlerOutputArg});

    // Dump tool invocation commands.
    llvm::errs() << "Tool invocation for module: "
                   << getOperation().getNameAttr() << "\n";
    llvm::interleave(macaMlirTranslateArgs, llvm::errs(), " ");
    llvm::errs() << "\n";
    llvm::interleave(llvmLinkArgs, llvm::errs(), " ");
    llvm::errs() << "\n";
    llvm::interleave(mxccArgs, llvm::errs(), " ");
    llvm::errs() << "\n";
    llvm::interleave(macaLLDArgs, llvm::errs(), " ");
    llvm::errs() << "\n";
    llvm::interleave(clangOffloadBundlerArgs, llvm::errs(), " ");
    llvm::errs() << "\n";

    // Helper function for printing tool error logs.
    std::string message;
    auto emitLogError =
        [&](StringRef toolName) -> std::optional<SmallVector<char, 0>> {
      if (message.empty()) {
        llvm::ErrorOr<std::unique_ptr<llvm::MemoryBuffer>> toolStderr =
            llvm::MemoryBuffer::getFile(logFile->first);
        if (toolStderr)
          emitError(loc) << toolName << " invocation failed. Log:\n"
                         << toolStderr->get()->getBuffer();
        else
          emitError(loc) << toolName << " invocation failed.";
        return std::nullopt;
      }
      emitError(loc) << toolName
                     << " invocation failed, error message: " << message;
      return std::nullopt;
    };

    // Invoke MLIR-TRANSLATE.
    if (llvm::sys::ExecuteAndWait(macaMlirTranslate.value(),
                                  macaMlirTranslateArgs,
                                  /*Env=*/std::nullopt,
                                  /*Redirects=*/redirects,
                                  /*SecondsToWait=*/0,
                                  /*MemoryLimit=*/0,
                                  /*ErrMsg=*/&message))
      return emitLogError("`mlir-translate`");

    // Invoke `llvm-link`.
    // TODO: due to an issue in mxcc, mathlib cannot be linked automatically
    message.clear();
    if (llvm::sys::ExecuteAndWait(llvmLink.value(),
                                  llvmLinkArgs,
                                  /*Env=*/std::nullopt,
                                  /*Redirects=*/redirects,
                                  /*SecondsToWait=*/0,
                                  /*MemoryLimit=*/0,
                                  /*ErrMsg=*/&message))
      return emitLogError("`llvm-link`");

    // Invoke `mxcc`.
    message.clear();
    if (createMxcc && llvm::sys::ExecuteAndWait(*mxccTool, mxccArgs,
                                                /*Env=*/std::nullopt,
                                                /*Redirects=*/redirects,
                                                /*SecondsToWait=*/0,
                                                /*MemoryLimit=*/0,
                                                /*ErrMsg=*/&message))
      return emitLogError("`mxcc`");

    // Invoke `lld`.
    message.clear();
    if (llvm::sys::ExecuteAndWait(macaLLD.value(), macaLLDArgs,
                                  /*Env=*/std::nullopt,
                                  /*Redirects=*/redirects,
                                  /*SecondsToWait=*/0,
                                  /*MemoryLimit=*/0,
                                  /*ErrMsg=*/&message))
      return emitLogError("`lld`");

    // Invoke `clang-offload-bundler`.
    message.clear();
    if (llvm::sys::ExecuteAndWait(macaClangOffloadBunder.value(),
                                  clangOffloadBundlerArgs,
                                  /*Env=*/std::nullopt,
                                  /*Redirects=*/redirects,
                                  /*SecondsToWait=*/0,
                                  /*MemoryLimit=*/0,
                                  /*ErrMsg=*/&message))
      return emitLogError("`clang-offload-bundler`");

// Dump the output of the tools, helpful if the verbose flag was passed.
#define DEBUG_TYPE "serialize-to-binary"
    LLVM_DEBUG({
      llvm::ErrorOr<std::unique_ptr<llvm::MemoryBuffer>> logBuffer =
          llvm::MemoryBuffer::getFile(logFile->first);
      if (logBuffer && (*logBuffer)->getBuffer().size()) {
        llvm::dbgs() << "Output:\n" << (*logBuffer)->getBuffer() << "\n";
        llvm::dbgs().flush();
      }
    });
#undef DEBUG_TYPE

    // Read the mxcc.
    llvm::ErrorOr<std::unique_ptr<llvm::MemoryBuffer>> mcfbBuffer =
        llvm::MemoryBuffer::getFile(mcfbFile->first);
    if (!mcfbBuffer) {
      emitError(loc) << "Couldn't open the file: `" << deviceObjectFile->first
                     << "`, error message: " << mcfbBuffer.getError().message();
      return std::nullopt;
    }
    StringRef mxcc = (*mcfbBuffer)->getBuffer();
    return SmallVector<char, 0>(mxcc.begin(), mxcc.end());
  }

  bool enable_ftz_;
};

} // namespace

std::unique_ptr<OperationPass<gpu::GPUModuleOp>>
CreateGpuKernelToMacaBinaryPass(StringRef blob_annotation,
                                ArrayRef<std::string> architectures,
                                bool print_llvmir, bool enable_ftz) {
  return std::make_unique<GpuKernelToMacaBinaryPass>(
      blob_annotation, architectures, print_llvmir, enable_ftz);
}

} // namespace transforms
} // namespace kernel_gen
} // namespace mlir
