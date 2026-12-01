// 2026 - Modified by MetaX Integrated Circuits (Shanghai) Co., Ltd. All Rights Reserved.

/* Copyright 2015 The TensorFlow Authors. All Rights Reserved.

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

#if GOOGLE_CUDA || TENSORFLOW_USE_ROCM

#define EIGEN_USE_GPU
#define SHARED_SIZE 1024
#include "tensorflow/core/kernels/bias_op_gpu.h"

#include <algorithm>

#include "tensorflow/core/framework/register_types.h"
#include "tensorflow/core/framework/tensor.h"
#include "tensorflow/core/framework/tensor_shape.h"
#include "tensorflow/core/framework/tensor_types.h"
#include "tensorflow/core/kernels/bias_op.h"
#include "tensorflow/core/kernels/reduction_gpu_kernels.cu.h"
#include "tensorflow/core/kernels/reduction_ops_common.h"
#include "tensorflow/core/platform/types.h"
#include "tensorflow/core/util/gpu_kernel_helper.h"

namespace tensorflow {

typedef Eigen::GpuDevice GPUDevice;

// There are no native fp16 atomics (we simulate them using 32-bit atomics),
// so fp16 sums are done in fp32 internally. (We don't have a lot of shared
// memory traffic; BiasGradNCHW_SharedAtomics in particular works almost
// entirely on a local variable.)
template <class T>
struct AccumulatorType {
  typedef T type;
};

template <>
struct AccumulatorType<Eigen::half> {
  typedef float type;
};

template <>
struct AccumulatorType<Eigen::bfloat16> {
  typedef float type;
};

// Definition of the GPU implementations declared in bias_op.cc.

template <typename T>
__global__ void BiasNHWCKernel(int32 nthreads, const T* __restrict__ input,
                               const T* __restrict__ bias,
                               T* __restrict__ output, int32 bias_size) {
  GPU_1D_KERNEL_LOOP(index, nthreads) {
    int32 bias_offset = index % bias_size;
    output[index] = ldg(input + index) + ldg(bias + bias_offset);
  }
}


template <typename T>
__global__ void BiasNHWCKernel_shared(int32 nthreads, const T* __restrict__ input,
                               const T* __restrict__ bias,
                               T* __restrict__ output, int32 bias_size) {
  // SHARED_SIZE >= bias_size * sizeof(T)
  const int size_times = sizeof(int64_t) / sizeof(T);
  __shared__ __align__(alignof(T)) char shared_mem_raw[SHARED_SIZE];
  T* bias_shared = reinterpret_cast<T*>(shared_mem_raw);
  int64_t* bias_shared_int64 = (int64_t*)bias_shared;
  int64_t* bias_int64 = (int64_t*)bias;
  const int bias_size_int64 = (bias_size + size_times - 1) / size_times;
  
  for (int i = threadIdx.x; i < bias_size_int64; i += blockDim.x){
    bias_shared_int64[i] = bias_int64[i];
  }
  // for (int i = threadIdx.x; i < bias_size; i += blockDim.x){
  //   bias_shared[i] = bias[i];
  // }
  __syncthreads();

  GPU_1D_KERNEL_LOOP(index, nthreads) {  // 处理index号数据, 一共nthreads
    int32 bias_offset = index % bias_size;  // 获取bias的位置
    output[index] = ldg(input + index) + bias_shared[bias_offset];
  }
}
template <typename T>
__global__ void __launch_bounds__(512) BiasNHWCKernel_mc(
    size_t num_elems,
    const T* __restrict__ input,
    const T* __restrict__ bias,
    T* __restrict__ output,
    size_t bias_size) {

    const size_t idx = blockIdx.x * blockDim.x + threadIdx.x;
    if (idx >= num_elems) return;

    const size_t bias_idx = __builtin_mxc_rcpf(bias_size) ? idx % bias_size : 0;
    output[idx] = input[idx] + bias[bias_idx];
}

template <typename T>
__global__ void BiasNHWCKernel_shared_f4(int32 nthreads, const T* __restrict__ input,
                               const T* __restrict__ bias,
                               T* __restrict__ output, int32 bias_size) {
  
  __shared__ __align__(alignof(T)) char shared_mem_raw[SHARED_SIZE];
  T* bias_shared = reinterpret_cast<T*>(shared_mem_raw);
  for (int i = threadIdx.x; i < bias_size; i += blockDim.x){
    bias_shared[i] = bias[i];
  }
  __syncthreads();
  // int size_times = sizeof(float4) / sizeof(T);
  // int32 nthreads_f4 = (nthreads + size_times - 1) / size_times;
  // int bias_size_f4 = (bias_size + size_times - 1) / size_times;
  // float4* bias_shared_f4 = (float4*)bias_shared;

  GPU_1D_KERNEL_LOOP(index, nthreads) {  // 处理index号数据, 一共nthreads
    // float4 input_f4 = *((float4*)input + index);
    // float4 bias_f4 = bias_shared_f4[index % bias_size_f4];
    // T* input_f4_ptr = (T*)&input_f4;
    // T* bias_f4_ptr = (T*)&bias_f4;

    // for (int i = 0; i < size_times; i ++ ) {
    //   int32 idx = index * size_times + i;
    //   if (idx >= nthreads) break;
    //   int32 bias_offset = idx % bias_size;
    //   input_f4_ptr[i] += bias_f4_ptr[i];
    // }
    // *((float4*)output + index) = input_f4; 
    int32 bias_offset = index % bias_size;  // 获取bias的位置
    output[index] = ldg(input + index) + bias_shared[bias_offset];
  }
}

template <typename T>
__global__ void BiasNHWCKernel_shared_int64(int32 nthreads, const T* __restrict__ input,
                               const T* __restrict__ bias,
                               T* __restrict__ output, int32 bias_size) {
  
  const int size_times = sizeof(int64_t) / sizeof(T);
  __shared__ __align__(alignof(T)) char shared_mem_raw[SHARED_SIZE];
  T* bias_shared = reinterpret_cast<T*>(shared_mem_raw);
  int64_t* bias_shared_int64 = (int64_t*)bias_shared;
  int64_t* bias_int64 = (int64_t*)bias;
  const int bias_size_int64 = (bias_size + size_times - 1) / size_times;
  
  for (int i = threadIdx.x; i < bias_size_int64; i += blockDim.x){
    bias_shared_int64[i] = bias_int64[i];
  }
  __syncthreads();

  int32 nthreads_int64 = (nthreads + size_times - 1) / size_times;

  GPU_1D_KERNEL_LOOP(index, nthreads_int64) {  // 处理index号数据, 一共nthreads
    int64_t input_int64 = *((int64_t*)input + index);
    int64_t bias_int64 = bias_shared_int64[index % bias_size_int64];
    T* input_int64_ptr = (T*)&input_int64;
    T* bias_int64_ptr = (T*)&bias_int64;

    for (int i = 0; i < size_times; i ++ ) {
      int32 idx = index * size_times + i;
      if (idx >= nthreads) break;
      int32 bias_offset = idx % bias_size;
      input_int64_ptr[i] += bias_int64_ptr[i];
    }
    *((int64_t*)output + index) = input_int64; 
  }
}



template <typename T>
__global__ void BiasNCHWKernel(int32 nthreads, const T* __restrict__ input,
                               const T* __restrict__ bias,
                               T* __restrict__ output, int32 bias_size,
                               int32 image_size) {
  GPU_1D_KERNEL_LOOP(index, nthreads) {
    int32 index2 = index / image_size;
    int32 bias_offset = index2 % bias_size;
    output[index] = ldg(input + index) + ldg(bias + bias_offset);
  }
}

// Add "bias" to "input", broadcasting it on all dimensions but the bias
// dimension.



//原始实现
// template <typename T>
// void BiasGPU<T>::compute(const GPUDevice& d, const T* input, const T* bias,
//                          T* output, int32 batch, int32 height, int32 width,
//                          int depth, int32 channel, TensorFormat data_format) {
//   const int32 bias_size = channel;
//   const int32 image_size = height * width * depth;
//   const int32 total_count = batch * bias_size * image_size;
//   if (total_count == 0) {
//     return;
//   }
//   if (data_format == FORMAT_NHWC) {
//     GpuLaunchConfig config =
//         GetGpuLaunchConfig(total_count, d, BiasNHWCKernel<T>, 0, 0);
//     TF_CHECK_OK(GpuLaunchKernel(BiasNHWCKernel<T>, config.block_count,
//                                 config.thread_per_block, 0, d.stream(),
//                                 config.virtual_thread_count, input, bias,
//                                 output, bias_size));
//   } else {
//     GpuLaunchConfig config =
//         GetGpuLaunchConfig(total_count, d, BiasNCHWKernel<T>, 0, 0);
//     TF_CHECK_OK(GpuLaunchKernel(BiasNCHWKernel<T>, config.block_count,
//                                 config.thread_per_block, 0, d.stream(),
//                                 config.virtual_thread_count, input, bias,
//                                 output, bias_size, image_size));
//   }
// }

//原始实现
template <typename T>
void BiasGPU<T>::compute(const GPUDevice& d, const T* input, const T* bias,
                         T* output, int32 batch, int32 height, int32 width,
                         int depth, int32 channel, TensorFormat data_format) {
  const int32 bias_size = channel;
  const int32 image_size = height * width * depth;
  const int32 total_count = batch * bias_size * image_size;
  if (total_count == 0) {
    return;
  }
  GpuLaunchConfig config = GetGpuLaunchConfig(total_count, d);
  if (data_format == FORMAT_NHWC) {
    if (SHARED_SIZE >= bias_size * sizeof(T)){
      TF_CHECK_OK(GpuLaunchKernel(BiasNHWCKernel_shared_f4<T>, config.block_count,
                                config.thread_per_block, 0, d.stream(),
                                config.virtual_thread_count, input, bias,
                                output, bias_size));
	          /*TF_CHECK_OK(GpuLaunchKernel(BiasNHWCKernel_mc<T>, config.block_count,
                                config.thread_per_block, 0, d.stream(),
                                config.virtual_thread_count, input, bias,
                                output, bias_size));*/

    }
    else {
      TF_CHECK_OK(GpuLaunchKernel(BiasNHWCKernel<T>, config.block_count,
                                config.thread_per_block, 0, d.stream(),
                                config.virtual_thread_count, input, bias,
                                output, bias_size));
    }
  } else {
    TF_CHECK_OK(GpuLaunchKernel(BiasNCHWKernel<T>, config.block_count,
                                config.thread_per_block, 0, d.stream(),
                                config.virtual_thread_count, input, bias,
                                output, bias_size, image_size));
  }
}
// A naive implementation that is functional on all cases.
template <typename T>
__global__ void BiasGradNHWC_Naive(int32 nthreads,
                                   const T* __restrict__ output_backprop,
                                   T* __restrict__ bias_backprop,
                                   int32 bias_size) {
  GPU_1D_KERNEL_LOOP(index, nthreads) {
    int32 bias_offset = index % bias_size;
    GpuAtomicAdd(bias_backprop + bias_offset, ldg(output_backprop + index));
  }
}

