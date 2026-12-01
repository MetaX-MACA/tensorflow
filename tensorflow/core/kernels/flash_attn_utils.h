// Copyright (c) 2026 MetaX Integrated Circuits (Shanghai) Co., Ltd. All rights reserved.

#pragma once
// clang-format off
// #include "third_party/gpus/maca/include/flash_attn.h"
#include "maca/include/flash_attn/flash_attn.h"
#include "third_party/eigen3/unsupported/Eigen/CXX11/Tensor"
#include "tensorflow/core/framework/op_kernel.h"
#include "tensorflow/core/framework/register_types.h"
#include "tensorflow/core/framework/tensor.h"
#include "tensorflow/core/framework/tensor_shape.h"
#include "tensorflow/core/framework/types.h"
#include "tensorflow/core/lib/random/philox_random.h"
// #include "tensorflow/core/util/random_generator.h"

static std::pair<uint64_t, uint64_t> GenerateRNGState(
    tensorflow::OpKernelContext* ctx,
    // const absl::optional<tensorflow::Tensor>& fixed_seed_offset,
    const tensorflow::Tensor& fixed_seed_offset,
    const std::string& rng_name,
    const int64_t batch_size,
    const int64_t num_heads) {
  // 如果提供了固定的种子和偏移量，直接从中获取
  // if (fixed_seed_offset.has_value()) {
  if (true) {
    // const tensorflow::Tensor& seed_offset_tensor = fixed_seed_offset.value();
    // 检查 tensor 形状和类型是否正确
    // DCHECK_EQ(seed_offset_tensor.dims(), 1);
    // DCHECK_EQ(seed_offset_tensor.dim_size(0), 2);
    // DCHECK_EQ(seed_offset_tensor.dtype(), tensorflow::DT_INT64);
    
    const int64_t* data = fixed_seed_offset.flat<int64_t>().data();
    uint64_t seed = static_cast<uint64_t>(data[0]);
    uint64_t offset = static_cast<uint64_t>(data[1]);
    return std::make_pair(seed, offset);
  } else {
    // 计算需要增加的偏移量
    uint64_t inc = static_cast<uint64_t>(batch_size * num_heads * 32);
    
    // 获取随机数生成器
    // RandomGenerator* gen;
    // if (!rng_name.empty()) {
    //   根据名称获取指定的生成器
    //   gen = GetGeneratorByName(rng_name);
    // } else {
    //   使用上下文默认的生成器
    //   gen = ctx->random_generator();
    // }
    
    // 获取当前状态并增加偏移量
    tensorflow::random::PhiloxRandom rng = tensorflow::random::PhiloxRandom();
    tensorflow::random::PhiloxRandom::Key current_key = rng.key();
    tensorflow::random::PhiloxRandom::ResultType current_counter = rng.counter();
    uint64_t seed = static_cast<uint64_t>(current_key[0]) + ((static_cast<uint64_t>(current_key[1])) << 32);
    uint64_t offset = static_cast<uint64_t>(current_counter[2]) + ((static_cast<uint64_t>(current_counter[3])) << 32);
    
    // 增加偏移量
    rng.Skip(inc);

    return std::make_pair(seed, offset);
  }
}

