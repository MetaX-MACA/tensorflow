// 2026 - Modified by MetaX Integrated Circuits (Shanghai) Co., Ltd. All Rights Reserved.

/* Copyright 2016-2020 The TensorFlow Authors. All Rights Reserved.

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

// See docs in ../ops/image_ops.cc.

#if GOOGLE_CUDA || TENSORFLOW_USE_ROCM

#define EIGEN_USE_GPU

#include "tensorflow/core/framework/register_types.h"
#include "tensorflow/core/framework/tensor_types.h"
#include "tensorflow/core/kernels/image/resize_bilinear_op.h"
#include "tensorflow/core/platform/types.h"
#include "tensorflow/core/util/determinism.h"
#include "tensorflow/core/util/gpu_kernel_helper.h"

namespace tensorflow {

typedef Eigen::GpuDevice GPUDevice;

namespace {

/*
template <typename T>
__global__ void OptimizedResizeBilinearKernel(
    const int32 nthreads, 
    const T* __restrict__ images, 
    const float height_scale,
    const float width_scale, 
    const int batch, 
    const int in_height, 
    const int in_width, 
    const int channels,
    const int out_height, 
    const int out_width, 
    float* __restrict__ output) {
  
  // 定义tile大小（包含重叠区域）
  constexpr int TILE_WIDTH = 32;
  constexpr int TILE_HEIGHT = 32;
  constexpr int PADDING = 1;  // 每个tile多加载1个像素的边界
  
  // 共享内存声明（动态大小）
  extern __shared__ float smem[];
  
  // 线程局部坐标
  const int tx = threadIdx.x;
  const int ty = threadIdx.y;
  const int out_idx = (blockIdx.y * gridDim.x + blockIdx.x) * blockDim.x * blockDim.y + ty * blockDim.x + tx;
  
  if (out_idx >= nthreads) return;
  
  // 解码输出坐标
  const int c = out_idx % channels;
  const int x = (out_idx / channels) % out_width;
  const int y = (out_idx / (channels * out_width)) % out_height;
  const int b = out_idx / (channels * out_width * out_height);
  
  // 计算源坐标
  const float in_y = (y + 0.5f) * height_scale - 0.5f;
  const float in_x = (x + 0.5f) * width_scale - 0.5f;
  
  // 计算输入tile的起始位置
  const int tile_start_x = max(0, static_cast<int>(in_x) - tx - PADDING);
  const int tile_start_y = max(0, static_cast<int>(in_y) - ty - PADDING);
  const int tile_end_x = min(in_width, tile_start_x + TILE_WIDTH + 2*PADDING);
  const int tile_end_y = min(in_height, tile_start_y + TILE_HEIGHT + 2*PADDING);
  
  // 协作加载tile到共享内存
  for (int iy = tile_start_y + ty; iy < tile_end_y; iy += blockDim.y) {
    for (int ix = tile_start_x + tx; ix < tile_end_x; ix += blockDim.x) {
      const int smem_x = ix - tile_start_x;
      const int smem_y = iy - tile_start_y;
      const int smem_idx = smem_y * (TILE_WIDTH + 2*PADDING) + smem_x;
      
      const int img_idx = ((b * in_height + iy) * in_width + ix) * channels + c;
      smem[smem_idx] = static_cast<float>(images[img_idx]);
    }
  }
  __syncthreads();
  
  // 在共享内存中执行插值
  const int local_x = static_cast<int>(in_x) - tile_start_x;
  const int local_y = static_cast<int>(in_y) - tile_start_y;
  
  const float y_lerp = in_y - floorf(in_y);
  const float x_lerp = in_x - floorf(in_x);
  
  // 从共享内存读取（避免bank conflict）
  const float top_left = smem[local_y * (TILE_WIDTH + 2*PADDING) + local_x];
  const float top_right = smem[local_y * (TILE_WIDTH + 2*PADDING) + local_x + 1];
  const float bottom_left = smem[(local_y + 1) * (TILE_WIDTH + 2*PADDING) + local_x];
  const float bottom_right = smem[(local_y + 1) * (TILE_WIDTH + 2*PADDING) + local_x + 1];
  
  // 双线性插值
  const float top = top_left * (1 - x_lerp) + top_right * x_lerp;
  const float bottom = bottom_left * (1 - x_lerp) + bottom_right * x_lerp;
  output[out_idx] = top * (1 - y_lerp) + bottom * y_lerp;
}
*/
/*
template <typename T>
__global__ void OptimizedResizeBilinearKernel(
    const int32 nthreads,
    const T* __restrict__ images,
    float height_scale,
    float width_scale,
    int batch,
    int in_height,
    int in_width,
    int channels,
    int out_height,
    int out_width,
    float* __restrict__ output) {

  // 使用共享内存缓存输入块（如果需要）
  //extern __shared__ __align__(sizeof(T)) unsigned char shared_mem_raw[];
  //T* shared_mem = reinterpret_cast<T*>(shared_mem_raw);

  const int tile_width = blockDim.x + 1;  // 重叠一个像素
  const int tile_height = blockDim.y + 1;

  // 每个线程处理多个输出像素
  for (int out_idx = blockIdx.x * blockDim.x + threadIdx.x;
       out_idx < nthreads;
       out_idx += blockDim.x * gridDim.x) {

    // 解码输出坐标 (优化整数除法)
    const int c = out_idx % channels;
    const int x = (out_idx / channels) % out_width;
    const int y = (out_idx / (channels * out_width)) % out_height;
    const int b = out_idx / (channels * out_width * out_height);

    // 计算源坐标 (优化浮点计算)
    float in_y = (y+0.5f) * height_scale - 0.5f;
    float in_x = (x+ 0.5f) * width_scale - 0.5f;

    // 边界检查 (避免分支预测惩罚)
    const int top_y_index = max(0, min(static_cast<int>(in_y), in_height - 1));
    const int bottom_y_index = max(0, min(top_y_index + 1, in_height - 1));
    const int left_x_index = max(0, min(static_cast<int>(in_x), in_width - 1));
    const int right_x_index = max(0, min(left_x_index + 1, in_width - 1));

    // 计算插值权重 (简化计算)
    float y_lerp = in_y - floorf(in_y);
    float x_lerp = in_x - floorf(in_x);
    float y_lerp_compl = 1.0f - y_lerp;
    float x_lerp_compl = 1.0f - x_lerp;

    // 预计算内存偏移量 (减少重复计算)
    const size_t top_offset = ((b * in_height + top_y_index) * in_width + left_x_index) * channels + c;
    const size_t bottom_offset = ((b * in_height + bottom_y_index) * in_width + left_x_index) * channels + c;

    // 执行插值 (使用FMA指令优化)
    float top = fma(static_cast<float>(images[top_offset + (right_x_index - left_x_index) * channels]),
                x_lerp,
                images[top_offset] * x_lerp_compl);

    float bottom = fma(static_cast<float>(images[bottom_offset + (right_x_index - left_x_index) * channels]),
                   x_lerp,
                   images[bottom_offset] * x_lerp_compl);

    output[out_idx] =fma(bottom - top, y_lerp, top);
  }
}
*/

