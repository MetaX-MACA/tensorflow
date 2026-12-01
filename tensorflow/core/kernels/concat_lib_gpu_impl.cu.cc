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

#include <memory>
#include <vector>

#include "tensorflow/core/framework/bfloat16.h"
#include "tensorflow/core/framework/register_types.h"
#include "tensorflow/core/framework/tensor_types.h"
#include "tensorflow/core/kernels/concat_lib_gpu.h"
#include "tensorflow/core/kernels/gpu_device_array_gpu.h"
#include "tensorflow/core/util/gpu_kernel_helper.h"

namespace tensorflow {

typedef Eigen::GpuDevice GPUDevice;

namespace {

template <typename T, typename IntType>
__global__ void concat_fixed_kernel(
    GpuDeviceArrayStruct<const T*> input_ptr_data, int split_size,
    int total_rows, int total_cols, T* __restrict__ output) {
  const T** input_ptrs = GetGpuDeviceArrayOnDevice(&input_ptr_data);
  IntType gidx = blockIdx.x * blockDim.x + threadIdx.x;

  for (; gidx < total_cols; gidx += blockDim.x * gridDim.x) {
    IntType gidy = blockIdx.y * blockDim.y + threadIdx.y;

    IntType split = gidx / split_size;
    const T* input_ptr = input_ptrs[split];
    IntType col_offset = gidx % split_size;
#pragma unroll
    for (; gidy < total_rows; gidy += blockDim.y * gridDim.y) {
      output[gidy * total_cols + gidx] =
          input_ptr[gidy * split_size + col_offset];
    }
  }
}
template <typename T, typename IntType>
__global__ void concat_fixed_kernel_f4(
    GpuDeviceArrayStruct<const T*> input_ptr_data, 
    int split_size,  // 每个split的w
    int total_rows,  // 输出的h
    int total_cols,  // 输出的w
    T* __restrict__ output) {
  const T** input_ptrs = GetGpuDeviceArrayOnDevice(&input_ptr_data);  // 二维数组ptr
  IntType gidx = blockIdx.x * blockDim.x + threadIdx.x;  // idx
  int size_times = sizeof(float4) / sizeof(T);
  int split_size_f4 = split_size / size_times;
  int total_cols_f4 = total_cols / size_times;
  float4* output_f4 = (float4*) output;

  for (; gidx < total_cols_f4; gidx += blockDim.x * gridDim.x) {
    IntType gidy = blockIdx.y * blockDim.y + threadIdx.y;

    IntType split = gidx / split_size_f4;  // w方向第几个split
    const float4* input_ptr_f4 = (float4*)input_ptrs[split];
    IntType col_offset = gidx % split_size_f4;
#pragma unroll
    for (; gidy < total_rows; gidy += blockDim.y * gridDim.y) {
      output_f4[gidy * total_cols_f4 + gidx] = input_ptr_f4[gidy * split_size_f4 + col_offset];
    }
  }
}

template <typename T, typename IntType>
__global__ void concat_fixed_kernel_int64(
    GpuDeviceArrayStruct<const T*> input_ptr_data, 
    int split_size,  // 每个split的w
    int total_rows,  // 输出的h
    int total_cols,  // 输出的w
    T* __restrict__ output) {
  const T** input_ptrs = GetGpuDeviceArrayOnDevice(&input_ptr_data);  // 二维数组ptr
  IntType gidx = blockIdx.x * blockDim.x + threadIdx.x;  // idx
  int size_times = sizeof(int64_t) / sizeof(T);
  int split_size_int64 = split_size / size_times;
  int total_cols_int64 = total_cols / size_times;
  int64_t* output_int64 = (int64_t*) output;

  for (; gidx < total_cols_int64; gidx += blockDim.x * gridDim.x) {
    IntType gidy = blockIdx.y * blockDim.y + threadIdx.y;

    IntType split = gidx / split_size_int64;  // w方向第几个split
    const int64_t* input_ptr_int64 = (int64_t*)input_ptrs[split];
    IntType col_offset = gidx % split_size_int64;
#pragma unroll
    for (; gidy < total_rows; gidy += blockDim.y * gridDim.y) {
      output_int64[gidy * total_cols_int64 + gidx] = input_ptr_int64[gidy * split_size_int64 + col_offset];
    }
  }
}



}  // end namespace

// cannot be in anonymous namespace due to extern shared memory
template <typename T, typename IntType, bool useSmem>
__global__ void concat_variable_kernel(
    GpuDeviceArrayStruct<const T*> input_ptr_data,
    GpuDeviceArrayStruct<IntType> output_scan, IntType total_rows,
    IntType total_cols, T* output) {
  const T** input_ptrs = GetGpuDeviceArrayOnDevice(&input_ptr_data);
  IntType* col_scan = GetGpuDeviceArrayOnDevice(&output_scan);

  // do upper_bound on col to find which pointer we should be using
  IntType gidx = blockIdx.x * blockDim.x + threadIdx.x;
  IntType num_inputs = input_ptr_data.size;
#if GOOGLE_CUDA || TENSORFLOW_COMPILER_IS_HIP_CLANG
  __shared__ __align__(alignof(T*)) char s_input_ptrs_raw[1024  * sizeof(T*)];
  const T** s_input_ptrs = reinterpret_cast<const T**>(s_input_ptrs_raw);
#elif TENSORFLOW_USE_ROCM
  __shared__ storage_type<const T*> s_input_ptrs[1024];
#endif

  // verbose declaration needed due to template
  GPU_DYNAMIC_SHARED_MEM_DECL(sizeof(T), unsigned char, smem);
  IntType* smem_col_scan = reinterpret_cast<IntType*>(smem);

  if (useSmem) {
    IntType lidx = threadIdx.y * blockDim.x + threadIdx.x;
    IntType blockSize = blockDim.x * blockDim.y;

    for (IntType i = lidx; i < output_scan.size; i += blockSize) {
      smem_col_scan[i] = col_scan[i];
      s_input_ptrs[i] = input_ptrs[i];
    }

    __syncthreads();

    col_scan = smem_col_scan;
    input_ptrs = s_input_ptrs;
  }

  // do an initial binary search and then scan linearly from there
  // works well when there are many small segments and when the
  // segments are much longer
  IntType segment =
      gpu_helper::upper_bound<IntType>(col_scan, num_inputs, gidx) - 1;

  IntType curr_offset = col_scan[segment];
  IntType curr_segment = segment;
  IntType stride_x = blockDim.x * gridDim.x;

  for (; gidx < total_cols; gidx += stride_x) {
  // for (; gidx < total_cols; gidx += blockDim.x * gridDim.x) {
    IntType curr_col_offset;
    while ((curr_col_offset = col_scan[curr_segment + 1]) <= gidx) {
      curr_offset = curr_col_offset;
      ++curr_segment;
    }

    IntType local_col = gidx - curr_offset;
    IntType segment_width = curr_col_offset - curr_offset;
    const T* input_ptr = input_ptrs[curr_segment];

    IntType gidy = blockIdx.y * blockDim.y + threadIdx.y;
    IntType g_offset = gidy * total_cols + gidx;
    IntType l_offset = gidy * segment_width + local_col;

    IntType stride_y = blockDim.y * gridDim.y;
    IntType g_stride_offset = stride_y * total_cols;
    IntType l_stride_offset = stride_y * segment_width;



    for (; gidy < total_rows; gidy += stride_y, g_offset += g_stride_offset, l_offset += l_stride_offset){    
     // output[gidy * total_cols + gidx] = input_ptr[gidy * segment_width + local_col];
      output[g_offset] = input_ptr[l_offset];
      gidy += stride_y;
      if(gidy < total_rows){
        g_offset += g_stride_offset;
        l_offset += l_stride_offset;
        output[g_offset] = input_ptr[l_offset];

        gidy += stride_y;
        if(gidy < total_rows){
          g_offset += g_stride_offset;
          l_offset += l_stride_offset;
          output[g_offset] = input_ptr[l_offset];
          
          gidy += stride_y;
          if(gidy < total_rows){
            g_offset += g_stride_offset;
            l_offset += l_stride_offset;
            output[g_offset] = input_ptr[l_offset];
          }
        }
      }
    }

  }
}

template <>
__global__ void concat_variable_kernel<half, int, true>(
    GpuDeviceArrayStruct<const half*> input_ptr_data,
    GpuDeviceArrayStruct<int> output_scan, int total_rows,
    int total_cols, half* output) {

  const half** input_ptrs = GetGpuDeviceArrayOnDevice(&input_ptr_data);
  int* col_scan = GetGpuDeviceArrayOnDevice(&output_scan);

  // 使用 half2 向量化访存（假设 total_cols 是偶数）
  constexpr int kVectorSize = 2; // half2 = 2x half
  int gidx = blockIdx.x * blockDim.x * kVectorSize + threadIdx.x * kVectorSize;
  int num_inputs = input_ptr_data.size;

  // 动态共享内存存储 col_scan
  extern __shared__ int smem_col_scan[];
  int lidx = threadIdx.y * blockDim.x + threadIdx.x;
  int blockSize = blockDim.x * blockDim.y;

  // 加载 col_scan 到共享内存
  for (int i = lidx; i < output_scan.size; i += blockSize) {
    smem_col_scan[i] = col_scan[i];
  }
  __syncthreads();

  col_scan = smem_col_scan;

  // 向量化处理（每次处理 2 个 half）
  for (; gidx < total_cols; gidx += blockDim.x * gridDim.x * kVectorSize) {
    int segment = gpu_helper::upper_bound<int>(col_scan, num_inputs, gidx) - 1;
    int curr_offset = col_scan[segment];
    int curr_segment = segment;

    // 检查当前 gidx 和 gidx+1 是否在同一个 segment
    int curr_col_offset = col_scan[curr_segment + 1];
    if (gidx + 1 >= curr_col_offset) {
      // 如果跨段，回退到标量处理
      for (int k = 0; k < kVectorSize; ++k) {
        if (gidx + k >= total_cols) break;
        while (col_scan[curr_segment + 1] <= gidx + k) {
          curr_offset = col_scan[++curr_segment];
        }
        int local_col = (gidx + k) - curr_offset;
        int segment_width = col_scan[curr_segment + 1] - curr_offset;
        const half* input_ptr = input_ptrs[curr_segment];

        int gidy = blockIdx.y * blockDim.y + threadIdx.y;
        for (; gidy < total_rows; gidy += blockDim.y * gridDim.y) {
          output[gidy * total_cols + (gidx + k)] =
              input_ptr[gidy * segment_width + local_col];
        }
      }
    } else {
      // 向量化处理（gidx 和 gidx+1 在同一 segment）
      int local_col = gidx - curr_offset;
      int segment_width = curr_col_offset - curr_offset;
      const half* input_ptr = input_ptrs[curr_segment];

      int gidy = blockIdx.y * blockDim.y + threadIdx.y;
      for (; gidy < total_rows; gidy += blockDim.y * gridDim.y) {
        // 一次性加载/存储 half2
        half2 val;
        val.x = input_ptr[gidy * segment_width + local_col];
        val.y = input_ptr[gidy * segment_width + local_col + 1];
        reinterpret_cast<half2*>(output)[gidy * (total_cols / 2) + (gidx / 2)] = val;
      }
    }
  }
}



//     for (; gidy < total_rows; gidy += blockDim.y * gridDim.y)
//       output[gidy * total_cols + gidx] =
//           input_ptr[gidy * segment_width + local_col];
//   }
// }

template <typename T, typename IntType>
void ConcatGPUSlice(
    const Eigen::GpuDevice& gpu_device,
    const std::vector<std::unique_ptr<typename TTypes<T, 2>::ConstMatrix>>&
        inputs_flat,
    typename TTypes<T, 2>::Matrix* output) {
  Eigen::array<IntType, 2> offset{0, 0};
  for (int i = 0; i < inputs_flat.size(); ++i) {
    Eigen::array<IntType, 2> size;
    size[0] = inputs_flat[i]->dimension(0);
    size[1] = inputs_flat[i]->dimension(1);
    if (std::is_same<IntType, int32>::value) {
      To32Bit(*output).slice(offset, size).device(gpu_device) =
          To32Bit(*inputs_flat[i]);
    } else {
      output->slice(offset, size).device(gpu_device) = *inputs_flat[i];
    }

    offset[1] += size[1];
  }
}


inline Gpu2DLaunchConfig my_GetGpu2DLaunchConfig(int xdim, int ydim,
                                              const Eigen::GpuDevice& d) {
  Gpu2DLaunchConfig config;

  if (xdim <= 0 || ydim <= 0) {
    return config;
  }
  // 一个block最多只分配256个线程，优先按照列方向排满，如果列数较少的话，将多余的线程按照行方向排
  const int kThreadsPerBlock = 256;
  int block_cols = std::min(xdim, kThreadsPerBlock);
  // ok to round down here and just do more loops in the kernel
  int block_rows = std::max(kThreadsPerBlock / block_cols, 1);

  const int physical_thread_count =
      d.getNumGpuMultiProcessors() * d.maxGpuThreadsPerMultiProcessor();

  // 最多分配max_blocks个线程块，优先按照列方向排满，如果列数较少的话，将多余线程按照行方向排
  const int max_blocks = std::max(physical_thread_count / kThreadsPerBlock, 1)/2;

  config.virtual_thread_count = dim3(xdim, ydim, 1);
  config.thread_per_block = dim3(block_cols, block_rows, 1);

  int grid_x = std::min(DivUp(xdim, block_cols), max_blocks);

  config.block_count = dim3(
      grid_x, std::min(max_blocks / grid_x, std::max(ydim / block_rows, 1)), 1);
  return config;
}





template <typename T, typename IntType>
void ConcatGPUImpl(const Eigen::GpuDevice& gpu_device,
                   const GpuDeviceArrayStruct<const T*>& input_ptrs,
                   const GpuDeviceArrayStruct<IntType>& output_scan,
                   bool fixed_size, int split_size,
                   typename TTypes<T, 2>::Matrix* output) {
  auto config = my_GetGpu2DLaunchConfig(output->dimension(1), output->dimension(0),
                                     gpu_device);
  
  if (fixed_size) {
    int size_times_f4 = sizeof(float4) / sizeof(T);
    int size_times_int64 = sizeof(int64_t) / sizeof(T);
    
    if (size_times_int64 && split_size % size_times_int64 == 0) {
      config.thread_per_block.x /= size_times_int64;
      TF_CHECK_OK(GpuLaunchKernel(
        concat_fixed_kernel_int64<T, IntType>, config.block_count,
        config.thread_per_block, 0, gpu_device.stream(), input_ptrs, split_size,
        static_cast<int>(output->dimension(0)),
        static_cast<int>(output->dimension(1)), output->data()));
    }
    else if (size_times_f4 && split_size % size_times_f4 == 0) {
      config.thread_per_block.x /= size_times_f4;
      TF_CHECK_OK(GpuLaunchKernel(
        concat_fixed_kernel_f4<T, IntType>, config.block_count,
        config.thread_per_block, 0, gpu_device.stream(), input_ptrs, split_size,
        static_cast<int>(output->dimension(0)),
        static_cast<int>(output->dimension(1)), output->data()));
    }
    else {
      TF_CHECK_OK(GpuLaunchKernel(
        concat_fixed_kernel<T, IntType>, config.block_count,
        config.thread_per_block, 0, gpu_device.stream(), input_ptrs, split_size,
        static_cast<int>(output->dimension(0)),
        static_cast<int>(output->dimension(1)), output->data()));
    }
  } else {
    IntType smem_max = gpu_device.sharedMemPerBlock();
    IntType smem_usage = output_scan.size * sizeof(IntType);
    // performance crossover is less than using maximum available shared memory
    // on most processors
    // possibly due to decreasing occupancy
    // 4096 inputs is a lot, most code will take the smem path
    const int32 kMaxSmemBytesPerformance = 16384;
    if (smem_usage < smem_max && smem_usage < kMaxSmemBytesPerformance && input_ptrs.size < 1024) {
    // if (smem_usage < smem_max && smem_usage < kMaxSmemBytesPerformance) {
      TF_CHECK_OK(GpuLaunchKernel(
          concat_variable_kernel<T, IntType, true>, config.block_count,
          config.thread_per_block, smem_usage, gpu_device.stream(), input_ptrs,
          output_scan, static_cast<IntType>(output->dimension(0)),
          static_cast<IntType>(output->dimension(1)), output->data()));
    } else {
      TF_CHECK_OK(GpuLaunchKernel(
          concat_variable_kernel<T, IntType, false>, config.block_count,
          config.thread_per_block, 0, gpu_device.stream(), input_ptrs,
          output_scan, static_cast<IntType>(output->dimension(0)),
          static_cast<IntType>(output->dimension(1)), output->data()));
    }
  }
}

#define REGISTER_GPUCONCAT32(T)                                               \
  template void ConcatGPUSlice<T, int32>(                                     \
      const Eigen::GpuDevice& gpu_device,                                     \
      const std::vector<std::unique_ptr<typename TTypes<T, 2>::ConstMatrix>>& \
          inputs_flat,                                                        \
      typename TTypes<T, 2>::Matrix* output);

#define REGISTER_GPUCONCAT64(T)                                               \
  template void ConcatGPUSlice<T, int64>(                                     \
      const Eigen::GpuDevice& gpu_device,                                     \
      const std::vector<std::unique_ptr<typename TTypes<T, 2>::ConstMatrix>>& \
          inputs_flat,                                                        \
      typename TTypes<T, 2>::Matrix* output);

#define REGISTER_GPU32(T)                                              \
  template void ConcatGPUImpl<T, int32>(                               \
      const Eigen::GpuDevice& d,                                       \
      const GpuDeviceArrayStruct<const T*>& input_ptrs,                \
      const GpuDeviceArrayStruct<int32>& ptr_offsets, bool fixed_size, \
      int split_size, typename TTypes<T, 2>::Matrix* output);

#define REGISTER_GPU64(T)                                                \
  template void ConcatGPUImpl<T, int64>(                                 \
      const Eigen::GpuDevice& d,                                         \
      const GpuDeviceArrayStruct<const T*>& input_ptrs,                  \
      const GpuDeviceArrayStruct<int64_t>& ptr_offsets, bool fixed_size, \
      int split_size, typename TTypes<T, 2>::Matrix* output);

TF_CALL_INTEGRAL_TYPES(REGISTER_GPUCONCAT32);  // int32 Needed for TensorLists.
TF_CALL_GPU_ALL_TYPES(REGISTER_GPUCONCAT32);

TF_CALL_INTEGRAL_TYPES(REGISTER_GPUCONCAT64);  // int32 Needed for TensorLists.
TF_CALL_GPU_ALL_TYPES(REGISTER_GPUCONCAT64);

TF_CALL_INTEGRAL_TYPES(REGISTER_GPU32);  // int32 Needed for TensorLists.
TF_CALL_GPU_ALL_TYPES(REGISTER_GPU32);

TF_CALL_INTEGRAL_TYPES(REGISTER_GPU64);  // int32 Needed for TensorLists.
TF_CALL_GPU_ALL_TYPES(REGISTER_GPU64);

#undef REGISTER_GPUCONCAT32
#undef REGISTER_GPUCONCAT64
#undef REGISTER_GPU32
#undef REGISTER_GPU64

}  // end namespace tensorflow

#endif  // GOOGLE_CUDA || TENSORFLOW_USE_ROCM
