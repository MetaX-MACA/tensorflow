// Copyright (c) 2026 MetaX Integrated Circuits (Shanghai) Co., Ltd. All rights reserved.

#define EIGEN_USE_THREADS

#include "tensorflow/core/kernels/flash_attn.h"
#include "tensorflow/core/kernels/flash_attn_utils.h"

#include <algorithm>
#include <numeric>
#include <vector>

#include "third_party/eigen3/unsupported/Eigen/CXX11/Tensor"
#include "tensorflow/core/framework/op_kernel.h"
#include "tensorflow/core/framework/register_types.h"
#include "tensorflow/core/framework/tensor.h"
#include "tensorflow/core/framework/tensor_shape.h"
#include "tensorflow/core/framework/types.h"
#include "tensorflow/core/util/work_sharder.h"
#include "tensorflow/core/platform/env.h"
#include "tensorflow/core/framework/device_base.h"

namespace tensorflow {

typedef Eigen::ThreadPoolDevice CPUDevice;
typedef Eigen::GpuDevice GPUDevice;

template <typename Device, typename T>
class FlashAttn : public OpKernel {
 public:
  explicit FlashAttn(OpKernelConstruction* context) : OpKernel(context) {
    auto status = context->GetAttr("return_softmax", &return_softmax_);
    if (!status.ok()) {
      return_softmax_ = false;
    }
    status = context->GetAttr("is_test", &is_test_);
    if (!status.ok()) {
      is_test_ = false;
    }
    status = context->GetAttr("rng_name", &rng_name_);
    if (!status.ok()) {
      rng_name_ = "";
    }
  }