template <typename T>
__global__ void ResizeBilinearKernel_faster(
    const int num_channel_threads, const T* __restrict__ images,
    float height_scale, float width_scale, int batch, int in_height,
    int in_width, int channels, int out_height, int out_width,
    float* __restrict__ output) {
  constexpr int kChannelsPerThread = 16 / sizeof(T);
  for (int out_idx = blockIdx.x * blockDim.x + threadIdx.x;
       out_idx < out_width * out_height * num_channel_threads;
       out_idx += blockDim.x * gridDim.x) {
    int idx = out_idx;
    const int c_start = idx % num_channel_threads;
    idx /= num_channel_threads;
    const int x = idx % out_width;
    idx /= out_width;
    const int y = idx % out_height;

    const float in_y = (static_cast<float>(y) + 0.5f) * height_scale - 0.5f;
    const int top_y_index = in_y > 0.0 ? floorf(in_y) : 0;
    const int bottom_y_index =
        (in_y < in_height - 1) ? ceilf(in_y) : in_height - 1;
    const float y_lerp = in_y - floorf(in_y);

    const float in_x = (static_cast<float>(x) + 0.5f) * width_scale - 0.5f;
    const int left_x_index = in_x > 0.0 ? floorf(in_x) : 0;
    const int right_x_index =
        (in_x < in_width - 1) ? ceilf(in_x) : in_width - 1;
    const float x_lerp = in_x - floorf(in_x);

    float top_left_reg[kChannelsPerThread];
    float top_right_reg[kChannelsPerThread];
    float bottom_left_reg[kChannelsPerThread];
    float bottom_right_reg[kChannelsPerThread];
    float out_reg[kChannelsPerThread];
    for (int b = 0; b < batch; b++) {
      for (int c = c_start * kChannelsPerThread; c < channels;
           c += kChannelsPerThread * num_channel_threads) {
        // 16 byte read from global memory and cache them in registers.
        ((float4*)top_left_reg)[0] =
            ((float4*)images)[(((b * in_height + top_y_index) * in_width +
                                left_x_index) *
                                   channels +
                               c) /
                              4];
        ((float4*)top_right_reg)[0] =
            ((float4*)images)[(((b * in_height + top_y_index) * in_width +
                                right_x_index) *
                                   channels +
                               c) /
                              4];
        ((float4*)bottom_left_reg)[0] =
            ((float4*)images)[(((b * in_height + bottom_y_index) * in_width +
                                left_x_index) *
                                   channels +
                               c) /
                              4];
        ((float4*)bottom_right_reg)[0] =
            ((float4*)images)[(((b * in_height + bottom_y_index) * in_width +
                                right_x_index) *
                                   channels +
                               c) /
                              4];
#pragma unroll
        for (int unroll = 0; unroll < kChannelsPerThread; ++unroll) {
          const float top =
              top_left_reg[unroll] +
              (top_right_reg[unroll] - top_left_reg[unroll]) * x_lerp;
          const float bottom =
              bottom_left_reg[unroll] +
              (bottom_right_reg[unroll] - bottom_left_reg[unroll]) * x_lerp;
          out_reg[unroll] = top + (bottom - top) * y_lerp;
        }
        ((float4*)
             output)[(((b * out_height + y) * out_width + x) * channels + c) /
                     4] = ((float4*)out_reg)[0];
      }
    }
  }
}

