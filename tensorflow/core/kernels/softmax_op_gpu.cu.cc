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
#define SHARED_SIZE 4096

#define EIGEN_USE_GPU

#include "third_party/eigen3/unsupported/Eigen/CXX11/Tensor"
#include "tensorflow/core/framework/op_kernel.h"
#include "tensorflow/core/framework/register_types.h"
#include "tensorflow/core/framework/tensor.h"
#include "tensorflow/core/framework/tensor_shape.h"
#include "tensorflow/core/framework/tensor_types.h"
#include "tensorflow/core/kernels/gpu_prim.h"
#include "tensorflow/core/kernels/reduction_gpu_kernels.cu.h"
#include "tensorflow/core/kernels/reduction_ops_common.h"
#include "tensorflow/core/lib/strings/str_util.h"
#include "tensorflow/core/platform/types.h"
#include "tensorflow/core/util/gpu_kernel_helper.h"

namespace tensorflow {

namespace {

template <typename T>
struct softmax_traits {
  using accumulator_type = T;
};

template <>
struct softmax_traits<Eigen::half> {
  using accumulator_type = float;
};

template <>
struct softmax_traits<Eigen::bfloat16> {
  using accumulator_type = float;
};

template <typename T, typename U, int kUnroll>
__global__ void GenerateNormalizedProb(const T* logits, // 输入数据
                                       const U* sum_probs,  // 应该是num_row个
                                       const T* max_logits,  // 应该是num_row个
                                       T* output,
                                       const int num_rows, 
                                       const int num_cols,
                                       const bool in_log_space) {
  int tid = blockIdx.x * blockDim.x + threadIdx.x;
  int row, col;
  U tmp_res;
// __global__ void GenerateNormalizedProb(const T* logits, const U* sum_probs,
//                                        const T* max_logits, T* output,
//                                        const int num_rows, const int num_cols,
//                                        const bool in_log_space) {
//   int tid = blockIdx.x * blockDim.x + threadIdx.x;
//   int row, col;

  // // TODO(jamesqin): change to half2 load when inputs are Eigen::half.
  // U input[kUnroll];
  // U max_val[kUnroll];
  // U result[kUnroll];
  // for (int i = 0; i < kUnroll; i++) {
  //   row = tid / num_cols;
  //   col = tid % num_cols;
  //   if (row < num_rows && col < num_cols) {
  //     input[i] = static_cast<U>(logits[tid]);
  //     max_val[i] = static_cast<U>(ldg(max_logits + row));
  //   }
  //   tid += gridDim.x * blockDim.x;
  // }

  // tid = blockIdx.x * blockDim.x + threadIdx.x;
  for (int i = 0; i < kUnroll; i++) {
    row = tid / num_cols;
    col = tid % num_cols;
    if (row < num_rows && col < num_cols) {
      if (in_log_space) {
        tmp_res = static_cast<U>(logits[tid]) - static_cast<U>(ldg(max_logits + row)) - log(ldg(sum_probs + row));
      } else {
        tmp_res = exp(static_cast<U>(logits[tid]) - static_cast<U>(ldg(max_logits + row))) / ldg(sum_probs + row);
      }
      output[tid] = static_cast<T>(tmp_res);
    }
    tid += gridDim.x * blockDim.x;
  }
}

template <typename T, typename U, int kUnroll>
__global__ void GenerateNormalizedProb_f4(const T* logits, // 输入数据
                                       const U* sum_probs,  // 应该是num_row个
                                       const T* max_logits,  // 应该是num_row个
                                       T* output,
                                       const int num_rows, 
                                       const int num_cols,
                                       const bool in_log_space) {
  int size_times = sizeof(float4) / sizeof(T);
  int kUnroll_f4 = (kUnroll + size_times - 1) / size_times;  // 起码是这么多;

  int tid = blockIdx.x * blockDim.x + threadIdx.x;
  int row, col;
  U tmp_res;
  for (int i = 0; i < kUnroll_f4; i++) {
    float4 logits_f4 = *(((float4*)logits) + tid);
    T* logits_f4_ptr = (T*)&logits_f4;
    float4 output_f4;
    T* output_f4_ptr = (T*)&output_f4;
    for (int j = 0; j < size_times; j ++ ){
      int idx = tid * size_times + j;
      row = idx / num_cols;
      col = idx % num_cols;
      if (row < num_rows && col < num_cols) {
        if (in_log_space) {
          tmp_res = static_cast<U>(logits_f4_ptr[j]) - static_cast<U>(ldg(max_logits + row)) - log(ldg(sum_probs + row));
        } else {
          tmp_res = exp(static_cast<U>(logits_f4_ptr[j]) - static_cast<U>(ldg(max_logits + row))) / ldg(sum_probs + row);
        }
        output_f4_ptr[j] = static_cast<T>(tmp_res);
      }
    }
    *(((float4*)output) + tid) = output_f4;
    tid += gridDim.x * blockDim.x;
  }
}

template <typename T, typename U, int kUnroll>
__global__ void GenerateNormalizedProb_shared(const T* logits, // 输入数据
                                       const U* sum_probs,  // 应该是num_row个
                                       const T* max_logits,  // 应该是num_row个
                                       T* output,
                                       const int num_rows, 
                                       const int num_cols,
                                       const bool in_log_space) {
  __shared__ __align__(alignof(U)) char sum_probs_tmp[SHARED_SIZE];
  U* sum_probs_shared = reinterpret_cast<U*>(sum_probs_tmp);
  __shared__ __align__(alignof(U)) char max_logits_tmp[SHARED_SIZE];
  U* max_logits_shared = reinterpret_cast<U*>(max_logits_tmp);

  for (int i = threadIdx.x; i < num_rows; i += blockDim.x) {
    sum_probs_shared[i] = ldg(sum_probs + i);
  }
  for (int i = threadIdx.x; i < num_rows; i += blockDim.x) {
    max_logits_shared[i] = static_cast<U>(ldg(max_logits + i));
  }
  __syncthreads();

  int tid = blockIdx.x * blockDim.x + threadIdx.x;
  int row, col;
  U tmp_res;
  for (int i = 0; i < kUnroll; i++) {
    row = tid / num_cols;
    col = tid % num_cols;
    if (row < num_rows && col < num_cols) {
      if (in_log_space) {
        tmp_res = static_cast<U>(logits[tid]) - max_logits_shared[row] - log(sum_probs_shared[row]);
      } else {
        tmp_res = exp(static_cast<U>(logits[tid]) - max_logits_shared[row]) / sum_probs_shared[row];
      }
      output[tid] = static_cast<T>(tmp_res);
        
    }
    tid += gridDim.x * blockDim.x;
  }
}
template <>
__global__ void GenerateNormalizedProb<Eigen::half, float, 8>(
    const Eigen::half* __restrict__ logits, 
    const float* __restrict__ sum_probs,
    const Eigen::half* __restrict__ max_logits, 
    Eigen::half* __restrict__ output, 
    const int num_rows, const int num_cols, 
    const bool in_log_space) {
  
  constexpr int kUnroll = 8;
  const int tid = blockIdx.x * blockDim.x + threadIdx.x;
  const int global_idx = tid * kUnroll;

  // 提前计算行号，减少重复计算
  const int row = global_idx / num_cols;
  const int lane_id = threadIdx.x % warpSize;
  
  // 使用向量化加载/存储
  if (global_idx + kUnroll - 1 < num_rows * num_cols) {
    // 1. 向量化加载输入数据 (8个half)
    ulonglong2 logits_vec = *reinterpret_cast<const ulonglong2*>(logits + global_idx);
    const Eigen::half* logits_h = reinterpret_cast<const Eigen::half*>(&logits_vec);
    
    // 2. 加载当前行的max_logits和sum_probs (利用广播特性)
    const float row_max = __half2float(ldg(max_logits + row));
    const float row_sum = ldg(sum_probs + row);
    const float log_row_sum = in_log_space ? __logf(row_sum) : 0.0f;

    // 3. 计算并向量化存储
    ulonglong2 output_vec;
    Eigen::half* output_h = reinterpret_cast<Eigen::half*>(&output_vec);
    
    #pragma unroll
    for (int i = 0; i < kUnroll; ++i) {
      float val = __half2float(logits_h[i]);
      if (in_log_space) {
        output_h[i] = __float2half(val - row_max - log_row_sum);
      } else {
        output_h[i] = __float2half(__expf(val - row_max) / row_sum);
      }
    }
    
    // 向量化存储
    *reinterpret_cast<ulonglong2*>(output + global_idx) = output_vec;
  } 
  // 处理边界条件 (线程数不是kUnroll的整数倍)
  else {
    for (int i = 0; i < kUnroll && (global_idx + i) < num_rows * num_cols; ++i) {
      const int idx = global_idx + i;
      const int row = idx / num_cols;
      float val = __half2float(logits[idx]);
      float row_max = __half2float(ldg(max_logits + row));
      float row_sum = ldg(sum_probs + row);
      
      output[idx] = in_log_space ? 
          __float2half(val - row_max - __logf(row_sum)) :
          __float2half(__expf(val - row_max) / row_sum);
    }
  }
}


template <>
__global__ void GenerateNormalizedProb<Eigen::half,float,-1>(
    const Eigen::half* logits, const float* sum_probs,
    const Eigen::half* max_logits, Eigen::half* output, const int num_rows,
    const int num_cols, const bool in_log_space) {
  const int kUnroll = 8;
  int tid = blockIdx.x * blockDim.x + threadIdx.x;
  int idx[kUnroll];
  int row[kUnroll];

  float input[kUnroll];
  float max_val[kUnroll];
  float result[kUnroll];

  if (tid * kUnroll + kUnroll - 1 < num_rows * num_cols) {
    ulonglong2 logits_d =
        *reinterpret_cast<const ulonglong2*>(logits + tid * kUnroll);
    Eigen::half* logits_h = reinterpret_cast<Eigen::half*>(&logits_d);
    ulonglong2 output_d;
    Eigen::half* output_h = reinterpret_cast<Eigen::half*>(&output_d);

    for (int i = 0; i < kUnroll; i++) {
      idx[i] = tid * kUnroll + i;
      row[i] = idx[i] / num_cols;
      input[i] = static_cast<float>(logits_h[i]);
      max_val[i] = static_cast<float>(ldg(max_logits + row[i]));
      if (in_log_space) {
        result[i] = input[i] - max_val[i] - log(ldg(sum_probs + row[i]));
      } else {
        result[i] = exp(input[i] - max_val[i]) / ldg(sum_probs + row[i]);
      }
      output_h[i] = static_cast<Eigen::half>(result[i]);
    }

    *reinterpret_cast<ulonglong2*>(output + tid * kUnroll) = output_d;
  } else {
    for (int i = 0; i < kUnroll; i++) {
      if (tid * kUnroll + i < num_rows * num_cols) {
        idx[i] = tid * kUnroll + i;
        row[i] = idx[i] / num_cols;
        input[i] = static_cast<float>(logits[idx[i]]);
        max_val[i] = static_cast<float>(ldg(max_logits + row[i]));
        if (in_log_space) {
          result[i] = input[i] - max_val[i] - log(ldg(sum_probs + row[i]));
        } else {
          result[i] = exp(input[i] - max_val[i]) / ldg(sum_probs + row[i]);
        }
        output[idx[i]] = static_cast<Eigen::half>(result[i]);
      }
    }
  }
}

template <typename T, typename U>
struct SubtractAndExpFunctor {
  __host__ __device__ SubtractAndExpFunctor(const T* __restrict__ logits,
                                            const T* __restrict__ max_logits,
                                            const int num_cols)
      : logits_(logits), max_logits_(max_logits), num_cols_(num_cols) {}