// A naive implementation that is functional on all cases.
template <typename T>
__global__ void BiasGradNCHW_Naive(int32 nthreads,
                                   const T* __restrict__ output_backprop,
                                   T* __restrict__ bias_backprop,
                                   int32 bias_size, int32 image_size) {
  GPU_1D_KERNEL_LOOP(index, nthreads) {
    int32 index2 = index / image_size;
    int32 bias_offset = index2 % bias_size;
    GpuAtomicAdd(bias_backprop + bias_offset, ldg(output_backprop + index));
  }
}

template <typename T>
__global__ void BiasGradNHWC_SharedAtomics(
    int32 nthreads, const T* __restrict__ output_backprop,
    T* __restrict__ bias_backprop, int32 bias_size) {
  typedef typename AccumulatorType<T>::type AccT;
  GPU_DYNAMIC_SHARED_MEM_DECL(8, char, s_buf);
  AccT* s_data = reinterpret_cast<AccT*>(s_buf);
  for (int32 index = threadIdx.x; index < bias_size; index += blockDim.x) {
    s_data[index] = AccT(0);
  }
  __syncthreads();

  for (int32 index = blockIdx.x * blockDim.x + threadIdx.x; index < nthreads;
       index += blockDim.x * gridDim.x) {
    int32 bias_offset = index % bias_size;
    GpuAtomicAdd(s_data + bias_offset, AccT(ldg(output_backprop + index)));
  }
  __syncthreads();

  for (int32 index = threadIdx.x; index < bias_size; index += blockDim.x) {
    GpuAtomicAdd(bias_backprop + index, T(s_data[index]));
  }
}