template <typename T>
__global__ void OptimizedResizeBilinearKernel_float(
    const int32 nthreads, 
    const T* __restrict__ images, 
    const float height_scale,
    const float width_scale, 
    const int batch, 
    const int in_height, 
    const int in_width, 
    const int channels,
    const int out_height, 
    const int out_width, 
    float* __restrict__ output) {
  
  // 使用共享内存缓存输入块
  extern __shared__ float shared_mem[];
  const int tile_width = blockDim.x + 1;  // 重叠一个像素
  const int tile_height = blockDim.y + 1;
  
  // 每个线程处理多个输出像素
  for (int out_idx = blockIdx.x * blockDim.x + threadIdx.x; 
       out_idx < nthreads; 
       out_idx += blockDim.x * gridDim.x) {
    
    // 解码输出坐标 (优化整数除法)
    const int c = out_idx % channels;
    const int x = (out_idx / channels) % out_width;
    const int y = (out_idx / (channels * out_width)) % out_height;
    const int b = out_idx / (channels * out_width * out_height);

    // 计算源坐标 (优化浮点计算)
    const float in_y = (y + 0.5f) * height_scale - 0.5f;
    const float in_x = (x + 0.5f) * width_scale - 0.5f;
    
    // 边界检查 (避免分支预测惩罚)
    const int top_y_index = max(0, min(static_cast<int>(in_y), in_height - 1));
    const int bottom_y_index = max(0, min(top_y_index + 1, in_height - 1));
    const int left_x_index = max(0, min(static_cast<int>(in_x), in_width - 1));
    const int right_x_index = max(0, min(left_x_index + 1, in_width - 1));
    
    // 计算插值权重 (简化计算)
    const float y_lerp = in_y - floorf(in_y);
    const float x_lerp = in_x - floorf(in_x);
    const float y_lerp_compl = 1.0f - y_lerp;
    const float x_lerp_compl = 1.0f - x_lerp;

    // 预计算内存偏移量 (减少重复计算)
    const size_t top_offset = ((b * in_height + top_y_index) * in_width + left_x_index) * channels + c;
    const size_t bottom_offset = ((b * in_height + bottom_y_index) * in_width + left_x_index) * channels + c;

    // 执行插值 (使用FMA指令优化)
    const float top = fma(static_cast<float>(images[top_offset + (right_x_index - left_x_index) * channels]), 
                x_lerp,
                images[top_offset] * x_lerp_compl);
    
    const float bottom = fma(static_cast<float>(images[bottom_offset + (right_x_index - left_x_index) * channels]),
                   x_lerp,
                   images[bottom_offset] * x_lerp_compl);
    
    output[out_idx] = fma(bottom - top, y_lerp, top);
  }
}


template <typename T>
__global__ void ResizeBilinearKernelHalf2(
    const int32 nthreads, const T* __restrict__ images, float height_scale,
    float width_scale, int batch, int in_height, int in_width, int channels,
    int out_height, int out_width, float* __restrict__ output) {
  
  // 确保通道数是偶数（half2需要2个half）
  const int vector_channels = channels / 2;
  const int vector_nthreads = nthreads / 2;

  GPU_1D_KERNEL_LOOP(out_idx, vector_nthreads) {
    int idx = out_idx;
    const int c = idx % vector_channels;
    idx /= vector_channels;
    const int x = idx % out_width;
    idx /= out_width;
    const int y = idx % out_height;
    const int b = idx / out_height;

    // 计算源坐标
    const float in_y = (static_cast<float>(y) + 0.5f) * height_scale - 0.5f;
    const int top_y_index = in_y > 0.0 ? floorf(in_y) : 0;
    const int bottom_y_index = (in_y < in_height - 1) ? ceilf(in_y) : in_height - 1;
    const float y_lerp = in_y - floorf(in_y);

    const float in_x = (static_cast<float>(x) + 0.5f) * width_scale - 0.5f;
    const int left_x_index = in_x > 0.0 ? floorf(in_x) : 0;
    const int right_x_index = (in_x < in_width - 1) ? ceilf(in_x) : in_width - 1;
    const float x_lerp = in_x - floorf(in_x);

    // 使用 __ldg 读取（缓存优化）
    const half2* images_vec = reinterpret_cast<const half2*>(images);
    const half2 top_left = __ldg(&images_vec[((b * in_height + top_y_index) * in_width + left_x_index) * vector_channels + c]);
    const half2 top_right = __ldg(&images_vec[((b * in_height + top_y_index) * in_width + right_x_index) * vector_channels + c]);
    const half2 bottom_left = __ldg(&images_vec[((b * in_height + bottom_y_index) * in_width + left_x_index) * vector_channels + c]);
    const half2 bottom_right = __ldg(&images_vec[((b * in_height + bottom_y_index) * in_width + right_x_index) * vector_channels + c]);

    // 解包为float计算（避免half精度损失）
    float2 tl = __half22float2(top_left);
    float2 tr = __half22float2(top_right);
    float2 bl = __half22float2(bottom_left);
    float2 br = __half22float2(bottom_right);

    // 双线性插值
    float2 top, bottom;
    top.x = tl.x + (tr.x - tl.x) * x_lerp;
    top.y = tl.y + (tr.y - tl.y) * x_lerp;
    bottom.x = bl.x + (br.x - bl.x) * x_lerp;
    bottom.y = bl.y + (br.y - bl.y) * x_lerp;

    float2 result;
    result.x = top.x + (bottom.x - top.x) * y_lerp;
    result.y = top.y + (bottom.y - top.y) * y_lerp;

    // 存储结果
    output[out_idx * 2] = result.x;
    output[out_idx * 2 + 1] = result.y;
  }
}