// static std::pair<uint64_t, uint64_t> GenerateRNGState(
//     OpKernelContext* ctx,
//     const absl::optional<Tensor>& fixed_seed_offset,
//     const std::string& rng_name,
//     const int64_t batch_size,
//     const int64_t num_heads) {
//   if (fixed_seed_offset.has_value()) {
//     const auto& tensor = fixed_seed_offset.value();
//     const int64_t* fixed_seed_offset_data = tensor.flat<int64>().data();
//     uint64_t seed = static_cast<uint64_t>(fixed_seed_offset_data[0]);
//     uint64_t offset = static_cast<uint64_t>(fixed_seed_offset_data[1]);
//     return std::make_pair(seed, offset);
//   } else {
//     uint64_t inc = batch_size * num_heads * 32;
//     if (!rng_name.empty()) {
//       // 获取TF的RNG资源（假设通过资源管理器管理命名RNG）
//       auto* rng_resource = ctx->resource_manager()->Lookup<tf::random::GeneratorResource>(
//           "GeneratorResource", rng_name);
//       if (rng_resource == nullptr) {
//         ctx->CtxFailureWithWarning(tensorflow::errors::InvalidArgument(
//             "RNG resource with name ", rng_name, " not found."));
//         return std::make_pair(0, 0);
//       }
//       auto generator = rng_resource->generator();
//       auto state = generator.state();
//       generator.skip(inc); // 跳过指定数量的随机数
//       return std::make_pair(state.key(), state.result());
//     } else {
//       // 使用OpKernelContext中的默认RNG
//       auto* generator = ctx->random_generator();
//       if (generator == nullptr) {
//         ctx->CtxFailureWithWarning(tensorflow::errors::Internal(
//             "OpKernelContext does not have a random generator."));
//         return std::make_pair(0, 0);
//       }
//       auto state = generator->state();
//       generator->skip(inc);
//       return std::make_pair(state.key(), state.result());
//     }
//   }
// }

template <typename T>
mcflashattnDataType_t McFlashAttnTypeTraits(T& _tensor) {  // NOLINT
  tensorflow::DataType dtype = _tensor.dtype();
  switch (dtype) {
    case tensorflow::DT_HALF:
      return MCFLASHATTN_DATATYPE_FP16;
    case tensorflow::DT_BFLOAT16:
      return MCFLASHATTN_DATATYPE_BF16;
    case tensorflow::DT_INT8:
      return MCFLASHATTN_DATATYPE_INT8;
    case tensorflow::DT_INT32:
      return MCFLASHATTN_DATATYPE_INT32;
    case tensorflow::DT_INT64:
      return MCFLASHATTN_DATATYPE_INT64;
    case tensorflow::DT_FLOAT:
      return MCFLASHATTN_DATATYPE_FP32;
    case tensorflow::DT_DOUBLE:
      return MCFLASHATTN_DATATYPE_FP64;
    default:
      return MCFLASHATTN_DATATYPE_NONE;
  }
}

template <typename T>
Tensor_t DenseTensorToMcFlashAttnTensor(T& tensor) {
  if (!tensor.IsAligned()) {
    TF_CHECK_OK(tensorflow::errors::InvalidArgument("McFlashAttnTensor must be contiguous"));
  }

  const tensorflow::TensorShape& shape = tensor.shape();
  const int dim_num = shape.dims();
  void* data_ptr = tensor.data();  // 获取数据指针

  if (data_ptr == nullptr) {
    TF_CHECK_OK(tensorflow::errors::InvalidArgument("McFlashAttnTensor must not be nullptr"));
  }

  mcflashattnDataType_t dtype = McFlashAttnTypeTraits(tensor);

  switch (dim_num) {
    case 1:
      return make_contiguous_tensor1d(
          data_ptr, dtype, shape.dim_size(0));
    case 2:
      return make_contiguous_tensor2d(
          data_ptr, dtype, shape.dim_size(0), shape.dim_size(1));
    case 3:
      return make_contiguous_tensor3d(
          data_ptr, dtype, shape.dim_size(0), shape.dim_size(1), shape.dim_size(2));
    case 4:
      return make_contiguous_tensor4d(
          data_ptr, dtype, 
          shape.dim_size(0), shape.dim_size(1), 
          shape.dim_size(2), shape.dim_size(3));
    default:
      TF_CHECK_OK(tensorflow::errors::InvalidArgument(
          "McFlashAttnTensors must have dimensions between 1 and 4"));
      return nullptr;
  }
}

struct FlashAttnParamsBaseKVCache {
  int64_t num_heads;
  int64_t head_size;
  int64_t batch_size;
  int64_t seqlen_q;

  Tensor_t q;
  Tensor_t k = nullptr;
  Tensor_t v = nullptr;
  Tensor_t out;
  Tensor_t alibi_slopes =
      nullptr;  // alibi now use atten_mask rather than alibi_slops

  float p_dropout;
  float softmax_scale;
  bool is_causal;
  int window_size_left = -1;  // do not support
  int window_size_right = -1;
  // cudaStream_t stream;
  mcflashattnExtendParameter_t extend_parameter = nullptr;