template <typename T>
__global__ void BiasGradNCHW_SharedAtomics(
    const T* __restrict__ output_backprop, T* __restrict__ bias_backprop,
    int32 batch, int32 bias_size, int32 image_size, int group_size) {
  // Initialize the shared memory.
  typedef typename AccumulatorType<T>::type AccT;
  const int32 kSDataSize = 32;
  __shared__ AccT s_data[kSDataSize];
  for (int32 index = threadIdx.x; index < kSDataSize; index += blockDim.x) {
    s_data[index] = AccT(0);
  }
  __syncthreads();

  // Accumulate all the values within this thread. They all have the same bias
  // index.
  int32 bias_index = blockIdx.x % bias_size;
  int32 group_index = blockIdx.x / bias_size;
  int32 total_count = batch * image_size;
  AccT sum(0);
  for (int32 index = group_index * blockDim.x + threadIdx.x;
       index < total_count; index += blockDim.x * group_size) {
    int32 image_offset = index % image_size;
    int32 batch = index / image_size;
    T val = ldg(output_backprop +
                (batch * bias_size + bias_index) * image_size + image_offset);
    sum += AccT(val);
  }

  // Write the accumulated sum in this thread to the shared memory. Each thread
  // shifts their write location to avoid bank conflict.
  int bias_offset = threadIdx.x % 32;
  GpuAtomicAdd(s_data + bias_offset, sum);
  __syncthreads();

  // Accumulate the results in the shared memory into the first element.
  // No syncthreads is needed since this is only in the same warp.
  int32 thread_index = threadIdx.x;
#if GOOGLE_CUDA
  if (thread_index < 32) {
    AccT data = s_data[thread_index];
    for (int32 delta = warpSize / 2; delta > 0; delta /= 2) {
      // data += GpuShuffleXorSync(kCudaWarpAll, data, delta);
      data += __shfl_xor_sync(0xffffffffffffffff, data, delta, 64);
    }
    if (thread_index == 0) {
      GpuAtomicAdd(bias_backprop + bias_index, T(data));
    }
  }
#elif TENSORFLOW_USE_ROCM
  if (thread_index < 16) s_data[thread_index] += s_data[thread_index + 16];
  if (thread_index < 8) s_data[thread_index] += s_data[thread_index + 8];
  if (thread_index < 4) s_data[thread_index] += s_data[thread_index + 4];
  if (thread_index < 2) s_data[thread_index] += s_data[thread_index + 2];
  if (thread_index < 1) s_data[thread_index] += s_data[thread_index + 1];

  // The first thread writes out the accumulated result to the global location.
  if (thread_index == 0) {
    GpuAtomicAdd(bias_backprop + bias_index, T(s_data[0]));
  }
#endif
}