template <typename T>
__global__ void ResizeBilinearKernel(
    const int32 nthreads, const T* __restrict__ images, float height_scale,
    float width_scale, int batch, int in_height, int in_width, int channels,
    int out_height, int out_width, float* __restrict__ output) {
  GPU_1D_KERNEL_LOOP(out_idx, nthreads) {
    // out_idx = c + channels * (x + out_width * (y + out_height * b))
    int idx = out_idx;
    const int c = idx % channels;
    idx /= channels;
    const int x = idx % out_width;
    idx /= out_width;
    const int y = idx % out_height;
    const int b = idx / out_height;

    const float in_y = (static_cast<float>(y) + 0.5f) * height_scale - 0.5f;
    const int top_y_index = in_y > 0.0 ? floorf(in_y) : 0;
    const int bottom_y_index =
        (in_y < in_height - 1) ? ceilf(in_y) : in_height - 1;
    const float y_lerp = in_y - floorf(in_y);

    const float in_x = (static_cast<float>(x) + 0.5f) * width_scale - 0.5f;
    const int left_x_index = in_x > 0.0 ? floorf(in_x) : 0;
    const int right_x_index =
        (in_x < in_width - 1) ? ceilf(in_x) : in_width - 1;
    const float x_lerp = in_x - floorf(in_x);

    const float top_left(
        images[((b * in_height + top_y_index) * in_width + left_x_index) *
                   channels +
               c]);
    const float top_right(
        images[((b * in_height + top_y_index) * in_width + right_x_index) *
                   channels +
               c]);
    const float bottom_left(
        images[((b * in_height + bottom_y_index) * in_width + left_x_index) *
                   channels +
               c]);
    const float bottom_right(
        images[((b * in_height + bottom_y_index) * in_width + right_x_index) *
                   channels +
               c]);

    const float top = top_left + (top_right - top_left) * x_lerp;
    const float bottom = bottom_left + (bottom_right - bottom_left) * x_lerp;
    output[out_idx] = top + (bottom - top) * y_lerp;
  }
}

/*
template <typename T>
__global__ void OptimizedResizeBilinearKernel(
    const int nthreads, 
    const T* __restrict__ images, 
    const float height_scale,
    const float width_scale, 
    const int batch, 
    const int in_height, 
    const int in_width, 
    const int channels,
    const int out_height, 
    const int out_width, 
    float* __restrict__ output) {
  
  // 定义tile大小（包含重叠区域）
  constexpr int TILE_WIDTH = 32;
  constexpr int TILE_HEIGHT = 32;
  constexpr int PADDING = 1;  // 每个tile多加载1个像素的边界
  
  // 共享内存声明（动态大小）
  extern __shared__ float smem[];
  
  // 线程局部坐标
  const int tx = threadIdx.x;
  const int ty = threadIdx.y;
  const int out_idx = (blockIdx.y * gridDim.x + blockIdx.x) * blockDim.x * blockDim.y + ty * blockDim.x + tx;
  
  if (out_idx >= nthreads) return;
  
  // 解码输出坐标
  const int c = out_idx % channels;
  const int x = (out_idx / channels) % out_width;
  const int y = (out_idx / (channels * out_width)) % out_height;
  const int b = out_idx / (channels * out_width * out_height);
  
  // 计算源坐标
  const float in_y = (y + 0.5f) * height_scale - 0.5f;
  const float in_x = (x + 0.5f) * width_scale - 0.5f;
  
  // 计算输入tile的起始位置
  const int tile_start_x = max(0, static_cast<int>(in_x) - tx - PADDING);
  const int tile_start_y = max(0, static_cast<int>(in_y) - ty - PADDING);
  const int tile_end_x = min(in_width, tile_start_x + TILE_WIDTH + 2*PADDING);
  const int tile_end_y = min(in_height, tile_start_y + TILE_HEIGHT + 2*PADDING);
  
  // 协作加载tile到共享内存
  for (int iy = tile_start_y + ty; iy < tile_end_y; iy += blockDim.y) {
    for (int ix = tile_start_x + tx; ix < tile_end_x; ix += blockDim.x) {
      const int smem_x = ix - tile_start_x;
      const int smem_y = iy - tile_start_y;
      const int smem_idx = smem_y * (TILE_WIDTH + 2*PADDING) + smem_x;
      
      const int img_idx = ((b * in_height + iy) * in_width + ix) * channels + c;
      smem[smem_idx] = static_cast<float>(images[img_idx]);
    }
  }
  __syncthreads();
  
  // 在共享内存中执行插值
  const int local_x = static_cast<int>(in_x) - tile_start_x;
  const int local_y = static_cast<int>(in_y) - tile_start_y;
  
  const float y_lerp = in_y - floorf(in_y);
  const float x_lerp = in_x - floorf(in_x);
  
  // 从共享内存读取（避免bank conflict）
  const float top_left = smem[local_y * (TILE_WIDTH + 2*PADDING) + local_x];
  const float top_right = smem[local_y * (TILE_WIDTH + 2*PADDING) + local_x + 1];
  const float bottom_left = smem[(local_y + 1) * (TILE_WIDTH + 2*PADDING) + local_x];
  const float bottom_right = smem[(local_y + 1) * (TILE_WIDTH + 2*PADDING) + local_x + 1];
  
  // 双线性插值
  const float top = top_left * (1 - x_lerp) + top_right * x_lerp;
  const float bottom = bottom_left * (1 - x_lerp) + bottom_right * x_lerp;
  output[out_idx] = top * (1 - y_lerp) + bottom * y_lerp;
}

*/
template <typename T>
__global__ void ResizeBilinearKernel_shared(
    const int32 nthreads, const T* __restrict__ images, float height_scale,
    float width_scale, int batch, int in_height, int in_width, int channels,
    int out_height, int out_width, float* __restrict__ output) {
  
  extern __shared__ __align__(sizeof(float)) unsigned char smem[];
  float* shared_tile = reinterpret_cast<float*>(smem);
  const int tile_width = blockDim.x + 1;
  const int tile_height = blockDim.y + 1;

  GPU_1D_KERNEL_LOOP(out_idx, nthreads) {
    int idx = out_idx;
    const int c = idx % channels;
    idx /= channels;
    const int x = idx % out_width;
    idx /= out_width;
    const int y = idx % out_height;
    const int b = idx / out_height;

    // 计算输入坐标
    const float in_y = (y + 0.5f) * height_scale - 0.5f;
    const int top_y = max(0, static_cast<int>(floorf(in_y)));
    const int bottom_y = min(in_height - 1, top_y + 1);
    const float y_lerp = in_y - top_y;

    const float in_x = (x + 0.5f) * width_scale - 0.5f;
    const int left_x = max(0, static_cast<int>(floorf(in_x)));
    const int right_x = min(in_width - 1, left_x + 1);
    const float x_lerp = in_x - left_x;

    // 加载到共享内存
    if (threadIdx.y < tile_height && threadIdx.x < tile_width) {
      int load_y = top_y + threadIdx.y;
      int load_x = left_x + threadIdx.x;
      if (load_y < in_height && load_x < in_width) {
        shared_tile[threadIdx.y * tile_width + threadIdx.x] = 
          static_cast<float>(images[((b * in_height + load_y) * in_width + load_x) * channels + c]);
      }
    }
    __syncthreads();

    // 双线性插值
    const float top_left = shared_tile[0];
    const float top_right = shared_tile[1];
    const float bottom_left = shared_tile[tile_width];
    const float bottom_right = shared_tile[tile_width + 1];

    const float top = top_left + (top_right - top_left) * x_lerp;
    const float bottom = bottom_left + (bottom_right - bottom_left) * x_lerp;
    output[out_idx] = top + (bottom - top) * y_lerp;
  }
}