  int64_t* seed_offset_data;
  FlashAttnParamsBaseKVCache(tensorflow::OpKernelContext* ctx,
                             const tensorflow::Tensor& _q,
                             const tensorflow::Tensor* _k,
                             const tensorflow::Tensor* _v,
                             const tensorflow::Tensor& _out,
                             const bool _is_test,
                             const float _p_dropout,
                             const bool _is_causal,
                             int64_t _batch_size,
                             int64_t _seqlen_q,
                             int64_t _num_heads,
                             int64_t _head_size)
      : is_causal(_is_causal),
        // stream(GetGpuStream(ctx)),
        batch_size(_batch_size),
        seqlen_q(_seqlen_q),
        num_heads(_num_heads),
        head_size(_head_size) {
    softmax_scale = 1.0f / std::sqrt(head_size);
    p_dropout = _is_test ? 0.0f : _p_dropout;
    printf("%s %d\n", __FILE__, __LINE__);
    q = DenseTensorToMcFlashAttnTensor(_q);
    printf("%s %d\n", __FILE__, __LINE__);
    if (_k) k = DenseTensorToMcFlashAttnTensor(*_k);
    if (_v) v = DenseTensorToMcFlashAttnTensor(*_v);
    printf("%s %d\n", __FILE__, __LINE__);
    out = DenseTensorToMcFlashAttnTensor(_out);
    printf("%s %d\n", __FILE__, __LINE__);
  }
  ~FlashAttnParamsBaseKVCache() {
    release_tensor(
        q);  // won't release tensor memory, only release info of tensor_t
    if (k) release_tensor(k);
    if (v) release_tensor(v);
    release_tensor(out);
    release_tensor(alibi_slopes);
    // phi::dynload::release_extend_para(extend_parameter);
  }
};

struct FlashAttnParamsBase {
  int64_t num_heads;
  int64_t num_heads_k;
  int64_t head_size;
  int64_t batch_size;
  int64_t seqlen_q;
  int64_t seqlen_k;

  Tensor_t q;
  Tensor_t k;
  Tensor_t v;
  Tensor_t out;
  Tensor_t alibi_slopes =
      nullptr;  // alibi now use atten_mask rather than alibi_slops

  float p_dropout;
  float softmax_scale;
  bool is_causal;
  int window_size_left = -1;  // do not support
  int window_size_right = -1;
  // cudaStream_t stream;
  mcflashattnExtendParameter_t extend_parameter = nullptr;

  int64_t* seed_offset_data;
  FlashAttnParamsBase(tensorflow::OpKernelContext* ctx,
                      const tensorflow::Tensor& _q,
                      const tensorflow::Tensor& _k,
                      const tensorflow::Tensor& _v,
                      const tensorflow::Tensor& _out,
                      const bool _is_test,
                      const float _p_dropout,
                      const bool _is_causal,
                      int64_t _batch_size,
                      int64_t _seqlen_q,
                      int64_t _num_heads,
                      int64_t _head_size,
                      int64_t _seqlen_k,
                      int64_t _num_heads_k)
      : is_causal(_is_causal),
        // stream(GetGpuStream(ctx)),
        batch_size(_batch_size),
        seqlen_q(_seqlen_q),
        num_heads(_num_heads),
        head_size(_head_size),
        seqlen_k(_seqlen_k),
        num_heads_k(_num_heads_k) {
    softmax_scale = 1.0f / std::sqrt(head_size);
    p_dropout = _is_test ? 0.0f : _p_dropout;
    q = DenseTensorToMcFlashAttnTensor(_q);
    k = DenseTensorToMcFlashAttnTensor(_k);
    v = DenseTensorToMcFlashAttnTensor(_v);
    out = DenseTensorToMcFlashAttnTensor(_out);
  }
  ~FlashAttnParamsBase() {
    release_tensor(
        q);  // won't release tensor memory, only release info of tensor_t
    release_tensor(k);
    release_tensor(v);
    release_tensor(out);
    release_tensor(alibi_slopes);
    // phi::dynload::release_extend_para(extend_parameter);
  }
};