  __host__ __device__ U operator()(const int gid) const {
    // TODO(jamesqin): change to half2 load when inputs are Eigen::half.
    const U diff =
        static_cast<U>(logits_[gid] - ldg(max_logits_ + gid / num_cols_));
    return exp(diff);
  }

  const T* logits_;
  const T* max_logits_;
  const int num_cols_;
};

template <typename T, typename Op, typename InputIter>
void DoRowReduction(OpKernelContext* context, T* output, InputIter input,
                    int rows, int cols) {
  typedef const Eigen::array<TTypes<float>::Tensor::Index, 1>& ReductionAxes;
  Constants<GPUDevice> constants;

  Op op;

  functor::ReduceImpl<T, Op, T*, InputIter, ReductionAxes>(
      context, output, input, 2, rows, cols, 1, 1, constants.kOne, op);
}
}  // namespace

template <typename T>
class SoftmaxOpGPU : public OpKernel {
 public:
  explicit SoftmaxOpGPU(OpKernelConstruction* context) : OpKernel(context) {
    log_ = absl::StartsWith(type_string(), "Log");
  }

  void Compute(OpKernelContext* context) override {
    const Tensor& logits_in_ = context->input(0);
    OP_REQUIRES(context, TensorShapeUtils::IsVectorOrHigher(logits_in_.shape()),
                errors::InvalidArgument("logits must have >= 1 dimension, got ",
                                        logits_in_.shape().DebugString()));
    auto logits_in = logits_in_.flat_inner_dims<T>();
    const int rows = logits_in.dimension(0);
    const int cols = logits_in.dimension(1);
    Tensor* softmax_out = nullptr;
    OP_REQUIRES_OK(context, context->forward_input_or_allocate_output(
                                {0}, 0, logits_in_.shape(), &softmax_out));

    const auto& cu_stream = GetGpuStream(context);
    if (logits_in_.NumElements() > 0) {
      Tensor max_logits;
      Tensor sum_probs;
      OP_REQUIRES_OK(context,
                     context->allocate_temp(DataTypeToEnum<T>::value,
                                            softmax_out->shape(), &max_logits));

      typedef typename softmax_traits<T>::accumulator_type acc_type;
      OP_REQUIRES_OK(context,
                     context->allocate_temp(DataTypeToEnum<acc_type>::value,
                                            softmax_out->shape(), &sum_probs));

      DoRowReduction<T, gpuprim::Max, const T*>(
          context, const_cast<T*>(max_logits.flat<T>().data()),
          reinterpret_cast<const T*>(logits_in_.flat<T>().data()), rows, cols);

      gpuprim::CountingInputIterator<int> counting_iterator(0);
      using InputIterType =
          gpuprim::TransformInputIterator<acc_type,
                                          SubtractAndExpFunctor<T, acc_type>,
                                          gpuprim::CountingInputIterator<int>>;

      InputIterType input_itr(
          counting_iterator,
          SubtractAndExpFunctor<T, acc_type>(
              reinterpret_cast<const T*>(logits_in_.flat<T>().data()),
              reinterpret_cast<const T*>(max_logits.flat<T>().data()), cols));

      DoRowReduction<acc_type, gpuprim::Sum, InputIterType>(
          context, const_cast<acc_type*>(sum_probs.flat<acc_type>().data()),
          input_itr, rows, cols);

      auto in_ptr = reinterpret_cast<uintptr_t>(logits_in_.flat<T>().data());
      auto out_ptr = reinterpret_cast<uintptr_t>(softmax_out->flat<T>().data());
      bool aligned = in_ptr % 16 == 0 && out_ptr % 16 == 0;

      if (DataTypeToEnum<T>::value == DT_HALF && aligned) {
        if (rows * sizeof(acc_type) <= SHARED_SIZE){
          const int numThreadsPerBlock = 1024;
          const int kUnroll = 1;
          const int numBlocks =
              Eigen::divup(rows * cols, numThreadsPerBlock * kUnroll);
          // std::cout << rows << " " << cols << " " << numBlocks << " " << numThreadsPerBlock << std::endl;
          TF_CHECK_OK(GpuLaunchKernel(
              GenerateNormalizedProb_shared<T, acc_type, kUnroll>, numBlocks,
              numThreadsPerBlock, 0, cu_stream,
              reinterpret_cast<const T*>(logits_in_.flat<T>().data()),
              reinterpret_cast<const acc_type*>(
                  sum_probs.flat<acc_type>().data()),
              reinterpret_cast<const T*>(max_logits.flat<T>().data()),
              const_cast<T*>(softmax_out->flat<T>().data()), rows, cols, log_));
        } else {
          //const int numThreadsPerBlock = 64;
	  const int numThreadsPerBlock = 128;
          const int kUnroll = 8;
          const int numBlocks =
              Eigen::divup(rows * cols, numThreadsPerBlock * kUnroll);
          // std::cout << rows << " " << cols << " " << numBlocks << " " << numThreadsPerBlock << std::endl;
	  if(cols%kUnroll==0)
{
	//printf("rows: %d, cols: %d\n",rows,cols);
          TF_CHECK_OK(GpuLaunchKernel(
              GenerateNormalizedProb<T, acc_type, kUnroll>, numBlocks,
              numThreadsPerBlock, 0, cu_stream,
              reinterpret_cast<const T*>(logits_in_.flat<T>().data()),
              reinterpret_cast<const acc_type*>(
                  sum_probs.flat<acc_type>().data()),
              reinterpret_cast<const T*>(max_logits.flat<T>().data()),
              const_cast<T*>(softmax_out->flat<T>().data()), rows, cols, log_));}
	else
{
	          TF_CHECK_OK(GpuLaunchKernel(
              GenerateNormalizedProb<T, acc_type, -1>, numBlocks,
              numThreadsPerBlock, 0, cu_stream,
              reinterpret_cast<const T*>(logits_in_.flat<T>().data()),
              reinterpret_cast<const acc_type*>(
                  sum_probs.flat<acc_type>().data()),
              reinterpret_cast<const T*>(max_logits.flat<T>().data()),
              const_cast<T*>(softmax_out->flat<T>().data()), rows, cols, log_));
}
        }
      } else {
        if (rows * sizeof(acc_type) <= SHARED_SIZE){
          const int numThreadsPerBlock = 1024;
          const int kUnroll = 1;
          const int numBlocks =
              Eigen::divup(rows * cols, numThreadsPerBlock * kUnroll);
          
          TF_CHECK_OK(GpuLaunchKernel(
              GenerateNormalizedProb_shared<T, acc_type, kUnroll>, numBlocks,
              numThreadsPerBlock, 0, cu_stream,
              reinterpret_cast<const T*>(logits_in_.flat<T>().data()),
              reinterpret_cast<const acc_type*>(
                  sum_probs.flat<acc_type>().data()),
              reinterpret_cast<const T*>(max_logits.flat<T>().data()),
              const_cast<T*>(softmax_out->flat<T>().data()), rows, cols, log_));
        } else {
          const int numThreadsPerBlock = 256;
          const int kUnroll = 4;
          const int numBlocks =
              Eigen::divup(rows * cols, numThreadsPerBlock * kUnroll);
          TF_CHECK_OK(GpuLaunchKernel(
              GenerateNormalizedProb<T, acc_type, kUnroll>, numBlocks,
              numThreadsPerBlock, 0, cu_stream,
              reinterpret_cast<const T*>(logits_in_.flat<T>().data()),
              reinterpret_cast<const acc_type*>(
                  sum_probs.flat<acc_type>().data()),
              reinterpret_cast<const T*>(max_logits.flat<T>().data()),
              const_cast<T*>(softmax_out->flat<T>().data()), rows, cols, log_));
        }
      }
    }
  }

 private:
  bool log_;
};

#define REGISTER_GPU(T)                                          \
  REGISTER_KERNEL_BUILDER(                                       \
      Name("Softmax").Device(DEVICE_GPU).TypeConstraint<T>("T"), \
      SoftmaxOpGPU<T>);
TF_CALL_GPU_NUMBER_TYPES(REGISTER_GPU);

#undef REGISTER_GPU
#define REGISTER_GPU(T)                                             \
  REGISTER_KERNEL_BUILDER(                                          \
      Name("LogSoftmax").Device(DEVICE_GPU).TypeConstraint<T>("T"), \
      SoftmaxOpGPU<T>);
TF_CALL_GPU_NUMBER_TYPES(REGISTER_GPU);

#undef REGISTER_GPU

}  // end namespace tensorflow

#endif  // GOOGLE_CUDA || TENSORFLOW_USE_ROCM