template <typename T>
__global__ void ResizeBilinearGradKernel(const int32 nthreads,
                                         const float* __restrict__ input_grad,
                                         float height_scale, float width_scale,
                                         int batch, int original_height,
                                         int original_width, int channels,
                                         int resized_height, int resized_width,
                                         T* __restrict__ output_grad) {
  GPU_1D_KERNEL_LOOP(in_idx, nthreads) {
    // 预计算常用值
    const int channel_stride = channels;
    const int width_stride = original_width * channel_stride;
    const int height_stride = original_height * width_stride;
    
    int idx = in_idx;
    const int c = idx % channels;
    idx /= channels;
    const int x = idx % resized_width;
    idx /= resized_width;
    const int y = idx % resized_height;
    const int b = idx / resized_height;

    // 计算y方向插值
    const float original_y = (static_cast<float>(y) + 0.5f) * height_scale - 0.5f;
    const int top_y_index = max(0, min(static_cast<int>(floorf(original_y)), original_height - 1));
    const int bottom_y_index = max(0, min(static_cast<int>(ceilf(original_y)), original_height - 1));
    const float y_lerp = original_y - floorf(original_y);

    // 计算x方向插值
    const float original_x = (static_cast<float>(x) + 0.5f) * width_scale - 0.5f;
    const int left_x_index = max(0, min(static_cast<int>(floorf(original_x)), original_width - 1));
    const int right_x_index = max(0, min(static_cast<int>(ceilf(original_x)), original_width - 1));
    const float x_lerp = original_x - floorf(original_x);

    // 预计算输入梯度值
    const float input_grad_val = input_grad[in_idx];
    
    // 计算top贡献
    const float dtop = (1 - y_lerp) * input_grad_val;
    const float dtop_left = (1 - x_lerp) * dtop;
    const float dtop_right = x_lerp * dtop;
    
    // 计算bottom贡献
    const float dbottom = y_lerp * input_grad_val;
    const float dbottom_left = (1 - x_lerp) * dbottom;
    const float dbottom_right = x_lerp * dbottom;
    
    // 计算输出梯度地址
    T* top_left_addr = output_grad + (b * height_stride + top_y_index * width_stride + left_x_index * channel_stride + c);
    T* top_right_addr = output_grad + (b * height_stride + top_y_index * width_stride + right_x_index * channel_stride + c);
    T* bottom_left_addr = output_grad + (b * height_stride + bottom_y_index * width_stride + left_x_index * channel_stride + c);
    T* bottom_right_addr = output_grad + (b * height_stride + bottom_y_index * width_stride + right_x_index * channel_stride + c);
    
    // 原子添加
    GpuAtomicAdd(top_left_addr, static_cast<T>(dtop_left));
    GpuAtomicAdd(top_right_addr, static_cast<T>(dtop_right));
    GpuAtomicAdd(bottom_left_addr, static_cast<T>(dbottom_left));
    GpuAtomicAdd(bottom_right_addr, static_cast<T>(dbottom_right));
  }
}