template <typename T>
struct FlashAttnParamsFwd : public FlashAttnParamsBase {
  Tensor_t attn_mask;
  Tensor_t p;  // return softmax
  // Tensor_t rng_state;
  Tensor_t softmax_lse;

  FlashAttnParamsFwd(tensorflow::OpKernelContext* ctx,
                     const absl::optional<tensorflow::Tensor>& _attn_mask,
                     bool _return_softmax,
                     tensorflow::Tensor& _softmax,  // NOLINT
                     const tensorflow::Tensor& _q,
                     const tensorflow::Tensor& _k,
                     const tensorflow::Tensor& _v,
                     tensorflow::Tensor& _out,          // NOLINT
                     tensorflow::Tensor& _softmax_lse,  // NOLINT
                     bool _is_test,
                     float _p_dropout,
                     bool _is_causal,
                    //  const absl::optional<tensorflow::Tensor>& _fixed_seed_offset,
                     const tensorflow::Tensor& _fixed_seed_offset,
                     tensorflow::Tensor& _seed_offset,  // NOLINT
                     const std::string& _rng_name,
                     int64_t _batch_size,
                     int64_t _seqlen_q,
                     int64_t _num_heads,
                     int64_t _head_size,
                     int64_t _seqlen_k,
                     int64_t _num_heads_k)
      : FlashAttnParamsBase(ctx,
                            _q,
                            _k,
                            _v,
                            _out,
                            _is_test,
                            _p_dropout,
                            _is_causal,
                            _batch_size,
                            _seqlen_q,
                            _num_heads,
                            _head_size,
                            _seqlen_k,
                            _num_heads_k) {
    if (_attn_mask.has_value()) {
      OP_REQUIRES(ctx, !_is_causal,
                  tensorflow::errors::InvalidArgument(
                      "When attn_mask is set, causal cannot be true."));

      OP_REQUIRES(ctx, _attn_mask->dtype() == _q.dtype(),
                  tensorflow::errors::InvalidArgument(
                      "attn_mask is expected to have the same data type as q."));
      attn_mask = DenseTensorToMcFlashAttnTensor(*_attn_mask);
    } else {
      attn_mask = nullptr;
    }
    auto round_multiple = [](int x, int m) { return (x + m - 1) / m * m; };
    int head_size_rounded = round_multiple(head_size, 32);
    int seqlen_q_rounded = round_multiple(seqlen_q, 128);
    int seqlen_k_rounded = round_multiple(seqlen_k, 128);

    softmax_lse = DenseTensorToMcFlashAttnTensor(_softmax_lse);
    if (_return_softmax) {
      OP_REQUIRES(ctx, _p_dropout > 0.0f,
                  tensorflow::errors::InvalidArgument(
                      "return_softmax is only supported when dropout > 0.0"));

      tensorflow::TensorShape softmax_shape({batch_size, num_heads, seqlen_q_rounded, seqlen_k_rounded});
      OP_REQUIRES_OK(ctx, ctx->allocate_temp(tensorflow::DataTypeToEnum<T>::value, softmax_shape, &_softmax));
      p = DenseTensorToMcFlashAttnTensor(_softmax);
    } else {
      p = nullptr;
    }

    // auto seed_offset_data = _seed_offset.template flat<int64_t>().data();
    // std::tie(seed_offset_data[0], seed_offset_data[1]) = GenerateRNGState(
    //     ctx, _fixed_seed_offset, _rng_name, batch_size, num_heads);
    // rng_state = make_contiguous_tensor1d(
    //     seed_offset_data, MCFLASHATTN_DATATYPE_INT64, 2);
  }

  ~FlashAttnParamsFwd() {
    release_tensor(attn_mask);
    release_tensor(p);  // return softmax
    // release_tensor(rng_state);
    release_tensor(softmax_lse);
  }
};