template <typename T>
void BiasGradGPU<T>::compute(const GPUDevice& d, const T* output_backprop,
                             T* bias_backprop, int32 batch, int32 height,
                             int32 width, int32 depth, int32 channel,
                             TensorFormat data_format) {
  const int32 bias_size = channel;
  const int32 image_size = height * width * depth;
  const int32 total_count = batch * bias_size * image_size;
  if (total_count == 0) {
    return;
  }
  static constexpr int32 kWarpSize = 32;
  GpuLaunchConfig config = GetGpuLaunchConfig(total_count, d);

  const int max_shared_memory_size = d.sharedMemPerBlock() / 2;
  int32 shared_memory_size = 0;
  if (data_format == FORMAT_NHWC) {
    shared_memory_size = bias_size * sizeof(typename AccumulatorType<T>::type);
  }
  // Check if we have enough shared memory.
  if (shared_memory_size <= max_shared_memory_size) {
    if (data_format == FORMAT_NHWC) {
      TF_CHECK_OK(GpuLaunchKernel(BiasGradNHWC_SharedAtomics<T>,
                                  config.block_count, config.thread_per_block,
                                  shared_memory_size, d.stream(), total_count,
                                  output_backprop, bias_backprop, bias_size));
    } else {
      // Round up the block count to multiple of bias_size.
      int group_size = (config.block_count + bias_size - 1) / bias_size;
      config.block_count = group_size * bias_size;
      if (config.thread_per_block < kWarpSize) {
        config.thread_per_block = kWarpSize;
      }
      TF_CHECK_OK(GpuLaunchKernel(BiasGradNCHW_SharedAtomics<T>,
                                  config.block_count, config.thread_per_block,
                                  0, d.stream(), output_backprop, bias_backprop,
                                  batch, bias_size, image_size, group_size));
    }
  } else {
    // Note that even if we don't have enough shared memory to fit the entire
    // output block, it is possible to process one group of elements at a time.
    // But for now, we simply fall back to the naive implementation.
    if (data_format == FORMAT_NHWC) {
      TF_CHECK_OK(GpuLaunchKernel(
          BiasGradNHWC_Naive<T>, config.block_count, config.thread_per_block, 0,
          d.stream(), total_count, output_backprop, bias_backprop, bias_size));
    } else {
      TF_CHECK_OK(GpuLaunchKernel(BiasGradNCHW_Naive<T>, config.block_count,
                                  config.thread_per_block, 0, d.stream(),
                                  total_count, output_backprop, bias_backprop,
                                  bias_size, image_size));
    }
  }
}