template <typename T>
__global__ void ResizeBilinearGradKernel_org(const int32 nthreads,
                                         const float* __restrict__ input_grad,
                                         float height_scale, float width_scale,
                                         int batch, int original_height,
                                         int original_width, int channels,
                                         int resized_height, int resized_width,
                                         T* __restrict__ output_grad) {
  GPU_1D_KERNEL_LOOP(in_idx, nthreads) {
    // in_idx = c + channels * (x + resized_width * (y + resized_height * b))
    int idx = in_idx;
    const int c = idx % channels;
    idx /= channels;
    const int x = idx % resized_width;
    idx /= resized_width;
    const int y = idx % resized_height;
    const int b = idx / resized_height;

    const float original_y =
        (static_cast<float>(y) + 0.5f) * height_scale - 0.5f;
    const int top_y_index = original_y > 0.0 ? floorf(original_y) : 0;
    const int bottom_y_index = (original_y < original_height - 1)
                                   ? ceilf(original_y)
                                   : original_height - 1;
    const float y_lerp = original_y - floorf(original_y);

    const float original_x =
        (static_cast<float>(x) + 0.5f) * width_scale - 0.5f;

    const int left_x_index = original_x > 0.0 ? floorf(original_x) : 0;
    const int right_x_index = (original_x < original_width - 1)
                                  ? ceilf(original_x)
                                  : original_width - 1;
    const float x_lerp = original_x - floorf(original_x);

    const float dtop = (1 - y_lerp) * input_grad[in_idx];
    GpuAtomicAdd(output_grad +
                     ((b * original_height + top_y_index) * original_width +
                      left_x_index) *
                         channels +
                     c,
                 static_cast<T>((1 - x_lerp) * dtop));
    GpuAtomicAdd(output_grad +
                     ((b * original_height + top_y_index) * original_width +
                      right_x_index) *
                         channels +
                     c,
                 static_cast<T>(x_lerp * dtop));

    const float dbottom = y_lerp * input_grad[in_idx];
    GpuAtomicAdd(output_grad +
                     ((b * original_height + bottom_y_index) * original_width +
                      left_x_index) *
                         channels +
                     c,
                 static_cast<T>((1 - x_lerp) * dbottom));
    GpuAtomicAdd(output_grad +
                     ((b * original_height + bottom_y_index) * original_width +
                      right_x_index) *
                         channels +
                     c,
                 static_cast<T>(x_lerp * dbottom));
  }
}

template <typename T>
__global__ void ResizeBilinearDeterministicGradKernel(
    const int32 nthreads, const float* __restrict__ input_grad,
    float height_scale, float inverse_height_scale, float width_scale,
    float inverse_width_scale, int batch, int original_height,
    int original_width, int channels, int resized_height, int resized_width,
    float offset, T* __restrict__ output_grad) {
  GPU_1D_KERNEL_LOOP(out_idx, nthreads) {
    // out_idx = c + channels * (x + original_width * (y + original_height * b))
    int idx = out_idx;
    const int c = idx % channels;
    idx /= channels;
    const int out_x_center = idx % original_width;
    idx /= original_width;
    const int out_y_center = idx % original_height;
    const int b = idx / original_height;

    int in_y_start = max(
        0, __float2int_ru((out_y_center - 1 + offset) * inverse_height_scale -
                          offset));
    const float out_y_start = (in_y_start + offset) * height_scale - offset;
    int in_x_start =
        max(0, __float2int_ru(
                   (out_x_center - 1 + offset) * inverse_width_scale - offset));
    const float out_x_start = (in_x_start + offset) * width_scale - offset;
    T acc = T(0);
    // For clarity, prior to C++17, while loops are preferable to for loops here
    float out_y = out_y_start;
    int in_y = in_y_start;
    while (out_y < out_y_center + 1 && in_y < resized_height) {
      float out_x = out_x_start;
      int in_x = in_x_start;
      while (out_x < out_x_center + 1 && in_x < resized_width) {
        int in_idx =
            ((b * resized_height + in_y) * resized_width + in_x) * channels + c;
        // Clamping to zero is necessary because out_x and out_y can be negative
        // due to half-pixel adjustments to out_y_start and out_x_start.
        // Clamping to height/width is necessary when upscaling.
        float out_y_clamped = fmaxf(0, fminf(out_y, original_height - 1));
        float out_x_clamped = fmaxf(0, fminf(out_x, original_width - 1));
        float y_lerp = (1 - fabsf(out_y_clamped - out_y_center));
        float x_lerp = (1 - fabsf(out_x_clamped - out_x_center));
        acc += static_cast<T>(input_grad[in_idx] * y_lerp * x_lerp);
        out_x += width_scale;
        in_x++;
      }
      out_y += height_scale;
      in_y++;
    }
    output_grad[out_idx] = acc;
  }
}

template <typename T>
__global__ void LegacyResizeBilinearKernel(
    const int32 nthreads, const T* __restrict__ images, float height_scale,
    float width_scale, int batch, int in_height, int in_width, int channels,
    int out_height, int out_width, float* __restrict__ output) {
  GPU_1D_KERNEL_LOOP(out_idx, nthreads) {
    // out_idx = c + channels * (x + out_width * (y + out_height * b))
    int idx = out_idx;
    const int c = idx % channels;
    idx /= channels;
    const int x = idx % out_width;
    idx /= out_width;
    const int y = idx % out_height;
    const int b = idx / out_height;

    const float in_y = y * height_scale;
    const int top_y_index = floorf(in_y);
    const int bottom_y_index =
        (in_y < in_height - 1) ? ceilf(in_y) : in_height - 1;
    const float y_lerp = in_y - top_y_index;

    const float in_x = x * width_scale;
    const int left_x_index = floorf(in_x);
    const int right_x_index =
        (in_x < in_width - 1) ? ceilf(in_x) : in_width - 1;
    const float x_lerp = in_x - left_x_index;

    const float top_left(
        images[((b * in_height + top_y_index) * in_width + left_x_index) *
                   channels +
               c]);
    const float top_right(
        images[((b * in_height + top_y_index) * in_width + right_x_index) *
                   channels +
               c]);
    const float bottom_left(
        images[((b * in_height + bottom_y_index) * in_width + left_x_index) *
                   channels +
               c]);
    const float bottom_right(
        images[((b * in_height + bottom_y_index) * in_width + right_x_index) *
                   channels +
               c]);

    const float top = top_left + (top_right - top_left) * x_lerp;
    const float bottom = bottom_left + (bottom_right - bottom_left) * x_lerp;
    output[out_idx] = top + (bottom - top) * y_lerp;
  }
}