  void Compute(OpKernelContext* context) override {
    OP_REQUIRES(context, num_inputs() >= 5,
                errors::InvalidArgument("FlashAttn requires at least 5 inputs"));
    const auto& q = context->input(0);
    const auto& k = context->input(1);
    const auto& v = context->input(2);
    const auto& cu_seqlens_q = context->input(3);
    const auto& cu_seqlens_k = context->input(4);
    const auto& max_seqlen_q_in = context->input(5);
    const auto& max_seqlen_k_in = context->input(6);
    const auto& fixed_seed_offset = context->input(7);
    const auto& attn_mask = context->input(8);
    const auto& dropout_in = context->input(9);
    const auto& causal_in = context->input(10);

    int64_t max_seqlen_q = max_seqlen_q_in.scalar<int64_t>()();
    int64_t max_seqlen_k = max_seqlen_k_in.scalar<int64_t>()();
    float dropout = dropout_in.scalar<float>()();
    bool causal = causal_in.scalar<bool>()();
    bool return_softmax = return_softmax_;
    bool is_test = is_test_;
    std::string rng_name = rng_name_;

    const TensorShape& shape = q.shape();
    OP_REQUIRES(context, shape.dims() == 3,
                errors::InvalidArgument("flash_attn_raw receive input with dim "
                                   "[total_seq_len, num_heads, head_dim]"));
                      
    const int64_t batch_size = cu_seqlens_q.NumElements() - 1;
    const int64_t num_heads = shape.dim_size(1);
    const int64_t head_size = shape.dim_size(2);
    const int64_t head_size_og = shape.dim_size(2);//out->dims()[2]
    const int64_t num_heads_k = k.shape().dim_size(1);
    const int64_t total_q = shape.dim_size(0);
    const int64_t total_k = k.shape().dim_size(0);
    
    Tensor* out;
    Tensor* softmax;
    Tensor* softmax_lse;
    Tensor* seed_offset;

    OP_REQUIRES(context, cu_seqlens_q.dtype() == DT_INT32,
            errors::InvalidArgument("cu_seqlens_q must be int32"));
    OP_REQUIRES(context, cu_seqlens_k.dtype() == DT_INT32,
            errors::InvalidArgument("cu_seqlens_k must be int32"));

    auto round_multiple = [](int x, int m) { return (x + m - 1) / m * m; };
    int seqlen_q_rounded = round_multiple(max_seqlen_q, 128);
    TensorShape softmax_lse_shape({batch_size, num_heads, seqlen_q_rounded});
    TensorShape seed_offset_shape({2});
    OP_REQUIRES_OK(context, context->allocate_output(0, shape, &out));
    OP_REQUIRES_OK(context, context->allocate_output(1, softmax_lse_shape, &softmax_lse));
    OP_REQUIRES_OK(context, context->allocate_output(2, seed_offset_shape, &seed_offset));

    FlashAttnParamsFwd<T> params = FlashAttnParamsFwd<T>(context,
                                                       attn_mask,
                                                       return_softmax,
                                                       *softmax,
                                                       q,
                                                       k,
                                                       v,
                                                       *out,
                                                       *softmax_lse,
                                                       is_test,
                                                       dropout,
                                                       causal,
                                                       fixed_seed_offset,
                                                       *seed_offset,
                                                       rng_name,
                                                       batch_size,
                                                       max_seqlen_q,
                                                       num_heads,
                                                       head_size,
                                                       max_seqlen_k,
                                                       num_heads_k);
    VLOG(10) << "FlashAttn fwd seed: " << params.seed_offset_data[0]
            << ", offset: " << params.seed_offset_data[1];
    auto flash_cu_seqlens_q = DenseTensorToMcFlashAttnTensor(cu_seqlens_q);
    auto flash_cu_seqlens_k = DenseTensorToMcFlashAttnTensor(cu_seqlens_k);
    auto flash_fixed_seed_offset = DenseTensorToMcFlashAttnTensor(fixed_seed_offset);

    Status s = functor::FlashAttnFunctor<Device, T>::Compute(context,
                                                              params.batch_size,
                                                              total_q,
                                                              params.num_heads,
                                                              total_k,
                                                              params.num_heads_k,
                                                              head_size_og,
                                                              params.q,
                                                              params.k,
                                                              params.v,
                                                              params.out,
                                                              flash_cu_seqlens_q,
                                                              flash_cu_seqlens_k,
                                                              nullptr,
                                                              params.alibi_slopes,
                                                              params.softmax_lse,
                                                              params.p,
                                                              // params.rng_state,
                                                              flash_fixed_seed_offset,
                                                              params.seqlen_q,
                                                              params.seqlen_k,
                                                              params.p_dropout,
                                                              params.softmax_scale,
                                                              params.is_causal,
                                                              params.window_size_left,
                                                              params.window_size_right);
    OP_REQUIRES_OK(context, s);
    release_tensor(flash_cu_seqlens_q);
    release_tensor(flash_cu_seqlens_k);
    release_tensor(flash_fixed_seed_offset);
  }
 private:
  bool return_softmax_;
  bool is_test_;
  std::string rng_name_;
};

template <typename Device, typename T>
class FlashAttnGrad : public OpKernel {
 public:
  explicit FlashAttnGrad(OpKernelConstruction* context) : OpKernel(context) {
    const char* env_value = std::getenv("MCDNN_USE_DETERMINISTIC_ALGO");
    if (env_value!="ON") {
      deterministic_ = false;
    }
    else{
      deterministic_ = true;
    }
  }

