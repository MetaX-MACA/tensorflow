// Copyright (c) 2026 MetaX Integrated Circuits (Shanghai) Co., Ltd. All rights reserved.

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

#if GOOGLE_CUDA || TENSORFLOW_USE_ROCM

#define EIGEN_USE_GPU

#include <cmath>
#include <string>
#include <vector>

#include "third_party/eigen3/unsupported/Eigen/CXX11/Tensor"
#include "tensorflow/core/framework/op_kernel.h"
#include "tensorflow/core/framework/register_types.h"
#include "tensorflow/core/framework/tensor.h"
#include "tensorflow/core/framework/tensor_shape.h"
#include "tensorflow/core/platform/logging.h"
#include "tensorflow/core/platform/types.h"
#include "tensorflow/core/util/gpu_kernel_helper.h"
#include "tensorflow/core/kernels/flash_attn_utils.h"
#include "tensorflow/core/kernels/flash_attn.h"

namespace tensorflow {

typedef Eigen::GpuDevice GPUDevice;

namespace functor {

template <typename T>
struct FlashAttnFunctor<GPUDevice, T> {
  static EIGEN_ALWAYS_INLINE Status
  Compute(
        OpKernelContext* context, 
        int64_t batch_size,
        int64_t total_q,
        int64_t num_heads_q,
        int64_t total_k,
        int64_t num_heads_k,
        int64_t head_size_og,
        const Tensor_t q,                // total_q x num_heads x head_size, total_q := \sum_{i=0}^{b} s_i
        const Tensor_t k,         // total_k x num_heads_k x head_size, total_k := \sum_{i=0}^{b} s_i
        const Tensor_t v,         // total_k x num_heads_k x head_size, total_k := \sum_{i=0}^{b} s_i
        Tensor_t out,             // total_q x num_heads x head_size, total_q := \sum_{i=0}^{b} s_i
        const Tensor_t cu_seqlens_q,  // b+1
        const Tensor_t cu_seqlens_k,  // b+1
        const Tensor_t seqused_k,      // b. If given, only this many elements of each batch element's keys are used.
        const Tensor_t alibi_slopes, // num_heads or batch_size x num_heads
        const Tensor_t softmax_lse,   // batch_size x num_heads x seqlen_q
        const Tensor_t p, // [optional return]softmax batch_size x num_heads x seqlen_q_rounded x seqlen_k_rounded
        const Tensor_t rng_state, // [optional input] 2 x Int64
        int max_seqlen_q,
        const int max_seqlen_k,
        const float p_dropout,
        const float softmax_scale,
        // const bool zero_tensors, python set to false
        bool is_causal,
        int window_size_left,
        int window_size_right
        ){

      const auto& cu_stream = GetGpuStream(context);
      auto err = mha_varlen_fwd(batch_size, total_q, num_heads_q, total_k, num_heads_k, head_size_og,
                                q, k, v, out, cu_seqlens_q, cu_seqlens_k, seqused_k, alibi_slopes,
                                softmax_lse, p, rng_state, max_seqlen_q, max_seqlen_k, p_dropout,
                                softmax_scale, is_causal, window_size_left, window_size_right, cu_stream);
      if (err != MCFLASHATTN_STATUS_SUCCESS) {
        printf("error code: %d\n",err);
        return errors::Internal(
            "Could not launch FlashAttnKernel!!");
      } else {
        return OkStatus();
      }
  }
};

template <typename T>
struct FlashAttnFixedFunctor<GPUDevice, T> {
  static EIGEN_ALWAYS_INLINE Status
  Compute(
        OpKernelContext* context, 
        int64_t batch_size,
        int64_t seqlen_q,
        int64_t num_heads_q,
        int64_t seqlen_k,
        int64_t num_heads_k,
        int64_t head_size_og,
        const Tensor_t q,                // total_q x num_heads x head_size, total_q := \sum_{i=0}^{b} s_i
        const Tensor_t k,         // total_k x num_heads_k x head_size, total_k := \sum_{i=0}^{b} s_i
        const Tensor_t v,         // total_k x num_heads_k x head_size, total_k := \sum_{i=0}^{b} s_i
        Tensor_t out,             // total_q x num_heads x head_size, total_q := \sum_{i=0}^{b} s_i
        const Tensor_t alibi_slopes, // num_heads or batch_size x num_heads
        const Tensor_t attn_mask,
        const Tensor_t softmax_lse,   // batch_size x num_heads x seqlen_q
        const Tensor_t p, // [optional return]softmax batch_size x num_heads x seqlen_q_rounded x seqlen_k_rounded
        const Tensor_t rng_state, // [optional input] 2 x Int64
        const float p_dropout,
        const float softmax_scale,
        // const bool zero_tensors, python set to false
        bool is_causal,
        int window_size_left,
        int window_size_right
        ){

      const auto& cu_stream = GetGpuStream(context);
      auto err = mha_fwd(batch_size, seqlen_q, num_heads_q, seqlen_k, num_heads_k, head_size_og,
                          q, k, v, out, alibi_slopes, attn_mask, softmax_lse, p, rng_state, p_dropout,
                          softmax_scale, is_causal, window_size_left, window_size_right, cu_stream);
      if (err != MCFLASHATTN_STATUS_SUCCESS) {
        printf("error code: %d\n",err);
        return errors::Internal(
            "Could not launch FlashAttnFixedKernel!!");
      } else {
        return OkStatus();
      }
  }
};

template struct FlashAttnFunctor<GPUDevice, Eigen::half>;
template struct FlashAttnFunctor<GPUDevice, float>;
template struct FlashAttnFunctor<GPUDevice, Eigen::bfloat16>;

template struct FlashAttnFixedFunctor<GPUDevice, Eigen::half>;
template struct FlashAttnFixedFunctor<GPUDevice, float>;
template struct FlashAttnFixedFunctor<GPUDevice, Eigen::bfloat16>;

}  // namespace functor
}  // namespace tensorflow

#endif  // GOOGLE_CUDA || TENSORFLOW_USE_ROCM