template <typename T>
__global__ void LegacyResizeBilinearGradKernel(
    const int32 nthreads, const float* __restrict__ input_grad,
    float height_scale, float width_scale, int batch, int original_height,
    int original_width, int channels, int resized_height, int resized_width,
    T* __restrict__ output_grad) {
  GPU_1D_KERNEL_LOOP(in_idx, nthreads) {
    // in_idx = c + channels * (x + resized_width * (y + resized_height * b))
    int idx = in_idx;
    const int c = idx % channels;
    idx /= channels;
    const int x = idx % resized_width;
    idx /= resized_width;
    const int y = idx % resized_height;
    const int b = idx / resized_height;

    const float original_y = y * height_scale;
    const int top_y_index = floorf(original_y);
    const int bottom_y_index = (original_y < original_height - 1)
                                   ? ceilf(original_y)
                                   : original_height - 1;
    const float y_lerp = original_y - top_y_index;

    const float original_x = x * width_scale;
    const int left_x_index = floorf(original_x);
    const int right_x_index = (original_x < original_width - 1)
                                  ? ceilf(original_x)
                                  : original_width - 1;
    const float x_lerp = original_x - left_x_index;

    const float dtop = (1 - y_lerp) * input_grad[in_idx];
    GpuAtomicAdd(output_grad +
                     ((b * original_height + top_y_index) * original_width +
                      left_x_index) *
                         channels +
                     c,
                 static_cast<T>((1 - x_lerp) * dtop));
    GpuAtomicAdd(output_grad +
                     ((b * original_height + top_y_index) * original_width +
                      right_x_index) *
                         channels +
                     c,
                 static_cast<T>(x_lerp * dtop));

    const float dbottom = y_lerp * input_grad[in_idx];
    GpuAtomicAdd(output_grad +
                     ((b * original_height + bottom_y_index) * original_width +
                      left_x_index) *
                         channels +
                     c,
                 static_cast<T>((1 - x_lerp) * dbottom));
    GpuAtomicAdd(output_grad +
                     ((b * original_height + bottom_y_index) * original_width +
                      right_x_index) *
                         channels +
                     c,
                 static_cast<T>(x_lerp * dbottom));
  }
}

}  // namespace