  void Compute(OpKernelContext* context) override {
    const auto& q = context->input(0);
    const auto& k = context->input(1);
    const auto& v = context->input(2);
    const auto& cu_seqlens_q = context->input(3);
    const auto& cu_seqlens_k = context->input(4);
    const auto& max_seqlen_q_in = context->input(5);
    const auto& max_seqlen_k_in = context->input(6);
    const auto& fixed_seed_offset = context->input(7);
    const auto& attn_mask = context->input(8);
    const auto& dropout_in = context->input(9);
    const auto& causal_in = context->input(10);

    int64_t max_seqlen_q = max_seqlen_q_in.scalar<int64_t>()();
    int64_t max_seqlen_k = max_seqlen_k_in.scalar<int64_t>()();
    float dropout = dropout_in.scalar<float>()();
    bool causal = causal_in.scalar<bool>()();

    const auto& out = context->input(11);
    const auto& softmax_lse = context->input(12);
    const auto& seed_offset = context->input(13);

    const auto& dout = context->input(14);

    Tensor* dq;
    Tensor* dk;
    Tensor* dv;

    OP_REQUIRES_OK(context, context->allocate_output(0, q.shape(), &dq));
    OP_REQUIRES_OK(context, context->allocate_output(1, k.shape(), &dk));
    OP_REQUIRES_OK(context, context->allocate_output(2, v.shape(), &dv));

    auto shape = q.shape();

    const int64_t batch_size = cu_seqlens_q.NumElements() - 1;
    const int64_t num_heads = shape.dim_size(1);
    const int64_t head_size_og = dout.shape().dim_size(2);
    const int64_t head_size = shape.dim_size(2);
    const int64_t num_heads_k = k.shape().dim_size(1);
    const int64_t total_q = shape.dim_size(0);
    const int64_t total_k = k.shape().dim_size(0);

    OP_REQUIRES(context, head_size_og == head_size,
                  errors::InvalidArgument(
                      "flash_attn_bwd receive input with head_size_og == head_size"));

    FlashAttnParamsBwd params = FlashAttnParamsBwd(context,
                                                 attn_mask,
                                                 dout,
                                                 q,
                                                 k,
                                                 v,
                                                 out,
                                                 softmax_lse,
                                                 seed_offset,
                                                 *dq,
                                                 *dk,
                                                 *dv,
                                                 dropout,
                                                 causal,
                                                 batch_size,
                                                 max_seqlen_q,
                                                 num_heads,
                                                 head_size,
                                                 max_seqlen_k,
                                                 num_heads_k);

    VLOG(10) << "FlashAttn bwd seed: " << params.seed_offset_data[0]
            << ", offset: " << params.seed_offset_data[1];

    auto flash_cu_seqlens_q = DenseTensorToMcFlashAttnTensor(cu_seqlens_q);
    auto flash_cu_seqlens_k = DenseTensorToMcFlashAttnTensor(cu_seqlens_k);
    const bool deterministic = deterministic_;

    Status s = functor::FlashAttnGradFunctor<Device, T>::Compute( context,
                                                                  params.batch_size,
                                                                  total_q,
                                                                  params.num_heads,
                                                                  total_k,
                                                                  params.num_heads_k,
                                                                  head_size_og,
                                                                  params.dout,
                                                                  params.q,
                                                                  params.k,
                                                                  params.v,
                                                                  params.out,
                                                                  params.softmax_d,
                                                                  params.softmax_lse,
                                                                  params.dq,
                                                                  params.dk,
                                                                  params.dv,
                                                                  params.dq_accum,
                                                                  flash_cu_seqlens_q,
                                                                  flash_cu_seqlens_k,
                                                                  params.alibi_slopes,
                                                                  params.rng_state,
                                                                  params.seqlen_q,
                                                                  params.seqlen_k,
                                                                  params.p_dropout,
                                                                  params.softmax_scale,
                                                                  params.is_causal,
                                                                  params.window_size_left,
                                                                  params.window_size_right,
                                                                  deterministic);
    OP_REQUIRES_OK(context, s);
    release_tensor(flash_cu_seqlens_q);
    release_tensor(flash_cu_seqlens_k);
  }
 private:
  bool deterministic_;
};

template <typename Device, typename T>
class FlashAttnFixed : public OpKernel {
 public:
  explicit FlashAttnFixed(OpKernelConstruction* context) : OpKernel(context) {
    auto status = context->GetAttr("return_softmax", &return_softmax_);
    if (!status.ok()) {
      return_softmax_ = false;
    }
    status = context->GetAttr("is_test", &is_test_);
    if (!status.ok()) {
      is_test_ = false;
    }
    status = context->GetAttr("rng_name", &rng_name_);
    if (!status.ok()) {
      rng_name_ = "";
    }
  }

