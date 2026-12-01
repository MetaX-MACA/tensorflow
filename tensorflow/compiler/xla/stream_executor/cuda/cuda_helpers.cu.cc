// 2026 - Modified by MetaX Integrated Circuits (Shanghai) Co., Ltd. All Rights Reserved.

/* Copyright 2022 The TensorFlow Authors. All Rights Reserved.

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

#include "third_party/gpus/cuda/include/cuda.h"
#include "third_party/gpus/cuda/include/cuda_runtime_api.h"
#include "third_party/gpus/cuda/include/device_launch_parameters.h"
#include "tensorflow/compiler/xla/stream_executor/cuda/cuda_helpers.h"

namespace stream_executor {
namespace gpu {

// GPU kernel to populate an array of pointers:
//
//   [base + stride * i for i in range(n)].
//

__global__ void __xla_cuda_MakeBatchPointers(char* base, int stride, int n,
                                        void** ptrs_out) {
  int idx = threadIdx.x + blockIdx.x * blockDim.x;
  if (idx >= n) return;
  ptrs_out[idx] = base + idx * stride;
}

void cuda_MakeBatchPointers(void* stream, char* base, int stride, int n,
                            void** ptrs_out) {
  constexpr int kThreads = 128;
  unsigned int grid_dim_x = (n + kThreads - 1) / kThreads;
  unsigned int block_dim_x = kThreads;
  void *args[] = { &base, &stride, &n, &ptrs_out };
  cudaLaunchKernel(
          (void*)__xla_cuda_MakeBatchPointers,
          dim3(grid_dim_x, 1, 1),
          dim3(block_dim_x, 1, 1),
          args, 0, reinterpret_cast<CUstream>(stream));
}

};  // namespace gpu
};  // namespace stream_executor