namespace functor {

// Partial specialization of ResizeBilinear functor for a GPUDevice.
template <typename T>
struct ResizeBilinear<GPUDevice, T> {
  void operator()(const GPUDevice& d, typename TTypes<T, 4>::ConstTensor images,
                  const float height_scale, const float width_scale,
                  const bool half_pixel_centers,
                  typename TTypes<float, 4>::Tensor output) {
    const int batch = images.dimension(0);
    const int in_height = images.dimension(1);
    const int in_width = images.dimension(2);
    const int channels = images.dimension(3);

    const int out_height = output.dimension(1);
    const int out_width = output.dimension(2);

    const int total_count = batch * out_height * out_width * channels;
    if (total_count == 0) return;

    GpuLaunchConfig config = GetGpuLaunchConfig(total_count, d);
    void (*kernel)(const int num_threads, const T* __restrict__ images,
                   float height_scale, float width_scale, int batch,
                   int in_height, int in_width, int channels, int out_height,
                   int out_width, float* __restrict__ output) =
        LegacyResizeBilinearKernel<T>;

    if (half_pixel_centers) {
      // If centers are not at half-pixel, use the legacy kernel instead.
      kernel = ResizeBilinearKernel<T>;
      //kernel = OptimizedResizeBilinearKernel<T>;
      //kernel=ResizeBilinearKernel_shared<T>;
      // 16 bytes per thread and 8 threads for coalesced 128 bytes global memory
      // access.
      if(std::is_same<Eigen::half, T>::value)
      kernel=ResizeBilinearKernelHalf2<T>;
      constexpr int max_num_threads_per_pixel = 8;
      constexpr int channels_per_thread = 16 / sizeof(T);
      if (channels % channels_per_thread == 0 &&
          std::is_same<float, T>::value) {
        int num_threads_per_pixel =
            std::min(max_num_threads_per_pixel, channels / channels_per_thread);
        config = GetGpuLaunchConfig(
            out_height * out_width * num_threads_per_pixel, d);
        config.virtual_thread_count = num_threads_per_pixel;
        kernel = ResizeBilinearKernel_faster<T>;
      }
    }

    TF_CHECK_OK(
        GpuLaunchKernel(kernel, config.block_count, config.thread_per_block, 0,
                        d.stream(), config.virtual_thread_count, images.data(),
                        height_scale, width_scale, batch, in_height, in_width,
                        channels, out_height, out_width, output.data()));
  }
};






template <typename T>
__global__ void OptimizedResizeBilinearKernel_wcy_bk(
    const int32 nthreads, 
    const T* __restrict__ images, 
    const T height_scale,
    const T width_scale, 
    const int batch, 
    const int in_height, 
    const int in_width, 
    const int channels,
    const int out_height, 
    const int out_width, 
    T* __restrict__ output) {
  
  // 使用共享内存缓存输入块（如果需要）
  extern __shared__ __align__(sizeof(T)) unsigned char shared_mem_raw[];
  T* shared_mem = reinterpret_cast<T*>(shared_mem_raw);
  
  const int tile_width = blockDim.x + 1;  // 重叠一个像素
  const int tile_height = blockDim.y + 1;
  
  // 每个线程处理多个输出像素
  for (int out_idx = blockIdx.x * blockDim.x + threadIdx.x; 
       out_idx < nthreads; 
       out_idx += blockDim.x * gridDim.x) {
    
    // 解码输出坐标 (优化整数除法)
    const int c = out_idx % channels;
    const int x = (out_idx / channels) % out_width;
    const int y = (out_idx / (channels * out_width)) % out_height;
    const int b = out_idx / (channels * out_width * out_height);

    // 计算源坐标 (优化浮点计算)
    const T in_y = (static_cast<T>(y) + static_cast<T>(0.5)) * height_scale - static_cast<T>(0.5);
    const T in_x = (static_cast<T>(x) + static_cast<T>(0.5)) * width_scale - static_cast<T>(0.5);
    
    // 边界检查 (避免分支预测惩罚)
    const int top_y_index = max(0, min(static_cast<int>(in_y), in_height - 1));
    const int bottom_y_index = max(0, min(top_y_index + 1, in_height - 1));
    const int left_x_index = max(0, min(static_cast<int>(in_x), in_width - 1));
    const int right_x_index = max(0, min(left_x_index + 1, in_width - 1));
    
    // 计算插值权重 (简化计算)
    const T y_lerp = in_y - floorf(in_y);
    const T x_lerp = in_x - floorf(in_x);
    const T y_lerp_compl = static_cast<T>(1.0) - y_lerp;
    const T x_lerp_compl = static_cast<T>(1.0) - x_lerp;

    // 预计算内存偏移量 (减少重复计算)
    const size_t top_offset = ((b * in_height + top_y_index) * in_width + left_x_index) * channels + c;
    const size_t bottom_offset = ((b * in_height + bottom_y_index) * in_width + left_x_index) * channels + c;

    // 执行插值 (使用FMA指令优化)
    const T top = fma(images[top_offset + (right_x_index - left_x_index) * channels], 
                x_lerp,
                images[top_offset] * x_lerp_compl);
    
    const T bottom = fma(images[bottom_offset + (right_x_index - left_x_index) * channels],
                   x_lerp,
                   images[bottom_offset] * x_lerp_compl);
    
    output[out_idx] = fma(bottom - top, y_lerp, top);
  }
}
// Partial specialization of ResizeBilinearGrad functor for a GPUDevice.
template <typename T>
struct ResizeBilinearGrad<GPUDevice, T> {
  void operator()(const GPUDevice& d,
                  typename TTypes<float, 4>::ConstTensor input_grad,
                  const float height_scale, const float width_scale,
                  const bool half_pixel_centers,
                  typename TTypes<T, 4>::Tensor output_grad) {
    const int batch = output_grad.dimension(0);
    const int original_height = output_grad.dimension(1);
    const int original_width = output_grad.dimension(2);
    const int channels = output_grad.dimension(3);

    const int resized_height = input_grad.dimension(1);
    const int resized_width = input_grad.dimension(2);

    int total_count;
    GpuLaunchConfig config;

    total_count = batch * original_height * original_width * channels;
    if (total_count == 0) return;
    config = GetGpuLaunchConfig(total_count, d);

    if (OpDeterminismRequired()) {
      // The scale values below should never be zero, enforced by
      // ImageResizerGradientState
      float inverse_height_scale = 1 / height_scale;
      float inverse_width_scale = 1 / width_scale;
      float offset = half_pixel_centers ? 0.5 : 0;
      TF_CHECK_OK(GpuLaunchKernel(
          ResizeBilinearDeterministicGradKernel<T>, config.block_count,
          config.thread_per_block, 0, d.stream(), config.virtual_thread_count,
          input_grad.data(), height_scale, inverse_height_scale, width_scale,
          inverse_width_scale, batch, original_height, original_width, channels,
          resized_height, resized_width, offset, output_grad.data()));
    } else {
      // Initialize output_grad with all zeros.
      TF_CHECK_OK(GpuLaunchKernel(
          SetZero<T>, config.block_count, config.thread_per_block, 0,
          d.stream(), config.virtual_thread_count, output_grad.data()));
      // Accumulate.
      total_count = batch * resized_height * resized_width * channels;
      config = GetGpuLaunchConfig(total_count, d);
      if (half_pixel_centers) {
        TF_CHECK_OK(GpuLaunchKernel(
            ResizeBilinearGradKernel<T>, config.block_count,
            config.thread_per_block, 0, d.stream(), config.virtual_thread_count,
            input_grad.data(), height_scale, width_scale, batch,
            original_height, original_width, channels, resized_height,
            resized_width, output_grad.data()));
      } else {
        TF_CHECK_OK(GpuLaunchKernel(
            LegacyResizeBilinearGradKernel<T>, config.block_count,
            config.thread_per_block, 0, d.stream(), config.virtual_thread_count,
            input_grad.data(), height_scale, width_scale, batch,
            original_height, original_width, channels, resized_height,
            resized_width, output_grad.data()));
      }
    }
  }
};

#define DEFINE_GPU_SPEC(T) template struct ResizeBilinear<GPUDevice, T>;

TF_CALL_GPU_NUMBER_TYPES(DEFINE_GPU_SPEC);

#define DEFINE_GRAD_GPU_SPEC(T) \
  template struct ResizeBilinearGrad<GPUDevice, T>;

TF_CALL_GPU_NUMBER_TYPES(DEFINE_GRAD_GPU_SPEC);

#undef DEFINE_GPU_SPEC
#undef DEFINE_GRAD_GPU_SPEC

}  // namespace functor
}  // namespace tensorflow

#endif  // GOOGLE_CUDA || TENSORFLOW_USE_ROCM