  void Compute(OpKernelContext* context) override {
    OP_REQUIRES(context, num_inputs() >= 5,
                errors::InvalidArgument("FlashAttn requires at least 5 inputs"));
    const auto& q = context->input(0);
    const auto& k = context->input(1);
    const auto& v = context->input(2);
    const auto& fixed_seed_offset = context->input(3);
    const auto& attn_mask = context->input(4);
    const auto& dropout_in = context->input(5);
    const auto& causal_in = context->input(6);

    float dropout = dropout_in.scalar<float>()();
    bool causal = causal_in.scalar<bool>()();
    bool return_softmax = return_softmax_;
    bool is_test = is_test_;
    std::string rng_name = rng_name_;

    const TensorShape& shape = q.shape();
    OP_REQUIRES(context, shape.dims() == 4,
                errors::InvalidArgument("flash_attn receive input with dim "
                                        "[batch_size, seq_len, num_heads, head_dim]"));
                      
    const int64_t batch_size = shape.dim_size(0);
    const int64_t seqlen_q = shape.dim_size(1);
    const int64_t num_heads = shape.dim_size(2);
    const int64_t head_size = shape.dim_size(3);
    const int64_t seqlen_k = k.shape().dim_size(1);
    const int64_t num_heads_k = k.shape().dim_size(2);
    
    Tensor* out;
    Tensor* softmax;
    Tensor* softmax_lse;
    Tensor* seed_offset;

    auto round_multiple = [](int x, int m) { return (x + m - 1) / m * m; };
    int seqlen_q_rounded = round_multiple(seqlen_q, 128);
    TensorShape softmax_lse_shape({batch_size, num_heads, seqlen_q_rounded});
    TensorShape seed_offset_shape({2});
    OP_REQUIRES_OK(context, context->allocate_output(0, shape, &out));
    OP_REQUIRES_OK(context, context->allocate_output(1, softmax_lse_shape, &softmax_lse));
    OP_REQUIRES_OK(context, context->allocate_output(2, seed_offset_shape, &seed_offset));

    FlashAttnParamsFwd<T> params = FlashAttnParamsFwd<T>(context,
                                                       attn_mask,
                                                       return_softmax,
                                                       *softmax,
                                                       q,
                                                       k,
                                                       v,
                                                       *out,
                                                       *softmax_lse,
                                                       is_test,
                                                       dropout,
                                                       causal,
                                                       fixed_seed_offset,
                                                       *seed_offset,
                                                       rng_name,
                                                       batch_size,
                                                       seqlen_q,
                                                       num_heads,
                                                       head_size,
                                                       seqlen_k,
                                                       num_heads_k);
    VLOG(10) << "[FlashAttn Forward] q.shape=[" << q.dims() << "], k.shape=["
           << k.dims() << "], v.shape=[" << v.dims() << "]";
    VLOG(10) << "[FlashAttn Forward] dropout=" << dropout
            << ", seed=" << params.seed_offset_data[0]
            << ", offset=" << params.seed_offset_data[1];
    VLOG(10) << "[FlashAttn Forward] softmax_scale=" << params.softmax_scale;
    VLOG(10) << "[FlashAttn Forward] attn_mask.shape=["
            << attn_mask.shape() << "]";
    
    auto flash_fixed_seed_offset = DenseTensorToMcFlashAttnTensor(fixed_seed_offset);

    Status s = functor::FlashAttnFixedFunctor<Device, T>::Compute(context,
                                                              params.batch_size,
                                                              params.seqlen_q,
                                                              params.num_heads,
                                                              params.seqlen_k,
                                                              params.num_heads_k,
                                                              params.head_size,
                                                              params.q,
                                                              params.k,
                                                              params.v,
                                                              params.out,
                                                              params.alibi_slopes,
                                                              params.attn_mask,
                                                              params.softmax_lse,
                                                              params.p,
                                                              // params.rng_state,
                                                              flash_fixed_seed_offset,
                                                              params.p_dropout,
                                                              params.softmax_scale,
                                                              params.is_causal,
                                                              params.window_size_left,
                                                              params.window_size_right);
    OP_REQUIRES_OK(context, s);
    release_tensor(flash_fixed_seed_offset);
  }
 private:
  bool return_softmax_;
  bool is_test_;
  std::string rng_name_;
};

template <typename Device, typename T>
class FlashAttnFixedGrad : public OpKernel {
 public:
  explicit FlashAttnFixedGrad(OpKernelConstruction* context) : OpKernel(context) {
    const char* env_value = std::getenv("MCDNN_USE_DETERMINISTIC_ALGO");
    if (env_value!="ON") {
      deterministic_ = false;
    }
    else{
      deterministic_ = true;
    }
  }