struct FlashAttnParamsBwd : public FlashAttnParamsBase {
  Tensor_t attn_mask;
  Tensor_t softmax_d;
  Tensor_t rng_state;
  Tensor_t dout;
  Tensor_t out;
  Tensor_t dq;
  Tensor_t dk;
  Tensor_t dv;
  Tensor_t dq_accum;
  Tensor_t softmax_lse;
  bool deterministic;
  FlashAttnParamsBwd(tensorflow::OpKernelContext* ctx,
                     const absl::optional<tensorflow::Tensor>& _attn_mask,
                     const tensorflow::Tensor& _dout,
                     const tensorflow::Tensor& _q,
                     const tensorflow::Tensor& _k,
                     const tensorflow::Tensor& _v,
                     const tensorflow::Tensor& _out,
                     const tensorflow::Tensor& _softmax_lse,
                     const tensorflow::Tensor& _seed_offset_data,
                     tensorflow::Tensor& _dq,  // NOLINT
                     tensorflow::Tensor& _dk,  // NOLINT
                     tensorflow::Tensor& _dv,  // NOLINT
                     float _p_dropout,
                     bool _is_causal,
                     int64_t _batch_size,
                     int64_t _seqlen_q,
                     int64_t _num_heads,
                     int64_t _head_size,
                     int64_t _seqlen_k,
                     int64_t _num_heads_k,
                     bool _deterministic = false)
      : FlashAttnParamsBase(ctx,
                            _q,
                            _k,
                            _v,
                            _out,
                            false,
                            _p_dropout,
                            _is_causal,
                            _batch_size,
                            _seqlen_q,
                            _num_heads,
                            _head_size,
                            _seqlen_k,
                            _num_heads_k) {
    if (_attn_mask.has_value()) {
      OP_REQUIRES(ctx, !_is_causal,
                  tensorflow::errors::InvalidArgument(
                      "When attn_mask is set, causal cannot be true."));

      OP_REQUIRES(ctx, _attn_mask->dtype() == _q.dtype(),
                  tensorflow::errors::InvalidArgument(
                      "attn_mask is expected to have the same data type as q."));
      attn_mask = DenseTensorToMcFlashAttnTensor(*_attn_mask);
    } else {
      attn_mask = nullptr;
    }
    dout = DenseTensorToMcFlashAttnTensor(_dout);
    dq = DenseTensorToMcFlashAttnTensor(_dq);
    dk = DenseTensorToMcFlashAttnTensor(_dk);
    dv = DenseTensorToMcFlashAttnTensor(_dv);
    out = DenseTensorToMcFlashAttnTensor(_out);
    softmax_lse = DenseTensorToMcFlashAttnTensor(_softmax_lse);
    rng_state = DenseTensorToMcFlashAttnTensor(_seed_offset_data);
    deterministic = _deterministic;
    auto round_multiple = [](int x, int m) { return (x + m - 1) / m * m; };
    int head_size_rounded = round_multiple(head_size, 32);
    int seqlen_q_rounded = round_multiple(seqlen_q, 128);
    int seqlen_k_rounded = round_multiple(seqlen_k, 128);

    tensorflow::TensorShape softmax_lse_shape({batch_size, num_heads, seqlen_q_rounded});
    OP_REQUIRES_OK(ctx, ctx->allocate_temp(tensorflow::DT_FLOAT, softmax_lse_shape, &_softmax_d));
    softmax_d = DenseTensorToMcFlashAttnTensor(_softmax_d);

    // an internal gradient of q, which will be further accumulated.
    tensorflow::TensorShape dq_accum_shape({batch_size, num_heads, seqlen_q_rounded, head_size_rounded});
    OP_REQUIRES_OK(ctx, ctx->allocate_temp(tensorflow::DT_FLOAT, dq_accum_shape, &_dq_accum));
    dq_accum = DenseTensorToMcFlashAttnTensor(_dq_accum);
  }

  ~FlashAttnParamsBwd() {
    release_tensor(attn_mask);
    release_tensor(softmax_d);
    release_tensor(rng_state);
    release_tensor(dout);
    release_tensor(out);
    release_tensor(dq);
    release_tensor(dk);
    release_tensor(dv);
    release_tensor(dq_accum);
    release_tensor(softmax_lse);
  }

 private:
  tensorflow::Tensor _softmax_d;
  tensorflow::Tensor _dq_accum;
};