template <typename T>
void BiasGradGPU<T>::DoRowReduction(OpKernelContext* context, T* output,
                                    const T* input, int rows, int cols) {
  typedef const Eigen::array<TTypes<float>::Tensor::Index, 1>& ReductionAxes;
  Constants<GPUDevice> constants;
  gpuprim::Sum op;
  functor::ReduceImpl<T, gpuprim::Sum, T*, const T*, ReductionAxes>(
      context, output, input, 2, rows, cols, 1, 1, constants.kOne, op);
}

template <typename T>
void BiasGradGPU<T>::DoColReduction(OpKernelContext* context, T* output,
                                    const T* input, int rows, int cols) {
  typedef const Eigen::array<TTypes<float>::Tensor::Index, 1>& ReductionAxes;
  Constants<GPUDevice> constants;
  gpuprim::Sum op;
  functor::ReduceImpl<T, gpuprim::Sum, T*, const T*, ReductionAxes>(
      context, output, input, 2, rows, cols, 1, 1, constants.kZero, op);
}

#define DEFINE_GPU_SPECS(T)   \
  template struct BiasGPU<T>; \
  template struct BiasGradGPU<T>;

TF_CALL_GPU_NUMBER_TYPES(DEFINE_GPU_SPECS);

// No BiasGrad kernel for int32.
template struct BiasGPU<int32>;

}  // end namespace tensorflow

#endif  // GOOGLE_CUDA || TENSORFLOW_USE_ROCM
