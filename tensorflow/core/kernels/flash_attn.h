// Copyright (c) 2026 MetaX Integrated Circuits (Shanghai) Co., Ltd. All rights reserved.

#ifndef TENSORFLOW_CORE_KERNELS_FLASH_ATTN_OP_H_
#define TENSORFLOW_CORE_KERNELS_FLASH_ATTN_OP_H_

#include "third_party/eigen3/unsupported/Eigen/CXX11/Tensor"
#include "tensorflow/core/framework/op_kernel.h"
#include "tensorflow/core/framework/tensor_types.h"
#include "tensorflow/core/framework/types.h"
#include "tensorflow/core/lib/core/errors.h"
#include "tensorflow/core/kernels/flash_attn_utils.h"

namespace tensorflow {

namespace functor {

template <typename Device, typename T>
struct FlashAttnFunctor {
  static Status Compute(OpKernelContext* context, int64_t batch_size, int64_t total_q, int64_t num_heads_q,
                        int64_t total_k, int64_t num_heads_k, int64_t head_size_og, const Tensor_t q, 
                        const Tensor_t k, const Tensor_t v, Tensor_t out, const Tensor_t cu_seqlens_q,
                        const Tensor_t cu_seqlens_k, const Tensor_t seqused_k, const Tensor_t alibi_slopes,
                        const Tensor_t softmax_lse, const Tensor_t p, const Tensor_t rng_state,
                        int max_seqlen_q, int max_seqlen_k, float p_dropout,
                        float softmax_scale, bool is_causal, int window_size_left, int window_size_right);
};

template <typename Device, typename T>
struct FlashAttnGradFunctor {
  static Status Compute(OpKernelContext* context, int64_t batch_size, int64_t total_q, int64_t num_heads_q,
                        int64_t total_k, int64_t num_heads_k, int64_t head_size_og, const Tensor_t dout,
                        const Tensor_t q, const Tensor_t k, const Tensor_t v, Tensor_t out, const Tensor_t softmax_d,
                        const Tensor_t softmax_lse, const Tensor_t dq, const Tensor_t dk, const Tensor_t dv,
                        const Tensor_t dq_accum, const Tensor_t cu_seqlens_q, const Tensor_t cu_seqlens_k,
                        const Tensor_t alibi_slopes, const Tensor_t rng_state, const int max_seqlen_q,          
                        const int max_seqlen_k, const float p_dropout, const float softmax_scale, 
                        const bool is_causal, int window_size_left, int window_size_right, const bool deterministic);
};

template <typename Device, typename T>
struct FlashAttnFixedFunctor {
  static Status Compute(OpKernelContext* context, int64_t batch_size, int64_t seqlen_q, int64_t num_heads_q,
                        int64_t seqlen_k, int64_t num_heads_k, int64_t head_size_og, const Tensor_t q, const Tensor_t k,
                        const Tensor_t v, Tensor_t out, const Tensor_t alibi_slopes, const Tensor_t attn_mask,
                        const Tensor_t softmax_lse, const Tensor_t p, const Tensor_t rng_state, const float p_dropout,
                        const float softmax_scale, bool is_causal, int window_size_left, int window_size_right);
};

template <typename Device, typename T>
struct FlashAttnFixedGradFunctor {
  static Status Compute(OpKernelContext* context, int64_t batch_size, int64_t seqlen_q, int64_t num_heads_q,
                        int64_t seqlen_k, int64_t num_heads_k, int64_t head_size_og, const Tensor_t dout,
                        const Tensor_t q, const Tensor_t k, const Tensor_t v, Tensor_t out, const Tensor_t softmax_d,
                        const Tensor_t softmax_lse, const Tensor_t dq, const Tensor_t dk, const Tensor_t dv,
                        const Tensor_t dq_accum, const Tensor_t alibi_slopes, const Tensor_t attn_mask,
                        const Tensor_t rng_state, const float p_dropout, const float softmax_scale, 
                        const bool is_causal, int window_size_left, int window_size_right, const bool deterministic);
};

}  // end namespace functor

}  // end namespace tensorflow

#endif  // TENSORFLOW_CORE_KERNELS_FLASH_ATTN_OP_H_