template <typename T>
struct FlashAttnParamsFwdKVCache : public FlashAttnParamsBaseKVCache {
  Tensor_t softmax_lse;
  Tensor_t k_cache;
  Tensor_t v_cache;
  Tensor_t seqlens_k;
  Tensor_t rotary_cos = nullptr;
  Tensor_t rotary_sin = nullptr;
  Tensor_t cache_batch_idx = nullptr;
  Tensor_t block_table = nullptr;
  Tensor_t softmax_lse_accum = nullptr;
  Tensor_t out_accum = nullptr;
  bool is_rotary_interleaved;
  int num_splits = 1;

  FlashAttnParamsFwdKVCache(tensorflow::OpKernelContext* ctx,
                            bool _return_softmax,
                            const tensorflow::Tensor& _q,
                            const tensorflow::Tensor& _k_cache,
                            const tensorflow::Tensor& _v_cache,
                            const tensorflow::Tensor* _k,
                            const tensorflow::Tensor* _v,
                            const tensorflow::Tensor& _seqlens_k,
                            const tensorflow::Tensor* _rotary_cos,
                            const tensorflow::Tensor* _rotary_sin,
                            const tensorflow::Tensor* _cache_batch_idx,
                            const tensorflow::Tensor* _block_table,
                            tensorflow::Tensor& _out,          // NOLINT
                            tensorflow::Tensor& _softmax_lse,  // NOLINT
                            bool _is_causal,
                            bool _is_rotary_interleaved,
                            int64_t _num_splits,
                            int64_t _batch_size,
                            int64_t _seqlen_q,
                            int64_t _num_heads,
                            int64_t _head_size,
                            float _p_dropout)
      : FlashAttnParamsBaseKVCache(ctx,
                                   _q,
                                   _k,
                                   _v,
                                   _out,
                                   0,
                                   _p_dropout,
                                   _is_causal,
                                   _batch_size,
                                   _seqlen_q,
                                   _num_heads,
                                   _head_size) {
    k_cache = DenseTensorToMcFlashAttnTensor(_k_cache);
    v_cache = DenseTensorToMcFlashAttnTensor(_v_cache);
    seqlens_k = DenseTensorToMcFlashAttnTensor(_seqlens_k);

    if (_rotary_cos) rotary_cos = DenseTensorToMcFlashAttnTensor(*_rotary_cos);
    if (_rotary_sin) rotary_sin = DenseTensorToMcFlashAttnTensor(*_rotary_sin);
    if (_cache_batch_idx)
      cache_batch_idx = DenseTensorToMcFlashAttnTensor(*_cache_batch_idx);
    if (_block_table)
      block_table = DenseTensorToMcFlashAttnTensor(*_block_table);

    is_rotary_interleaved = _is_rotary_interleaved;

    auto round_multiple = [](int x, int m) { return (x + m - 1) / m * m; };
    int head_size_rounded = round_multiple(head_size, 32);
    int seqlen_q_rounded = round_multiple(seqlen_q, 128);

    tensorflow::TensorShape softmax_lse_shape({batch_size, num_heads, seqlen_q_rounded});
    OP_REQUIRES_OK(ctx, ctx->allocate_temp(tensorflow::DT_FLOAT, softmax_lse_shape, &_softmax_lse));
    softmax_lse = DenseTensorToMcFlashAttnTensor(_softmax_lse);
  }

  ~FlashAttnParamsFwdKVCache() {
    release_tensor(softmax_lse);
    release_tensor(k_cache);
    release_tensor(v_cache);
    if (rotary_cos) release_tensor(rotary_cos);
    if (rotary_sin) release_tensor(rotary_sin);
    if (cache_batch_idx) release_tensor(cache_batch_idx);
    if (block_table) release_tensor(block_table);
  }
};

static void CheckFlashAttnStatus(const mcflashattnStatus_t status) {
  if (status != MCFLASHATTN_STATUS_SUCCESS) {
    LOG(FATAL) << "Error in McFlashAttn, error code is " << status;
  }
}

static void RaiseNotSupportedError() {
  LOG(FATAL) << "FlashAttention is unsupported, please check "
                "the GPU compability and MACA Version.";
}

