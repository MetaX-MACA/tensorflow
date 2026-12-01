// 2026 - Modified by MetaX Integrated Circuits (Shanghai) Co., Ltd. All Rights Reserved.

/* Copyright 2016 The TensorFlow Authors. All Rights Reserved.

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

#include "tensorflow/core/framework/register_types.h"
#include "tensorflow/core/kernels/gather_nd_op.h"
#include "tensorflow/core/platform/types.h"
#include "tensorflow/core/util/gpu_kernel_helper.h"

namespace tensorflow {

typedef Eigen::GpuDevice GPUDevice;

template <typename T, typename Index, int IXDIM>
__global__ void GatherSliceOpKernel(
    const T* __restrict__ params, const Index* __restrict__ indices,
    T* __restrict__ out, const Eigen::array<int64, IXDIM> batch_strides,
    const Eigen::array<int64, IXDIM> batch_indices, const int64 indices_size,
    const int64 slice_size, const int64 out_size) {
  // TODO(ebrevdo): reduce inner loop into two loops:
  // one over the number of locs, and one over the offsets inside the locs.
  GPU_1D_KERNEL_LOOP(i, out_size) {
    const Index loc = i / slice_size;
    const auto indices_i = indices + IXDIM * loc;
    bool out_of_bounds = false;
    Index offset = 0;
#pragma unroll
    for (int j = 0; j < IXDIM; ++j) {
      const Index index_j = ldg(indices_i + j);
      out_of_bounds |= !FastBoundsCheck(index_j, batch_indices[j]);
      offset += batch_strides[j] * index_j;
    }
    // TODO(ebrevdo):
    // This is the only part that depends on the offset.  The part
    // above does not need to be executed for every index i.
    // Is there a way to break the outer loop into two loops?  One
    // that determines how many slice_size-length locs are iterated
    // over, and another that iterates over slice_size iterations for
    // the correct indices?
    // NOTE(eriche):
    // You can consider one kernel where a warp or block is assigned
    // to one offset.  The calculation of offset can be shared within
    // the warp or block and then the warp / block can cooperate to
    // the copy.
    const Index loc_offset = i - loc * slice_size;
    out[i] = (out_of_bounds) ? T(0) : ldg(params + offset + loc_offset);
  }
}
template <typename T, typename Index, int IXDIM>
__global__ void GatherSliceOpKernel_v(
    const T* __restrict__ params, // 输入数据
    const Index* __restrict__ indices, // 所需要的位置
    T* __restrict__ out, // 输出数据
    const Eigen::array<int64, IXDIM> batch_strides,  // 每个维度的偏移量
    const Eigen::array<int64, IXDIM> batch_indices,  // 每个维度的上限
    const int64 indices_size,  // 总的index的长度
    const int64 slice_size, // 输出单个数据的大小
    const int64 out_size  // 输出总大小
    ) {
  const int size_times = sizeof(float4) / sizeof(Index);
  const int IXDIM_f4 = (IXDIM + size_times - 1) / size_times;
  GPU_1D_KERNEL_LOOP(i, out_size) { // 第几个输出元素
    const Index loc = i / slice_size;  // 第几个输出单元
    const auto indices_i = indices + IXDIM * loc;  // 当前单元的index位置
    bool out_of_bounds = false;
    Index offset = 0;

    float4 idx_f4;
    Index* idx_f4_ptr = (Index*)&idx_f4;
    float4* indices_i_f4 = (float4*)indices_i;
    for (int j = 0; j < IXDIM_f4; j ++ ){
      idx_f4 = *(indices_i_f4 + j);
      for (int k = 0; k < size_times && j * size_times + k < IXDIM; k ++ ){
        int idx_j = j * size_times + k;
        const Index index_j = idx_f4_ptr[k];
        out_of_bounds |= !FastBoundsCheck(index_j, batch_indices[idx_j]);
        offset += batch_strides[idx_j] * index_j;
      }
    }

    // i的在slice中的位置
    const Index loc_offset = i - loc * slice_size;
    out[i] = (out_of_bounds) ? T(0) : ldg(params + offset + loc_offset);
  }
}

template <typename T, typename Index, int IXDIM>
__global__ void GatherSliceOpKernel_vs(
    const T* __restrict__ params, // 输入数据
    const Index* __restrict__ indices, // 所需要的位置
    T* __restrict__ out, // 输出数据
    const Eigen::array<int64, IXDIM> batch_strides,  // 每个维度的偏移量
    const Eigen::array<int64, IXDIM> batch_indices,  // 每个维度的上限
    const int64 indices_size,  // 总的index的长度
    const int64 slice_size, // 输出单个数据的大小
    const int64 out_size  // 输出总大小, 
    ) {
  const int size_times = sizeof(float4) / sizeof(T);
  const int f4_out_size = out_size / size_times;
  const int f4_slice_size = slice_size / size_times;
  GPU_1D_KERNEL_LOOP(i, f4_out_size) { // 第几个输出元素
    const Index loc = i / f4_slice_size;  // 第几个输出单元
    const auto indices_i = indices + IXDIM * loc;  // 当前单元的index位置
    bool out_of_bounds = false;
    Index offset = 0;
#pragma unroll
    // 计算当前index下标(访存indices)
    for (int j = 0; j < IXDIM; ++j) {
      const Index index_j = ldg(indices_i + j);
      out_of_bounds |= !FastBoundsCheck(index_j, batch_indices[j]);
      offset += batch_strides[j] * index_j;
    }
    // i的在slice中的位置
    const Index loc_offset = i - loc * f4_slice_size;
    *((float4*)(out) + i) = (out_of_bounds) ? make_float4(0.0, 0.0, 0.0, 0.0) : *((float4*)(params + offset) + loc_offset);
  }
}


namespace functor {

template <typename T, typename Index, int IXDIM>
struct GatherNdSlice<GPUDevice, T, Index, IXDIM> {
  Index operator()(const GPUDevice& d, const Index unused_slice_size,
                   typename TTypes<int32>::Scalar Tscratch,
                   typename TTypes<T, IXDIM + 1>::ConstTensor Tparams,
                   typename TTypes<Index>::ConstMatrix Tindices,
                   typename TTypes<T>::Matrix Tout) {
    const int64 indices_size = Tindices.dimension(1);
    const int64 out_size = Tout.size();
    int64 s_size = Tout.dimension(1);
    Eigen::array<int64, IXDIM> batch_strides;
    Eigen::array<int64, IXDIM> batch_indices;
    if (IXDIM > 0) {
      batch_strides[size_t(IXDIM - 1)] = s_size;
      batch_indices[size_t(IXDIM - 1)] = Tparams.dimension(IXDIM - 1);
    }
    for (int i = IXDIM - 1; i > 0; --i) {
      batch_indices[i - 1] = Tparams.dimension(i - 1);
      batch_strides[i - 1] = batch_strides[i] * Tparams.dimension(i);
    }
    GpuLaunchConfig config = GetGpuLaunchConfig(out_size, d);

    const int size_times = sizeof(float4) / sizeof(T);
    // const int new_block_count = std::min((int)(out_size + config.thread_per_block - 1) / config.thread_per_block, config.block_count * 32);
    // TF_CHECK_OK(GpuLaunchKernel(GatherSliceOpKernel<T, Index, IXDIM>,
    //                             new_block_count, config.thread_per_block, 0,
    //                             d.stream(), Tparams.data(), Tindices.data(),
    //                             Tout.data(), batch_strides, batch_indices,
    //                             indices_size, s_size, out_size));
    //std::cout << out_size << std::endl;
    if (s_size % size_times){
      TF_CHECK_OK(GpuLaunchKernel(GatherSliceOpKernel<T, Index, IXDIM>,
                                config.block_count, config.thread_per_block, 0,
                                d.stream(), Tparams.data(), Tindices.data(),
                                Tout.data(), batch_strides, batch_indices,
                                indices_size, s_size, out_size));
    }
    else {
      // std::cout << "threads_num" << config.block_count * config.thread_per_block << std::endl;
      // std::cout << "out_size" << out_size << std::endl;
      TF_CHECK_OK(GpuLaunchKernel(GatherSliceOpKernel_vs<T, Index, IXDIM>,
                                config.block_count, config.thread_per_block / size_times, 0,
                                d.stream(), Tparams.data(), Tindices.data(),
                                Tout.data(), batch_strides, batch_indices,
                                indices_size, s_size, out_size));
    }
    // TODO(ebrevdo): enable indices validation on GPU.
    // Right now checking for indices out of bound in the kernel would
    // require copying code between GPU/CPU, and is too slow.
    return -1;
  }
};

}  // namespace functor

#define DEFINE_GPU_SPECS_INDEX_NDIM(T, Index, NDIM) \
  template struct functor::GatherNdSlice<GPUDevice, T, Index, NDIM>;

#define DEFINE_GPU_SPECS_INDEX(T, Index)    \
  DEFINE_GPU_SPECS_INDEX_NDIM(T, Index, 0); \
  DEFINE_GPU_SPECS_INDEX_NDIM(T, Index, 1); \
  DEFINE_GPU_SPECS_INDEX_NDIM(T, Index, 2); \
  DEFINE_GPU_SPECS_INDEX_NDIM(T, Index, 3); \
  DEFINE_GPU_SPECS_INDEX_NDIM(T, Index, 4); \
  DEFINE_GPU_SPECS_INDEX_NDIM(T, Index, 5); \
  DEFINE_GPU_SPECS_INDEX_NDIM(T, Index, 6); \
  DEFINE_GPU_SPECS_INDEX_NDIM(T, Index, 7);

#define DEFINE_GPU_SPECS(T)         \
  DEFINE_GPU_SPECS_INDEX(T, int32); \
  DEFINE_GPU_SPECS_INDEX(T, int64);

TF_CALL_INTEGRAL_TYPES(DEFINE_GPU_SPECS);
TF_CALL_GPU_NUMBER_TYPES(DEFINE_GPU_SPECS);
TF_CALL_COMPLEX_TYPES(DEFINE_GPU_SPECS);

#undef DEFINE_GPU_SPECS
#undef DEFINE_GPU_SPECS_INDEX

}  // namespace tensorflow

#endif  // GOOGLE_CUDA || TENSORFLOW_USE_ROCM