  void Compute(OpKernelContext* context) override {
    const auto& q = context->input(0);
    const auto& k = context->input(1);
    const auto& v = context->input(2);
    const auto& fixed_seed_offset = context->input(3);
    const auto& attn_mask = context->input(4);
    const auto& dropout_in = context->input(5);
    const auto& causal_in = context->input(6);

    float dropout = dropout_in.scalar<float>()();
    bool causal = causal_in.scalar<bool>()();

    const auto& out = context->input(7);
    const auto& softmax_lse = context->input(8);
    const auto& seed_offset = context->input(9);

    const auto& dout = context->input(10);

    Tensor* dq;
    Tensor* dk;
    Tensor* dv;

    OP_REQUIRES_OK(context, context->allocate_output(0, q.shape(), &dq));
    OP_REQUIRES_OK(context, context->allocate_output(1, k.shape(), &dk));
    OP_REQUIRES_OK(context, context->allocate_output(2, v.shape(), &dv));

    auto shape = q.shape();

    const int64_t batch_size = shape.dim_size(0);
    const int64_t seqlen_q = shape.dim_size(1);
    const int64_t num_heads = shape.dim_size(2);
    const int64_t head_size = shape.dim_size(3);
    const int64_t seqlen_k = k.shape().dim_size(1);
    const int64_t num_heads_k = k.shape().dim_size(2);
    const int64_t head_size_og = dout.shape().dim_size(3);

    OP_REQUIRES(context, head_size_og == head_size,
                  errors::InvalidArgument(
                      "flash_attn_bwd receive input with head_size_og == head_size"));

    FlashAttnParamsBwd params = FlashAttnParamsBwd(context,
                                                 attn_mask,
                                                 dout,
                                                 q,
                                                 k,
                                                 v,
                                                 out,
                                                 softmax_lse,
                                                 seed_offset,
                                                 *dq,
                                                 *dk,
                                                 *dv,
                                                 dropout,
                                                 causal,
                                                 batch_size,
                                                 seqlen_q,
                                                 num_heads,
                                                 head_size,
                                                 seqlen_k,
                                                 num_heads_k);

    const bool deterministic = deterministic_;

    Status s = functor::FlashAttnFixedGradFunctor<Device, T>::Compute( context,
                                                                  params.batch_size,
                                                                  params.seqlen_q,
                                                                  params.num_heads,
                                                                  params.seqlen_k,
                                                                  params.num_heads_k,
                                                                  params.head_size,
                                                                  params.dout,
                                                                  params.q,
                                                                  params.k,
                                                                  params.v,
                                                                  params.out,
                                                                  params.softmax_d,
                                                                  params.softmax_lse,
                                                                  params.dq,
                                                                  params.dk,
                                                                  params.dv,
                                                                  params.dq_accum,
                                                                  params.alibi_slopes,
                                                                  params.attn_mask,
                                                                  params.rng_state,
                                                                  params.p_dropout,
                                                                  params.softmax_scale,
                                                                  params.is_causal,
                                                                  params.window_size_left,
                                                                  params.window_size_right,
                                                                  deterministic);
    OP_REQUIRES_OK(context, s);
  }
 private:
  bool deterministic_;
};

#if GOOGLE_CUDA || TENSORFLOW_USE_ROCM

namespace functor {
#define DECLARE_GPU_SPEC_WITH_INDEX(T)                                   \
  template <>                                                                  \
  Status FlashAttnFunctor<GPUDevice, T>::Compute(                             \
      OpKernelContext* context, int64_t batch_size, int64_t total_q, int64_t num_heads_q, int64_t total_k, \
      int64_t num_heads_k, int64_t head_size_og, const Tensor_t q, const Tensor_t k, const Tensor_t v, Tensor_t out,\
      const Tensor_t cu_seqlens_q, const Tensor_t cu_seqlens_k, const Tensor_t seqused_k, const Tensor_t alibi_slopes,\
      const Tensor_t softmax_lse, const Tensor_t p, const Tensor_t rng_state, int max_seqlen_q, const int max_seqlen_k,\
      const float p_dropout, const float softmax_scale, bool is_causal, int window_size_left, int window_size_right);\
  extern template struct functor::FlashAttnFunctor<GPUDevice, T>;

#define DECLARE_GPU_SPEC(T) DECLARE_GPU_SPEC_WITH_INDEX(T)

TF_CALL_GPU_NUMBER_TYPES(DECLARE_GPU_SPEC);
TF_CALL_INTEGRAL_TYPES(DECLARE_GPU_SPEC);

#undef DECLARE_GPU_SPEC
#undef DECLARE_GPU_SPEC_WITH_INDEX

#define DECLARE_GPU_SPEC_WITH_INDEX(T)                                   \
  template <>                                                                  \
  Status FlashAttnGradFunctor<GPUDevice, T>::Compute(                             \
      OpKernelContext* context, int64_t batch_size, int64_t total_q, int64_t num_heads_q,\
      int64_t total_k, int64_t num_heads_k, int64_t head_size_og, const Tensor_t dout,\
      const Tensor_t q, const Tensor_t k, const Tensor_t v, Tensor_t out, const Tensor_t softmax_d,\
      const Tensor_t softmax_lse, const Tensor_t dq, const Tensor_t dk, const Tensor_t dv,\
      const Tensor_t dq_accum, const Tensor_t cu_seqlens_q, const Tensor_t cu_seqlens_k,\
      const Tensor_t alibi_slopes, const Tensor_t rng_state, const int max_seqlen_q, \
      const int max_seqlen_k, const float p_dropout, const float softmax_scale, \
      const bool is_causal, int window_size_left, int window_size_right, const bool deterministic);\
  extern template struct functor::FlashAttnGradFunctor<GPUDevice, T>;

#define DECLARE_GPU_SPEC(T) DECLARE_GPU_SPEC_WITH_INDEX(T)

TF_CALL_GPU_NUMBER_TYPES(DECLARE_GPU_SPEC);
TF_CALL_INTEGRAL_TYPES(DECLARE_GPU_SPEC);

#undef DECLARE_GPU_SPEC
#undef DECLARE_GPU_SPEC_WITH_INDEX

#define DECLARE_GPU_SPEC_WITH_INDEX(T)                                   \
  template <>                                                                  \
  Status FlashAttnFixedFunctor<GPUDevice, T>::Compute(                             \
      OpKernelContext* context, int64_t batch_size, int64_t seqlen_q, int64_t num_heads_q, int64_t seqlen_k, \
      int64_t num_heads_k, int64_t head_size_og, const Tensor_t q, const Tensor_t k, const Tensor_t v, Tensor_t out,\
      const Tensor_t alibi_slopes, const Tensor_t attn_mask,\
      const Tensor_t softmax_lse, const Tensor_t p, const Tensor_t rng_state,\
      const float p_dropout, const float softmax_scale, bool is_causal, int window_size_left, int window_size_right);\
  extern template struct functor::FlashAttnFixedFunctor<GPUDevice, T>;

#define DECLARE_GPU_SPEC(T) DECLARE_GPU_SPEC_WITH_INDEX(T)

TF_CALL_GPU_NUMBER_TYPES(DECLARE_GPU_SPEC);
TF_CALL_INTEGRAL_TYPES(DECLARE_GPU_SPEC);

#undef DECLARE_GPU_SPEC
#undef DECLARE_GPU_SPEC_WITH_INDEX

#define DECLARE_GPU_SPEC_WITH_INDEX(T)                                   \
  template <>                                                                  \
  Status FlashAttnFixedGradFunctor<GPUDevice, T>::Compute(                             \
      OpKernelContext* context, int64_t batch_size, int64_t seqlen_q, int64_t num_heads_q,\
      int64_t seqlen_k, int64_t num_heads_k, int64_t head_size_og, const Tensor_t dout,\
      const Tensor_t q, const Tensor_t k, const Tensor_t v, Tensor_t out, const Tensor_t softmax_d,\
      const Tensor_t softmax_lse, const Tensor_t dq, const Tensor_t dk, const Tensor_t dv,\
      const Tensor_t dq_accum,\
      const Tensor_t alibi_slopes, const Tensor_t attn_mask, const Tensor_t rng_state, \
      const float p_dropout, const float softmax_scale, \
      const bool is_causal, int window_size_left, int window_size_right, const bool deterministic);\
  extern template struct functor::FlashAttnFixedGradFunctor<GPUDevice, T>;

#define DECLARE_GPU_SPEC(T) DECLARE_GPU_SPEC_WITH_INDEX(T)

TF_CALL_GPU_NUMBER_TYPES(DECLARE_GPU_SPEC);
TF_CALL_INTEGRAL_TYPES(DECLARE_GPU_SPEC);

#undef DECLARE_GPU_SPEC
#undef DECLARE_GPU_SPEC_WITH_INDEX

}  // namespace functor

#define REGISTER_FLASHATTN_KERNELS_WITH_INDEX(type)               \
  REGISTER_KERNEL_BUILDER(Name("FlashAttn")                                   \
                              .Device(DEVICE_GPU)                        \
                              .TypeConstraint<type>("T")\
                              .HostMemory("max_seqlen_q_in")\
                              .HostMemory("max_seqlen_k_in")\
                              .HostMemory("dropout_in")\
                              .HostMemory("causal_in")\
                              .HostMemory("seed_offset"),\
                          FlashAttn<GPUDevice, type>);

#define REGISTER_FLASHATTN_KERNELS(type) \
  REGISTER_FLASHATTN_KERNELS_WITH_INDEX(type)

TF_CALL_half(REGISTER_FLASHATTN_KERNELS);
TF_CALL_float(REGISTER_FLASHATTN_KERNELS);
TF_CALL_bfloat16(REGISTER_FLASHATTN_KERNELS);

#undef REGISTER_FLASHATTN_KERNELS
#undef REGISTER_FLASHATTN_KERNELS_WITH_INDEX

#define REGISTER_FLASHATTNGRAD_KERNELS_WITH_INDEX(type)               \
  REGISTER_KERNEL_BUILDER(Name("FlashAttnGrad")                                   \
                              .Device(DEVICE_GPU)                        \
                              .TypeConstraint<type>("T")                 \
                              .HostMemory("max_seqlen_q_in")\
                              .HostMemory("max_seqlen_k_in")\
                              .HostMemory("seed_offset")\
                              .HostMemory("dropout_in")\
                              .HostMemory("causal_in"),\
                          FlashAttnGrad<GPUDevice, type>);

#define REGISTER_FLASHATTNGRAD_KERNELS(type) \
  REGISTER_FLASHATTNGRAD_KERNELS_WITH_INDEX(type)

TF_CALL_half(REGISTER_FLASHATTNGRAD_KERNELS);
TF_CALL_float(REGISTER_FLASHATTNGRAD_KERNELS);
TF_CALL_bfloat16(REGISTER_FLASHATTNGRAD_KERNELS);

#undef REGISTER_FLASHATTNGRAD_KERNELS
#undef REGISTER_FLASHATTNGRAD_KERNELS_WITH_INDEX

#define REGISTER_FLASHATTN_KERNELS_WITH_INDEX(type)               \
  REGISTER_KERNEL_BUILDER(Name("FlashAttnFixed")                                   \
                              .Device(DEVICE_GPU)                        \
                              .TypeConstraint<type>("T")\
                              .HostMemory("dropout_in")\
                              .HostMemory("causal_in")\
                              .HostMemory("seed_offset"),\
                          FlashAttnFixed<GPUDevice, type>);

#define REGISTER_FLASHATTN_KERNELS(type) \
  REGISTER_FLASHATTN_KERNELS_WITH_INDEX(type)

TF_CALL_half(REGISTER_FLASHATTN_KERNELS);
TF_CALL_float(REGISTER_FLASHATTN_KERNELS);
TF_CALL_bfloat16(REGISTER_FLASHATTN_KERNELS);

#undef REGISTER_FLASHATTN_KERNELS
#undef REGISTER_FLASHATTN_KERNELS_WITH_INDEX

#define REGISTER_FLASHATTNGRAD_KERNELS_WITH_INDEX(type)               \
  REGISTER_KERNEL_BUILDER(Name("FlashAttnFixedGrad")                                   \
                              .Device(DEVICE_GPU)                        \
                              .TypeConstraint<type>("T")                 \
                              .HostMemory("seed_offset")\
                              .HostMemory("dropout_in")\
                              .HostMemory("causal_in"),\
                          FlashAttnFixedGrad<GPUDevice, type>);

#define REGISTER_FLASHATTNGRAD_KERNELS(type) \
  REGISTER_FLASHATTNGRAD_KERNELS_WITH_INDEX(type)

TF_CALL_half(REGISTER_FLASHATTNGRAD_KERNELS);
TF_CALL_float(REGISTER_FLASHATTNGRAD_KERNELS);
TF_CALL_bfloat16(REGISTER_FLASHATTNGRAD_KERNELS);

#undef REGISTER_FLASHATTNGRAD_KERNELS
#undef REGISTER_FLASHATTNGRAD_KERNELS_WITH_INDEX

#endif  // end GOOGLE_CUDA || TENSORFLOW_USE_ROCM

}  // end namespace tensorflow
