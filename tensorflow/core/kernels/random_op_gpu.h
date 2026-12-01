// 2026 - Modified by MetaX Integrated Circuits (Shanghai) Co., Ltd. All Rights Reserved.

/* Copyright 2019 The TensorFlow Authors. All Rights Reserved.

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

#ifndef TENSORFLOW_CORE_KERNELS_RANDOM_OP_GPU_H_
#define TENSORFLOW_CORE_KERNELS_RANDOM_OP_GPU_H_

#if defined(__CUDACC__) || TENSORFLOW_USE_ROCM

#include "tensorflow/core/kernels/random_op.h"
#include "tensorflow/core/kernels/random_ops_util.h"
#include "tensorflow/core/lib/random/philox_random.h"
#include "tensorflow/core/lib/random/random_distributions.h"
#include "tensorflow/core/util/gpu_kernel_helper.h"

namespace tensorflow {

namespace functor {

PHILOX_DEVICE_INLINE
void BoxMullerFloat_Gpu(uint32_t x0, uint32_t x1, float* f0, float* f1) {
  // This function implements the Box-Muller transform:
  // http://en.wikipedia.org/wiki/Box%E2%80%93Muller_transform#Basic_form
  // Do not send a really small number to log().
  const float epsilon = 1.0e-7f;
  float u1 = tsl::random::Uint32ToFloat(x0);
  if (u1 < epsilon) {
    u1 = epsilon;
  }
  const float v1 = 2.0f * M_PI * tsl::random::Uint32ToFloat(x1);
  // const float u2 = __builtin_mxc_sqrtf(-2.0f * __builtin_logf(u1));
  const float u2 = sqrt(-2.0f * log(u1));
#if !defined(__linux__)
  *f0 = __builtin_mxc_sinf(v1);
  *f1 = __builtin_mxc_cosf(v1);
  // *f0 = sin(v1);
  // *f1 = cos(v1);
#else
  sincosf(v1, f0, f1);
#endif
  *f0 *= u2;
  *f1 *= u2;
}

template <class Distribution, bool VariableSamplesPerOutput>
struct FillPhiloxRandomKernel;

template <class Distribution>
struct FillPhiloxRandomKernel<Distribution, false> {
  typedef typename Distribution::ResultElementType T;
  PHILOX_DEVICE_INLINE void Run(const uint64* key, const uint64* counter,
                                random::PhiloxRandom gen, T* data, int64 size,
                                Distribution dist);
};

template <class Distribution>
struct FillPhiloxRandomKernel<Distribution, true> {
  typedef typename Distribution::ResultElementType T;
  PHILOX_DEVICE_INLINE void Run(const uint64* key, const uint64* counter,
                                random::PhiloxRandom base_gen, T* data,
                                int64 size, Distribution dist);
};

template <class Distribution, bool VariableSamplesPerOutput>
struct FillPhiloxRandomKernel_OPT;

template <class Distribution>
struct FillPhiloxRandomKernel_OPT<Distribution, true> {
  typedef typename Distribution::ResultElementType T;
  PHILOX_DEVICE_INLINE void Run(const uint64* key, const uint64* counter,
                                random::PhiloxRandom base_gen, T* data,
                                int64 size, Distribution dist, random::PhiloxRandom::Key key_local, random::PhiloxRandom::ResultType counter_local);
};

template <typename T, int ElementCount>
class SampleCopier {
 public:
  inline __device__ void operator()(
      T* __restrict__ buf,
      const tensorflow::random::Array<T, ElementCount>& array) const {
#pragma unroll
    for (int i = 0; i < ElementCount; i++) {
      buf[i] = array[i];
    }
  }
};

template <>
class SampleCopier<float, 4> {
 public:
  // Copies the elements from the array to buf. buf must be 128-bit aligned,
  // which is true for tensor data, and all offsets that are a multiple of the
  // vector size (because the vectors are 128 bits long).
  inline __device__ void operator()(
      float* __restrict__ buf,
      const tensorflow::random::Array<float, 4>& array) const {
    // NOTE(ringwalt): It's not safe to cast &array[0] to a float4, because they
    // have 32-bit alignment vs 128-bit alignment. There seems to be no
    // performance loss when assigning each element to a vector.
    float4 vec;
    vec.x = array[0];
    vec.y = array[1];
    vec.z = array[2];
    vec.w = array[3];
    float4* buf_vector = reinterpret_cast<float4*>(buf);
    *buf_vector = vec;
  }
};

template <>
class SampleCopier<int32, 4> {
 public:
  // Copies the elements from the array to buf. buf must be 128-bit aligned,
  // which is true for tensor data, and all offsets that are a multiple of the
  // vector size (because the vectors are 128 bits long).
  inline __device__ void operator()(
      int32* __restrict__ buf,
      const tensorflow::random::Array<int32, 4>& array) const {
    int4 vec;
    vec.x = array[0];
    vec.y = array[1];
    vec.z = array[2];
    vec.w = array[3];
    int4* buf_vector = reinterpret_cast<int4*>(buf);
    *buf_vector = vec;
  }
};

template <>
class SampleCopier<double, 2> {
 public:
  // Copies the elements from the array to buf. buf must be 128-bit aligned,
  // which is true for tensor data, and all offsets that are a multiple of the
  // vector size (because the vectors are 128 bits long).
  inline __device__ void operator()(
      double* __restrict__ buf,
      const tensorflow::random::Array<double, 2>& array) const {
    double2 vec;
    vec.x = array[0];
    vec.y = array[1];
    double2* buf_vector = reinterpret_cast<double2*>(buf);
    *buf_vector = vec;
  }
};

template <>
class SampleCopier<int64, 2> {
 public:
  // Copies the elements from the array to buf. buf must be 128-bit aligned,
  // which is true for tensor data, and all offsets that are a multiple of the
  // vector size (because the vectors are 128 bits long).
  inline __device__ void operator()(
      int64* __restrict__ buf,
      const tensorflow::random::Array<int64, 2>& array) const {
    longlong2 vec;
    vec.x = array[0];
    vec.y = array[1];
    longlong2* buf_vector = reinterpret_cast<longlong2*>(buf);
    *buf_vector = vec;
  }
};

// A cuda kernel to fill the data with random numbers from the specified
// distribution. Each output takes a fixed number of samples.
template <class Distribution>
PHILOX_DEVICE_INLINE void FillPhiloxRandomKernel<Distribution, false>::Run(
    const uint64* key, const uint64* counter, random::PhiloxRandom gen, T* data,
    int64 size, Distribution dist) {
  const int kGroupSize = Distribution::kResultElementCount;

  const int32 thread_id = blockIdx.x * blockDim.x + threadIdx.x;
  const int32 total_thread_count = gridDim.x * blockDim.x;
  int64 offset = thread_id * kGroupSize;
  if (key != nullptr && counter != nullptr) {
    gen = GetPhiloxRandomFromCounterKeyMem(counter, key);
  }
  gen.Skip(thread_id);

  const SampleCopier<T, kGroupSize> copier;
  while (offset + kGroupSize <= size) {
    const typename Distribution::ResultType samples = dist(&gen);
    copier(&data[offset], samples);

    offset += total_thread_count * kGroupSize;
    gen.Skip(total_thread_count - 1);
  }

  typename Distribution::ResultType samples = dist(&gen);
  for (int i = 0; i < kGroupSize; ++i) {
    if (offset >= size) {
      return;
    }
    data[offset] = samples[i];
    ++offset;
  }
}

// A cuda kernel to fill the data with random numbers from the specified
// distribution. Each output takes a variable number of samples.
template <class Distribution>
PHILOX_DEVICE_INLINE void FillPhiloxRandomKernel<Distribution, true>::Run(
    const uint64* key, const uint64* counter, random::PhiloxRandom base_gen,
    T* data, int64 size, Distribution dist) {
  if (key != nullptr && counter != nullptr) {
    base_gen = GetPhiloxRandomFromCounterKeyMem(counter, key);
  }

  using random::PhiloxRandom;
  using random::SingleSampleAdapter;

  const int kReservedSamplesPerOutput = 256;
  const int kGroupSize = Distribution::kResultElementCount;
  const int kGeneratorSkipPerOutputGroup = kGroupSize *
                                           kReservedSamplesPerOutput /
                                           PhiloxRandom::kResultElementCount;
  if(kGroupSize * sizeof(T) == 16) {
    const int32_t group_idx = (blockIdx.x * blockDim.x + threadIdx.x);
    const int32 thread_id = group_idx * kGroupSize;
    if(thread_id >= size) return;
    
    PhiloxRandom gen = base_gen;
    gen.Skip((int64_t)group_idx * kGeneratorSkipPerOutputGroup);
    SingleSampleAdapter<PhiloxRandom> single_samples(&gen); 
    typename Distribution::ResultType samples = dist(&single_samples);
    data = data + thread_id;
    if(thread_id >= size - kGroupSize) {
      int32 len = size - thread_id;
      T reg_data[16];
      for(int32 i = 0; i < len; i++) {
        reg_data[i] = samples[i];
      }
      for(int32 i = 0; i < len; i++) {
        data[i] = reg_data[i];
      }
    } else {
      float4 reg_data;
      T* ptr_reg_data = (T*)&reg_data;
      for(int i = 0; i < kGroupSize; i++) {
        ptr_reg_data[i] = samples[i];
      }
      *(float4*)data = reg_data;
    }
    return;
  }
  const int32 thread_id = blockIdx.x * blockDim.x + threadIdx.x;
  const int32 total_thread_count = gridDim.x * blockDim.x;
  int64 group_index = thread_id;
  int64 offset = group_index * kGroupSize;

  while (offset < size) {
    // Since each output takes a variable number of samples, we need to
    // realign the generator to the beginning for the current output group
    PhiloxRandom gen = base_gen;
    gen.Skip(group_index * kGeneratorSkipPerOutputGroup);
    SingleSampleAdapter<PhiloxRandom> single_samples(&gen);

    typename Distribution::ResultType samples = dist(&single_samples);

    for (int i = 0; i < kGroupSize; ++i) {
      if (offset >= size) {
        return;
      }
      data[offset] = samples[i];
      ++offset;
    }

    offset += (total_thread_count - 1) * kGroupSize;
    group_index += total_thread_count;
  }
}

PHILOX_DEVICE_INLINE void Skip1(uint64_t count,PhiloxRandom::ResultType &counter_) {
    const uint32_t count_lo = static_cast<uint32_t>(count);
    uint32_t count_hi = static_cast<uint32_t>(count >> 32);

    counter_[0] += count_lo;
    if (counter_[0] < count_lo) {
      ++count_hi;
    }

    counter_[1] += count_hi;
    if (counter_[1] < count_hi) {
      if (++counter_[2] == 0) {
        ++counter_[3];
      }
    }
}

PHILOX_DEVICE_INLINE void SkipOne1(PhiloxRandom::ResultType& counter_) {
    if (++counter_[0] == 0) {
      if (++counter_[1] == 0) {
        if (++counter_[2] == 0) {
          ++counter_[3];
        }
      }
    }
}

static constexpr uint32_t kPhiloxW32A = 0x9E3779B9;
static constexpr uint32_t kPhiloxW32B = 0xBB67AE85;
static constexpr uint32_t kPhiloxM4x32A = 0xD2511F53;
static constexpr uint32_t kPhiloxM4x32B = 0xCD9E8D57;

PHILOX_DEVICE_INLINE
  static void MultiplyHighLow(uint32_t a, uint32_t b, uint32_t* result_low,
                              uint32_t* result_high) {
#ifndef __CUDA_ARCH__
    const uint64_t product = static_cast<uint64_t>(a) * b;
    *result_low = static_cast<uint32_t>(product);
    *result_high = static_cast<uint32_t>(product >> 32);
#else
    *result_low = a * b;
    *result_high = __umulhi(a, b);
#endif
  }

PHILOX_DEVICE_INLINE static PhiloxRandom::ResultType ComputeSingleRound(
      const PhiloxRandom::ResultType& counter, const tsl::random::Array<uint32_t, 2>& key) {
    uint32_t lo0;
    uint32_t hi0;
    MultiplyHighLow(kPhiloxM4x32A, counter[0], &lo0, &hi0);

    uint32_t lo1;
    uint32_t hi1;
    MultiplyHighLow(kPhiloxM4x32B, counter[2], &lo1, &hi1);

    PhiloxRandom::ResultType result;
    result[0] = hi1 ^ counter[1] ^ key[0];
    result[1] = lo1;
    result[2] = hi0 ^ counter[3] ^ key[1];
    result[3] = lo0;
    return result;
}

PHILOX_DEVICE_INLINE void RaiseKey(tsl::random::Array<uint32_t, 2>* key) {
  (*key)[0] += kPhiloxW32A;
  (*key)[1] += kPhiloxW32B;
}

PHILOX_DEVICE_INLINE PhiloxRandom::ResultType produce_random_numbers(PhiloxRandom::ResultType& counter_, PhiloxRandom::Key& key_) {
    PhiloxRandom::ResultType counter = counter_;
    PhiloxRandom::Key key = key_;
    // Run the single rounds for ten times. Manually unrolling the loop
    // for better performance.
    counter = ComputeSingleRound(counter, key);
    RaiseKey(&key);
    counter = ComputeSingleRound(counter, key);
    RaiseKey(&key);
    counter = ComputeSingleRound(counter, key);
    RaiseKey(&key);
    counter = ComputeSingleRound(counter, key);
    RaiseKey(&key);
    counter = ComputeSingleRound(counter, key);
    RaiseKey(&key);
    counter = ComputeSingleRound(counter, key);
    RaiseKey(&key);
    counter = ComputeSingleRound(counter, key);
    RaiseKey(&key);
    counter = ComputeSingleRound(counter, key);
    RaiseKey(&key);
    counter = ComputeSingleRound(counter, key);
    RaiseKey(&key);
    counter = ComputeSingleRound(counter, key);

    SkipOne1(counter_);
  
    return counter;
}

template <class Distribution>
PHILOX_DEVICE_INLINE void FillPhiloxRandomKernel_OPT<Distribution, true>::Run(
    const uint64* key, const uint64* counter, PhiloxRandom base_gen,
    T* data, int64 size, Distribution dist, random::PhiloxRandom::Key key_local, random::PhiloxRandom::ResultType counter_local) {

  using random::PhiloxRandom;
  using random::SingleSampleAdapter;

  const int kReservedSamplesPerOutput = 256;
  const int kGroupSize = Distribution::kResultElementCount;
  const int kGeneratorSkipPerOutputGroup = kGroupSize *
                                           kReservedSamplesPerOutput /
                                           PhiloxRandom::kResultElementCount;

  const int32 group_id = blockIdx.x * blockDim.x + threadIdx.x;
  const int32 thread_id = group_id * kGroupSize;
  if(thread_id >= size) return;

  typename Distribution::ResultType samples; 
  typename PhiloxRandom::ResultType result = counter_local;
  typename PhiloxRandom::Key keys = key_local;
  Skip1((int64_t)group_id * kGeneratorSkipPerOutputGroup, result);
  typename PhiloxRandom::ResultType out = result;
  int used_result_index_ = Distribution::kResultElementCount;
  for(int index = 0; index < Distribution::kResultElementCount;) {
    if(used_result_index_ == Distribution::kResultElementCount) {
      out = produce_random_numbers(result, keys);
      used_result_index_ = 0;
    }
    const uint32 x0 = out[used_result_index_++];
    if(used_result_index_ == Distribution::kResultElementCount) {
      out = produce_random_numbers(result, keys);
      used_result_index_ = 0;
    }
    const uint32 x1 = out[used_result_index_++];
    
    float f[2];
    BoxMullerFloat_Gpu(x0, x1, &f[0], &f[1]);

    float tmp = samples[index];
    bool c0 = fabsf(f[0]) < 2.0;
    tmp = c0 ? f[0] : tmp;
    samples[index] = tmp;
    index += c0;

    if (index >= Distribution::kResultElementCount) {
      break;
    }
    bool c1 = fabsf(f[1]) < 2.0;
    tmp = samples[index];
    tmp = c1? f[1] : tmp;
    samples[index] = tmp;
    index += c1;
  }
  data = data + thread_id;
  if(thread_id >= size - kGroupSize) {
    int32 len = size - thread_id;
    T reg_data[16];
    for(int32 i = 0; i < len; i++) {
      reg_data[i] = samples[i];
    }
    for(int32 i = 0; i < len; i++) {
      data[i] = reg_data[i];
    }
  } else {
    if(kGroupSize * sizeof(T) == 16){
      float4 reg_data;
      T* ptr_reg_data = (T*)&reg_data;
      for(int i = 0; i < kGroupSize; i++) {
        ptr_reg_data[i] = samples[i];
      }
      *(float4*)data = reg_data;
    } else {
      for(int i = 0; i < kGroupSize; i++) {
        data[i] = samples[i];
      }
    }
  }
  return;
}

// A simple launch pad to call the correct function templates to fill the data
template <class Distribution>
__global__ void __launch_bounds__(1024)
    FillPhiloxRandomKernelLaunch(const uint64* key, const uint64* counter,
                                 random::PhiloxRandom base_gen,
                                 typename Distribution::ResultElementType* data,
                                 int64 size, Distribution dist) {
  FillPhiloxRandomKernel<Distribution,
                         Distribution::kVariableSamplesPerOutput>()
      .Run(key, counter, base_gen, data, size, dist);
}

template <class Distribution>
__global__ void __launch_bounds__(1024)
    FillPhiloxRandomKernelLaunch_OPT(const uint64* key, const uint64* counter,
                                 random::PhiloxRandom base_gen,
                                 typename Distribution::ResultElementType* data,
                                 int64 size, Distribution dist, random::PhiloxRandom::Key key_local, random::PhiloxRandom::ResultType counter_local) {
  FillPhiloxRandomKernel_OPT<Distribution,
                         Distribution::kVariableSamplesPerOutput>()
      .Run(key, counter, base_gen, data, size, dist, key_local, counter_local);
}

// Partial specialization for GPU
template <class Distribution>
void FillPhiloxRandom<GPUDevice, Distribution>::operator()(
    OpKernelContext*, const GPUDevice& d, const uint64* key,
    const uint64* counter, random::PhiloxRandom gen,
    typename Distribution::ResultElementType* data, int64 size,
    Distribution dist) {
  if (size == 0) return;
  const int32 block_size = 512;
  const int64 num_blocks =
    (size + block_size*Distribution::kResultElementCount - 1) / (block_size * Distribution::kResultElementCount);
  TF_CHECK_OK(GpuLaunchKernel(FillPhiloxRandomKernelLaunch<Distribution>,
                              num_blocks, block_size, 0, d.stream(), key,
                              counter, gen, data, size, dist));
}

template <class Distribution>
void FillPhiloxRandom<GPUDevice, Distribution>::operator()(
    OpKernelContext*, const GPUDevice& d, const uint64* key,
    const uint64* counter, random::PhiloxRandom gen,
    typename Distribution::ResultElementType* data, int64 size,
    Distribution dist, random::PhiloxRandom::Key key_local, random::PhiloxRandom::ResultType counter_local){}

template<>
void FillPhiloxRandom<GPUDevice, random::TruncatedNormalDistribution<random::SingleSampleAdapter<random::PhiloxRandom>, float> >::operator()(
    OpKernelContext*, const GPUDevice& d, const uint64* key,
    const uint64* counter, random::PhiloxRandom gen,
    typename random::TruncatedNormalDistribution<random::SingleSampleAdapter<random::PhiloxRandom>, float>::ResultElementType* data, int64 size,
    random::TruncatedNormalDistribution<random::SingleSampleAdapter<random::PhiloxRandom>, float> dist, random::PhiloxRandom::Key key_local, random::PhiloxRandom::ResultType counter_local) {
  if (size == 0) return;
  const int32 block_size = 512;
  const int64 num_blocks =
    (size + block_size - 1) / block_size;
  TF_CHECK_OK(GpuLaunchKernel(FillPhiloxRandomKernelLaunch_OPT<random::TruncatedNormalDistribution<random::SingleSampleAdapter<random::PhiloxRandom>, float>>,
                              num_blocks, block_size, 0, d.stream(), key,
                              counter, gen, data, size, dist, key_local, counter_local));
}

}  // namespace functor
}  // namespace tensorflow

#endif  // defined(__CUDACC__) || TENSORFLOW_USE_ROCM

#endif  // TENSORFLOW_CORE_KERNELS_RANDOM_OP_GPU_H_
