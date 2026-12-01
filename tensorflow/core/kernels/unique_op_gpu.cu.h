// 2026 - Modified by MetaX Integrated Circuits (Shanghai) Co., Ltd. All Rights Reserved.

/* Copyright 2021 The TensorFlow Authors. All Rights Reserved.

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

#ifndef TENSORFLOW_CORE_KERNELS_UNIQUE_OP_GPU_CU_H_
#define TENSORFLOW_CORE_KERNELS_UNIQUE_OP_GPU_CU_H_

#if GOOGLE_CUDA || TENSORFLOW_USE_ROCM

#define EIGEN_USE_GPU

#include "third_party/eigen3/unsupported/Eigen/CXX11/Tensor"
#include "tensorflow/core/common_runtime/gpu/gpu_event_mgr.h"
#include "tensorflow/core/framework/op_kernel.h"
#include "tensorflow/core/framework/tensor.h"
#include "tensorflow/core/kernels/gpu_prim.h"
#include "tensorflow/core/kernels/gpu_prim_helpers.h"
#include "tensorflow/core/lib/core/bits.h"
#include "tensorflow/core/lib/core/status.h"
#include "tensorflow/core/util/gpu_kernel_helper.h"
#include "tensorflow/core/util/gpu_solvers.h"  // For ScratchSpace

#if GOOGLE_CUDA
#include "tensorflow/compiler/xla/stream_executor/cuda/cuda_activation.h"
#elif TENSORFLOW_USE_ROCM
#include "tensorflow/core/platform/rocm.h"
#endif

namespace tensorflow {

typedef Eigen::GpuDevice GPUDevice;

namespace unique_op_gpu {

// ---------------------------------------------------------------------------
// Small-N fast path: single-block radix sort of (key, value) pairs.
//
// cub::DeviceRadixSort::SortPairs dispatches to DeviceRadixSortSingleTileKernel
// for num_items <= 256 * 19, which always sorts a fixed 4864-item virtual tile
// regardless of num_items.  On small inputs (the common case for
// DSIN/GRU4Rec, where n in {114, 128, 1140, 1280}) this fixed workload is the
// dominant cost on C500.  Instead, we sort exactly the items we have with a
// single-block radix sort whose capacity is chosen at dispatch time to match
// the input size, so the work scales with n.
// ---------------------------------------------------------------------------

// Default key used to pad the trailing (out-of-range) slots.  These slots sort
// to the end of the tile and are discarded by the guarded store.
//
// For integral keys, numeric_limits::max() is the largest key in radix order.
// For floating-point keys the largest radix-order value is +infinity (its
// bit pattern, after BlockRadixSort's sign-bit flip, exceeds every finite
// float; NaN sorts even higher but is not a valid input).  numeric_limits::
// max() is NOT the largest float in bitwise order, so it must not be used here.
template <typename Tkey>
__device__ __forceinline__ Tkey SmallSortOOBDefault() {
  if (std::is_floating_point<Tkey>::value) {
    return std::numeric_limits<Tkey>::infinity();
  }
  return std::numeric_limits<Tkey>::max();
}

template <typename Tkey, typename Tindex, int BLOCK_THREADS,
          int ITEMS_PER_THREAD, bool AUTO_INT64_END_BIT = false>
__global__ void SmallRadixSortPairsKernel(
    const Tkey* __restrict__ keys_in, Tkey* __restrict__ keys_out,
    const Tindex* __restrict__ indices_in, Tindex* __restrict__ indices_out,
    int num_items, int end_bit) {
  // BLOCK_THREADS is chosen per input size: 128 threads for n<=256 (the
  // common DSIN/GRU4Rec case, where 256 threads would be only ~50% utilized)
  // and 256 threads beyond that so per-thread ITEMS_PER_THREAD stays low.
  // Tile capacity is BLOCK_THREADS*ITEMS_PER_THREAD; the dispatcher picks the
  // smallest tile that fits, so each launch is >= ~50% utilized.
  typedef cub::BlockLoad<Tkey, BLOCK_THREADS, ITEMS_PER_THREAD> BlockLoadKeys;
  typedef cub::BlockLoad<Tindex, BLOCK_THREADS, ITEMS_PER_THREAD>
      BlockLoadValues;
  typedef cub::BlockStore<Tkey, BLOCK_THREADS, ITEMS_PER_THREAD> BlockStoreKeys;
  typedef cub::BlockStore<Tindex, BLOCK_THREADS, ITEMS_PER_THREAD>
      BlockStoreValues;
  // RADIX_BITS=6 keeps shared memory within the 48KB default (RADIX_BITS=8
  // would require ~129KB for the digit counters).
  typedef cub::BlockRadixSort<Tkey, BLOCK_THREADS, ITEMS_PER_THREAD, Tindex,
                              6>
      BlockSort;

  __shared__ union {
    typename BlockLoadKeys::TempStorage load_keys;
    typename BlockLoadValues::TempStorage load_values;
    typename BlockStoreKeys::TempStorage store_keys;
    typename BlockStoreValues::TempStorage store_values;
    typename BlockSort::TempStorage sort;
  } temp_storage;
  __shared__ int use_32bit_end_bit;

  Tkey keys[ITEMS_PER_THREAD];
  Tindex values[ITEMS_PER_THREAD];

  BlockLoadKeys(temp_storage.load_keys)
      .Load(keys_in, keys, num_items, SmallSortOOBDefault<Tkey>());

  // Values: either the caller-supplied permutation or the identity range.
  const int linear_tid = threadIdx.x;
  if (indices_in != nullptr) {
    BlockLoadValues(temp_storage.load_values)
        .Load(indices_in, values, num_items, static_cast<Tindex>(0));
  } else {
#pragma unroll
    for (int ITEM = 0; ITEM < ITEMS_PER_THREAD; ++ITEM) {
      Tindex idx = linear_tid * ITEMS_PER_THREAD + ITEM;
      values[ITEM] = idx < num_items ? static_cast<Tindex>(idx)
                                     : static_cast<Tindex>(0);
    }
  }

  int sort_end_bit = end_bit;
  if constexpr (AUTO_INT64_END_BIT && std::is_integral<Tkey>::value &&
                sizeof(Tkey) == 8) {
    if (threadIdx.x == 0) use_32bit_end_bit = 1;
    __syncthreads();
#pragma unroll
    for (int ITEM = 0; ITEM < ITEMS_PER_THREAD; ++ITEM) {
      const int idx = linear_tid * ITEMS_PER_THREAD + ITEM;
      if (idx < num_items &&
          (keys[ITEM] < static_cast<Tkey>(0) ||
           keys[ITEM] > static_cast<Tkey>(std::numeric_limits<int32_t>::max()))) {
        atomicExch(&use_32bit_end_bit, 0);
      }
    }
    __syncthreads();
    sort_end_bit = use_32bit_end_bit ? 32 : sizeof(Tkey) * 8;
  }
  __syncthreads();

  BlockSort(temp_storage.sort).Sort(keys, values, /*begin_bit=*/0,
                                    sort_end_bit);
  __syncthreads();

  BlockStoreKeys(temp_storage.store_keys).Store(keys_out, keys, num_items);
  BlockStoreValues(temp_storage.store_values)
      .Store(indices_out, values, num_items);
}

// Dispatches a single-block radix sort of (keys, values) pairs whose tile
// capacity is chosen from num_items so that the amount of work scales with the
// problem size instead of the fixed 4864-item CUB tile.
template <typename Tkey, typename Tindex>
Status SmallRadixSortPairs(const GPUDevice& d, int num_items,
                           const Tkey* keys_in, Tkey* keys_out,
                           const Tindex* indices_in, Tindex* indices_out,
                           int num_bits = sizeof(Tkey) * 8) {
  if (num_items <= 0) return OkStatus();
  // Tile capacity = BLOCK_THREADS * ITEMS_PER_THREAD; pick the smallest tile
  // that fits.  num_items is guaranteed <= 2048 by the caller.  n<=256 uses a
  // 128-thread block (full utilization), larger inputs use 256 threads so
  // ITEMS_PER_THREAD stays small (keeps shared memory and per-thread work
  // down, which is faster for n in the 512-2048 range).
  if (num_items <= 256) {
    constexpr int BLOCK_THREADS = 128;
    if (num_items <= 1 * BLOCK_THREADS) {
      return GpuLaunchKernel(SmallRadixSortPairsKernel<Tkey, Tindex, 128, 1>,
                             1, BLOCK_THREADS, 0, d.stream(), keys_in,
                             keys_out, indices_in, indices_out, num_items,
                             num_bits);
    } else {
      return GpuLaunchKernel(SmallRadixSortPairsKernel<Tkey, Tindex, 128, 2>,
                             1, BLOCK_THREADS, 0, d.stream(), keys_in,
                             keys_out, indices_in, indices_out, num_items,
                             num_bits);
    }
  } else {
    constexpr int BLOCK_THREADS = 256;
    if (num_items <= 1 * BLOCK_THREADS) {
      return GpuLaunchKernel(SmallRadixSortPairsKernel<Tkey, Tindex, 256, 1>,
                             1, BLOCK_THREADS, 0, d.stream(), keys_in,
                             keys_out, indices_in, indices_out, num_items,
                             num_bits);
    } else if (num_items <= 2 * BLOCK_THREADS) {
      return GpuLaunchKernel(SmallRadixSortPairsKernel<Tkey, Tindex, 256, 2>,
                             1, BLOCK_THREADS, 0, d.stream(), keys_in,
                             keys_out, indices_in, indices_out, num_items,
                             num_bits);
    } else if (num_items <= 4 * BLOCK_THREADS) {
      return GpuLaunchKernel(SmallRadixSortPairsKernel<Tkey, Tindex, 256, 4>,
                             1, BLOCK_THREADS, 0, d.stream(), keys_in,
                             keys_out, indices_in, indices_out, num_items,
                             num_bits);
    } else {
      return GpuLaunchKernel(SmallRadixSortPairsKernel<Tkey, Tindex, 256, 8>,
                             1, BLOCK_THREADS, 0, d.stream(), keys_in,
                             keys_out, indices_in, indices_out, num_items,
                             num_bits);
    }
  }
}

// 64-bit integer specialization for non-negative embedding IDs. The kernel
// checks the actual keys and uses 32 radix bits when they fit; arbitrary
// signed int64 values still use the full 64-bit ordering.
template <typename TIndex>
Status SmallInt64RadixSortPairs(
    const GPUDevice& d, int num_items, const int64_t* keys_in,
    int64_t* keys_out, const TIndex* indices_in, TIndex* indices_out,
    int num_bits = sizeof(int64_t) * 8) {
  if (num_items <= 0) return OkStatus();
  if (num_items <= 256) {
    if (num_items <= 128) {
      return GpuLaunchKernel(
          SmallRadixSortPairsKernel<int64_t, TIndex, 128, 1, true>, 1, 128,
          0, d.stream(), keys_in, keys_out, indices_in, indices_out,
          num_items, num_bits);
    }
    return GpuLaunchKernel(
        SmallRadixSortPairsKernel<int64_t, TIndex, 128, 2, true>, 1, 128, 0,
        d.stream(), keys_in, keys_out, indices_in, indices_out, num_items,
        num_bits);
  }
  if (num_items <= 512) {
    return GpuLaunchKernel(
        SmallRadixSortPairsKernel<int64_t, TIndex, 256, 2, true>, 1, 256, 0,
        d.stream(), keys_in, keys_out, indices_in, indices_out, num_items,
        num_bits);
  } else if (num_items <= 1024) {
    return GpuLaunchKernel(
        SmallRadixSortPairsKernel<int64_t, TIndex, 256, 4, true>, 1, 256, 0,
        d.stream(), keys_in, keys_out, indices_in, indices_out, num_items,
        num_bits);
  } else if (num_items <= 2048) {
    return GpuLaunchKernel(
        SmallRadixSortPairsKernel<int64_t, TIndex, 256, 8, true>, 1, 256, 0,
        d.stream(), keys_in, keys_out, indices_in, indices_out, num_items,
        num_bits);
  } else if (num_items <= 2560) {
    return GpuLaunchKernel(
        SmallRadixSortPairsKernel<int64_t, TIndex, 256, 10, true>, 1, 256, 0,
        d.stream(), keys_in, keys_out, indices_in, indices_out, num_items,
        num_bits);
  }
  return GpuLaunchKernel(
      SmallRadixSortPairsKernel<int64_t, TIndex, 256, 8, true>, 1, 256, 0,
      d.stream(), keys_in, keys_out, indices_in, indices_out, num_items,
      num_bits);
}

// Returns true iff index is at the end of a segment (which is equivalent to the
// beginning of the next segment).
template <typename T, typename TIndex>
struct SegmentIndicatorFunctor {
  const T* __restrict__ sorted_input_ptr_;
  SegmentIndicatorFunctor(const T* sorted_input_ptr)
      : sorted_input_ptr_(sorted_input_ptr) {}
  __device__ bool operator()(const TIndex& i) const {
    return i > 0 && sorted_input_ptr_[i] != sorted_input_ptr_[i - 1];
  }
};

template <typename TIndex>
__global__ void ExtractFirstOccurrenceIndicesKernel(
    int64_t input_size, int64_t uniq_size,
    const TIndex* __restrict__ sorted_input_inds,
    const TIndex* __restrict__ sorted_input_unique_ids,
    TIndex* __restrict__ unique_input_inds, TIndex* __restrict__ segment_ends) {
  GPU_1D_KERNEL_LOOP(i, input_size) {
    TIndex sorted_input_unique_id = sorted_input_unique_ids[i];
    if (i == 0 || sorted_input_unique_id != sorted_input_unique_ids[i - 1]) {
      unique_input_inds[sorted_input_unique_id] = sorted_input_inds[i];
      if (segment_ends) {
        if (i == 0) {
          // First thread writes the last element.
          segment_ends[uniq_size - 1] = input_size;
        } else {
          segment_ends[sorted_input_unique_id - 1] = i;
        }
      }
    }
  }
}

// Scatters the index of the first occurrence of each unique input value to
// unique_input_inds.
// If segment_ends is not nullptr, it is filled with the end index of each
// unique value's range in the sorted input (the last element is always set
// to input_size).
template <typename TIndex>
Status ExtractFirstOccurrenceIndices(const GPUDevice& d, int64_t input_size,
                                     int64_t uniq_size,
                                     const TIndex* sorted_input_inds,
                                     const TIndex* sorted_input_unique_ids,
                                     TIndex* unique_input_inds,
                                     TIndex* segment_ends) {
  CHECK_GT(input_size, 0);  // Crash OK
  GpuLaunchConfig config = GetGpuLaunchConfig(
      input_size, d, &ExtractFirstOccurrenceIndicesKernel<TIndex>,
      /*dynamic_shared_memory_size=*/0, /*block_size_limit=*/0);
  return GpuLaunchKernel(ExtractFirstOccurrenceIndicesKernel<TIndex>,
                         config.block_count, config.thread_per_block, 0,
                         d.stream(), input_size, uniq_size, sorted_input_inds,
                         sorted_input_unique_ids, unique_input_inds,
                         segment_ends);
}

template <typename T, typename TIndex>
__global__ void GatherOutputsAndInvertPermutationKernel(
    int64_t uniq_size, const T* __restrict__ input,
    const TIndex* __restrict__ sorted_unique_input_inds,
    const TIndex* __restrict__ sorted_unique_perm,
    const TIndex* __restrict__ segment_ends, T* __restrict__ output,
    TIndex* __restrict__ inv_sorted_unique_perm, TIndex* __restrict__ count) {
  GPU_1D_KERNEL_LOOP(i, uniq_size) {
    output[i] = input[sorted_unique_input_inds[i]];
    auto j = sorted_unique_perm[i];
    inv_sorted_unique_perm[j] = i;
    if (count) {
      TIndex beg = j == 0 ? 0 : segment_ends[j - 1];
      TIndex end = segment_ends[j];
      count[i] = end - beg;
    }
  }
}

// Gathers input values using sorted_unique_input_inds, and inverts the
// permutation specified by sorted_unique_perm.
template <typename T, typename TIndex>
Status GatherOutputsAndInvertPermutation(const GPUDevice& d, int64_t uniq_size,
                                         const T* input,
                                         const TIndex* sorted_unique_input_inds,
                                         const TIndex* sorted_unique_perm,
                                         const TIndex* segment_ends, T* output,
                                         TIndex* inv_sorted_unique_perm,
                                         TIndex* count) {
  if (uniq_size == 0) return OkStatus();
  GpuLaunchConfig config = GetGpuLaunchConfig(
      uniq_size, d, &GatherOutputsAndInvertPermutationKernel<T, TIndex>,
      /*dynamic_shared_memory_size=*/0, /*block_size_limit=*/0);
  return GpuLaunchKernel(GatherOutputsAndInvertPermutationKernel<T, TIndex>,
                         config.block_count, config.thread_per_block, 0,
                         d.stream(), uniq_size, input, sorted_unique_input_inds,
                         sorted_unique_perm, segment_ends, output,
                         inv_sorted_unique_perm, count);
}

template <typename TIndex>
__global__ void LookupAndScatterUniqueIdsKernel(
    int64_t input_size, const TIndex* sorted_input_inds,
    const TIndex* __restrict__ sorted_input_unique_ids,
    const TIndex* __restrict__ inv_sorted_unique_perm,
    TIndex* __restrict__ idx) {
  GPU_1D_KERNEL_LOOP(i, input_size) {
    idx[sorted_input_inds[i]] =
        inv_sorted_unique_perm[sorted_input_unique_ids[i]];
  }
}

// Maps the values of sorted_input_unique_ids and scatters them to idx using
// sorted_input_inds.
template <typename TIndex>
Status LookupAndScatterUniqueIds(const GPUDevice& d, int64_t input_size,
                                 const TIndex* sorted_input_inds,
                                 const TIndex* sorted_input_unique_ids,
                                 const TIndex* inv_sorted_unique_perm,
                                 TIndex* idx) {
  CHECK_GT(input_size, 0);  // Crash OK
  GpuLaunchConfig config = GetGpuLaunchConfig(
      input_size, d, &LookupAndScatterUniqueIdsKernel<TIndex>,
      /*dynamic_shared_memory_size=*/0, /*block_size_limit=*/0);
  return GpuLaunchKernel(LookupAndScatterUniqueIdsKernel<TIndex>,
                         config.block_count, config.thread_per_block, 0,
                         d.stream(), input_size, sorted_input_inds,
                         sorted_input_unique_ids, inv_sorted_unique_perm, idx);
}

// Fuses the post-sort stages for the small-input case. The first sort and
// prefix scan still run before the host callback because TensorFlow needs
// uniq_size to allocate dynamically shaped outputs. Once uniq_size is known,
// one block can perform all remaining work and keep the inverse permutation in
// unique_input_inds after its first-appearance indices have been consumed.
template <typename T, typename TIndex, int ITEMS_PER_THREAD>
__global__ void FusedSmallUniquePostProcessKernel(
    int64_t input_size, int64_t uniq_size, const T* __restrict__ input,
    const TIndex* __restrict__ sorted_input_inds,
    const TIndex* __restrict__ sorted_input_unique_ids,
    TIndex* __restrict__ unique_input_inds,
    TIndex* __restrict__ segment_ends, T* __restrict__ output,
    TIndex* __restrict__ idx, TIndex* __restrict__ count, int end_bit) {
  constexpr int BLOCK_THREADS = 256;
  using BlockSort =
      cub::BlockRadixSort<TIndex, BLOCK_THREADS, ITEMS_PER_THREAD, TIndex, 6>;

  __shared__ typename BlockSort::TempStorage temp_storage;

  TIndex keys[ITEMS_PER_THREAD];
  TIndex values[ITEMS_PER_THREAD];

  // Build first-occurrence indices and segment ends directly from the prefix
  // scan output. Every segment boundary is owned by exactly one thread.
  for (int64_t i = threadIdx.x; i < input_size; i += BLOCK_THREADS) {
    const TIndex unique_id = sorted_input_unique_ids[i];
    if (i == 0 || unique_id != sorted_input_unique_ids[i - 1]) {
      unique_input_inds[unique_id] = sorted_input_inds[i];
      if (segment_ends != nullptr) {
        if (i == 0) {
          segment_ends[uniq_size - 1] = static_cast<TIndex>(input_size);
        } else {
          segment_ends[unique_id - 1] = static_cast<TIndex>(i);
        }
      }
    }
  }
  __syncthreads();

  // Sort first-occurrence indices to restore TensorFlow's first-appearance
  // output order. The sentinel is input_size, so it remains after all real
  // indices even when input_size is a power of two.
  const int linear_tid = threadIdx.x;
#pragma unroll
  for (int ITEM = 0; ITEM < ITEMS_PER_THREAD; ++ITEM) {
    const int pos = linear_tid * ITEMS_PER_THREAD + ITEM;
    keys[ITEM] = pos < uniq_size ? unique_input_inds[pos]
                                 : static_cast<TIndex>(input_size);
    values[ITEM] = pos < uniq_size ? static_cast<TIndex>(pos)
                                   : static_cast<TIndex>(0);
  }

  BlockSort(temp_storage).Sort(keys, values, /*begin_bit=*/0, end_bit);
  __syncthreads();

  // Produce outputs and overwrite unique_input_inds with the inverse
  // permutation needed by the final idx scatter.
#pragma unroll
  for (int ITEM = 0; ITEM < ITEMS_PER_THREAD; ++ITEM) {
    const int pos = linear_tid * ITEMS_PER_THREAD + ITEM;
    if (pos < uniq_size) {
      const TIndex unique_id = values[ITEM];
      const TIndex input_index = keys[ITEM];
      output[pos] = input[input_index];
      unique_input_inds[unique_id] = static_cast<TIndex>(pos);
      if (count != nullptr) {
        const TIndex begin = unique_id == 0 ? static_cast<TIndex>(0)
                                            : segment_ends[unique_id - 1];
        count[pos] = segment_ends[unique_id] - begin;
      }
    }
  }
  __syncthreads();

  // Scatter the output-order IDs back to the original input positions.
  for (int64_t i = threadIdx.x; i < input_size; i += BLOCK_THREADS) {
    idx[sorted_input_inds[i]] =
        unique_input_inds[sorted_input_unique_ids[i]];
  }
}

// Keep the single-block post-process for medium inputs with a small number of
// unique values. The sort is bounded by uniq_size; the input-sized loops are
// still cheap up to this limit and avoid several launch/temporary-buffer costs.
constexpr int kFusedUniqueInputMaxItems = 8192;

template <typename T, typename TIndex>
Status FusedSmallUniquePostProcess(
    const GPUDevice& d, int64_t input_size, int64_t uniq_size,
    const T* input, const TIndex* sorted_input_inds,
  const TIndex* sorted_input_unique_ids, TIndex* unique_input_inds,
  TIndex* segment_ends, T* output, TIndex* idx, TIndex* count) {
  if (input_size <= 0 || uniq_size <= 0) return OkStatus();
  CHECK_LE(input_size, kFusedUniqueInputMaxItems);
  CHECK_LE(uniq_size, 2048);
  const int end_bit = Log2Ceiling(input_size + 1);
  constexpr int BLOCK_THREADS = 256;
  if (uniq_size <= 1 * BLOCK_THREADS) {
    return GpuLaunchKernel(
        FusedSmallUniquePostProcessKernel<T, TIndex, 1>, 1, BLOCK_THREADS, 0,
        d.stream(), input_size, uniq_size, input, sorted_input_inds,
        sorted_input_unique_ids, unique_input_inds, segment_ends, output, idx,
        count, end_bit);
  } else if (uniq_size <= 2 * BLOCK_THREADS) {
    return GpuLaunchKernel(
        FusedSmallUniquePostProcessKernel<T, TIndex, 2>, 1, BLOCK_THREADS, 0,
        d.stream(), input_size, uniq_size, input, sorted_input_inds,
        sorted_input_unique_ids, unique_input_inds, segment_ends, output, idx,
        count, end_bit);
  } else if (uniq_size <= 4 * BLOCK_THREADS) {
    return GpuLaunchKernel(
        FusedSmallUniquePostProcessKernel<T, TIndex, 4>, 1, BLOCK_THREADS, 0,
        d.stream(), input_size, uniq_size, input, sorted_input_inds,
        sorted_input_unique_ids, unique_input_inds, segment_ends, output, idx,
        count, end_bit);
  } else {
    return GpuLaunchKernel(
        FusedSmallUniquePostProcessKernel<T, TIndex, 8>, 1, BLOCK_THREADS, 0,
        d.stream(), input_size, uniq_size, input, sorted_input_inds,
        sorted_input_unique_ids, unique_input_inds, segment_ends, output, idx,
        count, end_bit);
  }
}

template <typename T, typename TIndex>
__global__ void UniqueSingleValueKernel(int64_t input_size,
                                        const T* __restrict__ input,
                                        T* __restrict__ output,
                                        TIndex* __restrict__ idx,
                                        TIndex* __restrict__ count) {
  if (threadIdx.x == 0) {
    output[0] = input[0];
    if (count != nullptr) count[0] = static_cast<TIndex>(input_size);
  }
  for (int64_t i = threadIdx.x; i < input_size; i += blockDim.x) {
    idx[i] = static_cast<TIndex>(0);
  }
}

template <typename T, typename TIndex>
Status UniqueSingleValue(const GPUDevice& d, int64_t input_size,
                         const T* input, T* output, TIndex* idx,
                         TIndex* count) {
  return GpuLaunchKernel(UniqueSingleValueKernel<T, TIndex>, 1, 256, 0,
                         d.stream(), input_size, input, output, idx, count);
}

template <typename T, typename TIndex>
__global__ void UniqueAllUniqueKernel(int64_t input_size,
                                      const T* __restrict__ input,
                                      T* __restrict__ output,
                                      TIndex* __restrict__ idx,
                                      TIndex* __restrict__ count) {
  GPU_1D_KERNEL_LOOP(i, input_size) {
    output[i] = input[i];
    idx[i] = static_cast<TIndex>(i);
    if (count != nullptr) count[i] = static_cast<TIndex>(1);
  }
}

template <typename T, typename TIndex>
Status UniqueAllUnique(const GPUDevice& d, int64_t input_size,
                       const T* input, T* output, TIndex* idx,
                       TIndex* count) {
  GpuLaunchConfig config = GetGpuLaunchConfig(
      input_size, d, &UniqueAllUniqueKernel<T, TIndex>,
      /*dynamic_shared_memory_size=*/0, /*block_size_limit=*/0);
  return GpuLaunchKernel(UniqueAllUniqueKernel<T, TIndex>, config.block_count,
                         config.thread_per_block, 0, d.stream(), input_size,
                         input, output, idx, count);
}

}  // namespace unique_op_gpu

// This only supports Unique[WithCounts], not Unique[WithCounts]V2.
template <typename T, typename TIndex>
class UniqueOpGPU : public AsyncOpKernel {
 public:
  explicit UniqueOpGPU(OpKernelConstruction* context)
      : AsyncOpKernel(context) {}

  template <typename U>
  void AllocateTemp(OpKernelContext* context, int64_t size, Tensor* tensor,
                    U** tensor_data, DoneCallback done) const {
    OP_REQUIRES_OK_ASYNC(context,
                         context->allocate_temp(DataTypeToEnum<U>::value,
                                                TensorShape({size}), tensor),
                         done);
    *tensor_data = tensor->flat<U>().data();
  }

  void ComputeAsync(OpKernelContext* context, DoneCallback done) override {
    const Tensor& input = context->input(0);
    // TODO(dga):  Make unique polymorphic for returning int32 and int64
    // vectors to support large tensors.
    OP_REQUIRES_ASYNC(context,
                      input.NumElements() <= std::numeric_limits<int32>::max(),
                      errors::InvalidArgument(
                          "unique does not support input tensors larger than ",
                          std::numeric_limits<int32>::max(), " elements"),
                      done);

    OP_REQUIRES_ASYNC(context, TensorShapeUtils::IsVector(input.shape()),
                      errors::InvalidArgument("unique expects a 1D vector."),
                      done);

    se::Stream* stream = context->op_device_context()->stream();
    OP_REQUIRES_ASYNC(context, stream,
                      errors::Internal("No GPU stream available."), done);

    int64_t input_size = input.NumElements();
    bool has_count_output = num_outputs() > 2;
    if (input_size == 0) {
      // Early exit for trivial case.
      Tensor* t = nullptr;
      OP_REQUIRES_OK_ASYNC(
          context, context->allocate_output(0, TensorShape({0}), &t), done);
      OP_REQUIRES_OK_ASYNC(
          context, context->allocate_output(1, TensorShape({0}), &t), done);
      if (has_count_output) {
        OP_REQUIRES_OK_ASYNC(
            context, context->allocate_output(2, TensorShape({0}), &t), done);
      }
      done();
      return;
    }

    if (input_size == 1) {
      Tensor* output = nullptr;
      OP_REQUIRES_OK_ASYNC(
          context, context->allocate_output(0, TensorShape({1}), &output),
          done);
      T* output_ptr = output->flat<T>().data();

      Tensor* idx = nullptr;
      OP_REQUIRES_OK_ASYNC(
          context, context->allocate_output(1, TensorShape({1}), &idx), done);

      TIndex* count_ptr = nullptr;
      if (has_count_output) {
        Tensor* count = nullptr;
        OP_REQUIRES_OK_ASYNC(
            context, context->allocate_output(2, TensorShape({1}), &count),
            done);
        count_ptr = count->flat<TIndex>().data();
      }

      OP_REQUIRES_OK_ASYNC(
          context,
          unique_op_gpu::UniqueSingleValue(
              context->eigen_gpu_device(), input_size, input.flat<T>().data(),
              output_ptr, idx->flat<TIndex>().data(), count_ptr),
          done);
      done();
      return;
    }

    // The algorithm implemented here is as follows:
    // input = [3, 5, 3, 4, 1, 4, 9, 8, 6, 3, 5, 7, 8, 8, 4, 6, 4, 2, 5, 6]
    // 1) Sort the input to group equal values together in segments.
    //      sorted_input, sorted_input_inds = sort(input)
    // sorted_input:
    //   [1, 2, 3, 3, 3, 4, 4, 4, 4, 5, 5, 5, 6, 6, 6, 7, 8, 8, 8, 9]
    // sorted_input_inds:
    //   [4, 17, 0, 2, 9, 3, 5, 14, 16, 1, 10, 18, 8, 15, 19, 11, 7, 12, 13, 6]
    // 2) Identify the boundaries between segments and use prefix sum to
    //    compute the unique ID for each sorted value.
    //      sorted_input_unique_ids = prefix_sum(indicator(sorted_input))
    // indicator(sorted_input):
    //   [0, 1, 1, 0, 0, 1, 0, 0, 0, 1, 0, 0, 1, 0, 0, 1, 1, 0, 0, 1]
    // sorted_input_unique_ids:
    //   [0, 1, 2, 2, 2, 3, 3, 3, 3, 4, 4, 4, 5, 5, 5, 6, 7, 7, 7, 8]
    // 3) Extract the input index of the first occurrence of each unique value.
    //    If counts are required, also extract the end index of each segment.
    //      unique_input_inds[sorted_input_unique_ids] =
    //          sorted_input_inds (@ indicator)
    //      segment_ends[sorted_input_unique_ids[i] - 1] = i (@ indicator)
    // unique_input_inds: [4, 17, 0, 3, 1, 8, 11, 7, 6]
    // segment_ends: [1, 2, 5, 9, 12, 15, 16, 19, 20]
    // 4) Sort the extracted unique input indices to put them in order of
    //    first appearance.
    //      sorted_unique_input_inds, sorted_unique_perm =
    //          sort(unique_input_inds)
    // sorted_unique_input_inds: [0, 1, 3, 4, 6, 7, 8, 11, 17]
    // sorted_unique_perm: [2, 4, 3, 0, 8, 7, 5, 6, 1]
    // 5) Gather the sorted unique input values to produce output, and invert
    //    the second sort permutation to produce an inverse ID mapping. If
    //    counts are required, also take the adjacent difference between
    //    segment_ends indices to produce counts.
    //      output = input[sorted_unique_input_inds]
    //      inv_sorted_unique_perm[sorted_unique_perm[i]] = i
    //      counts = adjacent_difference(segment_ends)
    // output: [3, 5, 4, 1, 9, 8, 6, 7, 2]
    // inv_sorted_unique_perm: [3, 8, 0, 2, 1, 6, 7, 5, 4]
    // counts: [3, 3, 4, 1, 1, 3, 3, 1, 1]
    // 6) Look up unique IDs via the inverse ID mapping and scatter them using
    //    the original sort permutation to produce the indices output.
    //      idx[sorted_input_inds] =
    //          inv_sorted_unique_perm[sorted_input_unique_ids]
    // idx: [0, 1, 0, 2, 3, 2, 4, 5, 6, 0, 1, 7, 5, 5, 2, 6, 2, 8, 1, 6]

    Tensor sorted_input_inds;
    TIndex* sorted_input_inds_ptr = nullptr;
    AllocateTemp(context, input_size, &sorted_input_inds,
                 &sorted_input_inds_ptr, done);
    if (!context->status().ok()) return;

    Tensor sorted_input;
    T* sorted_input_ptr = nullptr;
    AllocateTemp(context, input_size, &sorted_input, &sorted_input_ptr, done);
    if (!context->status().ok()) return;

    const T* input_ptr = input.flat<T>().data();
    // Small-N fast path: single-block radix sort whose capacity matches the
    // input size, avoiding cub's fixed 4864-item virtual tile.  Enabled for
    // integral and floating-point keys (float/double; Eigen::half and
    // bfloat16 are class types, so is_floating_point is false and they stay
    // on the original GpuRadixSort path).
    if constexpr (std::is_same<T, int64_t>::value) {
      // Embedding IDs are commonly non-negative int64 values that fit in
      // 32 bits. SmallInt64RadixSortPairs detects that case in the block and
      // avoids the unnecessary high 32-bit radix passes.
      if (input_size <= 2560) {
        OP_REQUIRES_OK_ASYNC(
            context,
            unique_op_gpu::SmallInt64RadixSortPairs(
                context->eigen_gpu_device(), input_size, input_ptr,
                sorted_input_ptr, static_cast<const TIndex*>(nullptr),
                sorted_input_inds_ptr),
            done);
      } else {
        OP_REQUIRES_OK_ASYNC(
            context,
            GpuRadixSort(context, input_size, /*keys_in=*/input_ptr,
                         /*keys_out=*/sorted_input_ptr,
                         /*indices_in=*/static_cast<const TIndex*>(nullptr),
                         /*indices_out=*/sorted_input_inds_ptr),
            done);
      }
    } else if constexpr (std::is_integral<T>::value ||
                         std::is_floating_point<T>::value) {
      // Small-N fast path is most effective for narrow (<=4-byte) keys.
      // 64-bit keys (int64/fp64) need 11 radix passes at RADIX_BITS=6 and the
      // single-block sort loses to cub's multi-block sort beyond a few
      // hundred items, so keep the small-path threshold tight for them.
      constexpr int kSmallRadixMaxItems = sizeof(T) <= 4 ? 2048 : 256;
      if (input_size <= kSmallRadixMaxItems) {
        OP_REQUIRES_OK_ASYNC(
            context,
            unique_op_gpu::SmallRadixSortPairs(
                context->eigen_gpu_device(), input_size, input_ptr,
                sorted_input_ptr, static_cast<const TIndex*>(nullptr),
                sorted_input_inds_ptr),
            done);
      } else {
        OP_REQUIRES_OK_ASYNC(
            context,
            GpuRadixSort(context, input_size, /*keys_in=*/input_ptr,
                         /*keys_out=*/sorted_input_ptr,
                         /*indices_in=*/static_cast<const TIndex*>(nullptr),
                         /*indices_out=*/sorted_input_inds_ptr),
            done);
      }
    } else {
      OP_REQUIRES_OK_ASYNC(
          context,
          GpuRadixSort(context, input_size, /*keys_in=*/input_ptr,
                       /*keys_out=*/sorted_input_ptr,
                       /*indices_in=*/static_cast<const TIndex*>(nullptr),
                       /*indices_out=*/sorted_input_inds_ptr),
          done);
    }

    using namespace unique_op_gpu;

    // Create a fancy input iterator to indicate segment boundaries.
    gpuprim::CountingInputIterator<TIndex> counting_iter(0);
    gpuprim::TransformInputIterator<TIndex, SegmentIndicatorFunctor<T, TIndex>,
                                    gpuprim::CountingInputIterator<TIndex>>
        segment_indicator_iter(counting_iter, {sorted_input_ptr});

    Tensor sorted_input_unique_ids;
    TIndex* sorted_input_unique_ids_ptr = nullptr;
    AllocateTemp(context, input_size, &sorted_input_unique_ids,
                 &sorted_input_unique_ids_ptr, done);
    if (!context->status().ok()) return;

    OP_REQUIRES_OK_ASYNC(
        context,
        GpuInclusivePrefixSum(context, input_size, segment_indicator_iter,
                              sorted_input_unique_ids_ptr),
        done);

    // Copy the last element of sorted_input_unique_ids back to the host to
    // obtain uniq_size.
    ScratchSpace<TIndex> last_idx_host(context, 1, /*on_host=*/true);
    OP_REQUIRES_ASYNC(
        context,
        stream
            ->ThenMemcpy(last_idx_host.mutable_data(),
                         se::DeviceMemoryBase(
                             const_cast<TIndex*>(sorted_input_unique_ids_ptr) +
                                 (input_size - 1),
                             sizeof(*last_idx_host.data())),
                         sizeof(*last_idx_host.data()))
            .ok(),
        errors::Internal("Failed to copy last_idx to host"), done);

    auto async_finish_computation = [this, context, input, input_size, sorted_input,
                                    sorted_input_inds, sorted_input_inds_ptr,
                                    sorted_input_unique_ids, sorted_input_unique_ids_ptr,
                                    last_idx_host, has_count_output, done]() -> void {
      auto stream = context->op_device_context()->stream();
      const GPUDevice& device = context->eigen_gpu_device();
      const T* input_ptr = input.flat<T>().data();
      // Keep the sorted keys alive until the stream has completed the prefix
      // sum that reads sorted_input_ptr before this callback.
      (void)sorted_input;
      int64 uniq_size = (*last_idx_host.data()) + 1;

      se::gpu::ScopedActivateExecutorContext scoped_activation{
          stream->parent()};

      // Once uniq_size is known, these two cases need no second sort or
      // permutation machinery. Keep the fast paths after the host callback so
      // output shapes remain dynamically correct.
      if (uniq_size == 1 || uniq_size == input_size) {
        Tensor* output = nullptr;
        OP_REQUIRES_OK_ASYNC(
            context,
            context->allocate_output(0, TensorShape({uniq_size}), &output),
            done);
        T* output_ptr = output->flat<T>().data();

        Tensor* idx = nullptr;
        OP_REQUIRES_OK_ASYNC(
            context,
            context->allocate_output(1, TensorShape({input_size}), &idx),
            done);

        TIndex* count_ptr = nullptr;
        if (has_count_output) {
          Tensor* count = nullptr;
          OP_REQUIRES_OK_ASYNC(
              context,
              context->allocate_output(2, TensorShape({uniq_size}), &count),
              done);
          count_ptr = count->flat<TIndex>().data();
        }

        Status fast_path_status = OkStatus();
        if (uniq_size == 1) {
          fast_path_status = unique_op_gpu::UniqueSingleValue(
              device, input_size, input_ptr, output_ptr,
              idx->flat<TIndex>().data(), count_ptr);
        } else {
          fast_path_status = unique_op_gpu::UniqueAllUnique(
              device, input_size, input_ptr, output_ptr,
              idx->flat<TIndex>().data(), count_ptr);
        }
        OP_REQUIRES_OK_ASYNC(context, fast_path_status, done);
        done();
        return;
      }

      Tensor unique_input_inds;
      TIndex* unique_input_inds_ptr = nullptr;
      AllocateTemp(context, uniq_size, &unique_input_inds,
                   &unique_input_inds_ptr, done);
      if (!context->status().ok()) return;

      Tensor segment_ends;
      TIndex* segment_ends_ptr = nullptr;
      if (has_count_output) {
        AllocateTemp(context, uniq_size, &segment_ends, &segment_ends_ptr,
                     done);
        if (!context->status().ok()) return;
      }

      // For the common small-input case, fuse extraction, the second sort,
      // output/count construction, permutation inversion, and idx scatter.
      // This keeps the dynamic-shape host callback but removes five follow-up
      // kernel launches and their intermediate tensors.
      if (input_size <= unique_op_gpu::kFusedUniqueInputMaxItems &&
          uniq_size <= 2048) {
        Tensor* output = nullptr;
        OP_REQUIRES_OK_ASYNC(
            context, context->allocate_output(0, TensorShape({uniq_size}),
                                               &output),
            done);
        T* output_ptr = output->flat<T>().data();

        TIndex* count_ptr = nullptr;
        if (has_count_output) {
          Tensor* count = nullptr;
          OP_REQUIRES_OK_ASYNC(
              context,
              context->allocate_output(2, TensorShape({uniq_size}), &count),
              done);
          count_ptr = count->flat<TIndex>().data();
        }

        Tensor* idx = nullptr;
        OP_REQUIRES_OK_ASYNC(
            context,
            context->allocate_output(1, TensorShape({input_size}), &idx),
            done);

        OP_REQUIRES_OK_ASYNC(
            context,
            unique_op_gpu::FusedSmallUniquePostProcess(
                device, input_size, uniq_size, input_ptr,
                sorted_input_inds_ptr, sorted_input_unique_ids_ptr,
                unique_input_inds_ptr, segment_ends_ptr, output_ptr,
                idx->flat<TIndex>().data(), count_ptr),
            done);
        done();
        return;
      }

      OP_REQUIRES_OK_ASYNC(
          context,
          ExtractFirstOccurrenceIndices(
              device, input_size, uniq_size, sorted_input_inds_ptr,
              sorted_input_unique_ids_ptr, unique_input_inds_ptr,
              segment_ends_ptr),
          done);

      Tensor sorted_unique_input_inds;
      TIndex* sorted_unique_input_inds_ptr = nullptr;
      AllocateTemp(context, uniq_size, &sorted_unique_input_inds,
                   &sorted_unique_input_inds_ptr, done);
      if (!context->status().ok()) return;

      Tensor sorted_unique_perm;
      TIndex* sorted_unique_perm_ptr = nullptr;
      AllocateTemp(context, uniq_size, &sorted_unique_perm,
                   &sorted_unique_perm_ptr, done);
      if (!context->status().ok()) return;

      // Sort by input index so that output is in order of appearance.
      if constexpr (std::is_integral<TIndex>::value) {
        if (uniq_size <= 2048) {
          if constexpr (std::is_same<TIndex, int64_t>::value) {
            OP_REQUIRES_OK_ASYNC(
                context,
                unique_op_gpu::SmallInt64RadixSortPairs(
                    device, uniq_size, unique_input_inds_ptr,
                    sorted_unique_input_inds_ptr,
                    static_cast<const TIndex*>(nullptr),
                    sorted_unique_perm_ptr,
                    /*num_bits=*/Log2Ceiling(input_size + 1)),
                done);
          } else {
            OP_REQUIRES_OK_ASYNC(
                context,
                unique_op_gpu::SmallRadixSortPairs(
                    device, uniq_size, unique_input_inds_ptr,
                    sorted_unique_input_inds_ptr,
                    static_cast<const TIndex*>(nullptr),
                    sorted_unique_perm_ptr,
                    /*num_bits=*/Log2Ceiling(input_size + 1)),
                done);
          }
        } else {
          OP_REQUIRES_OK_ASYNC(
              context,
              GpuRadixSort(context, uniq_size,
                           /*keys_in=*/unique_input_inds_ptr,
                           /*keys_out=*/sorted_unique_input_inds_ptr,
                           /*indices_in=*/static_cast<const TIndex*>(nullptr),
                           /*indices_out=*/sorted_unique_perm_ptr,
                           /*num_bits=*/Log2Ceiling(input_size + 1)),
              done);
        }
      } else {
        OP_REQUIRES_OK_ASYNC(
            context,
            GpuRadixSort(context, uniq_size,
                         /*keys_in=*/unique_input_inds_ptr,
                         /*keys_out=*/sorted_unique_input_inds_ptr,
                         /*indices_in=*/static_cast<const TIndex*>(nullptr),
                         /*indices_out=*/sorted_unique_perm_ptr,
                         /*num_bits=*/Log2Ceiling(input_size + 1)),
             done);
      }

      Tensor* output = nullptr;
      OP_REQUIRES_OK_ASYNC(
          context,
          context->allocate_output(0, TensorShape({uniq_size}), &output), done);
      T* output_ptr = output->flat<T>().data();

      Tensor inv_sorted_unique_perm;
      TIndex* inv_sorted_unique_perm_ptr = nullptr;
      AllocateTemp(context, uniq_size, &inv_sorted_unique_perm,
                   &inv_sorted_unique_perm_ptr, done);
      if (!context->status().ok()) return;

      TIndex* count_ptr = nullptr;
      if (has_count_output) {
        Tensor* count = nullptr;
        OP_REQUIRES_OK_ASYNC(
            context,
            context->allocate_output(2, TensorShape({uniq_size}), &count),
            done);
        count_ptr = count->flat<TIndex>().data();
      }

      // Compute output and counts (if necessary).
      OP_REQUIRES_OK_ASYNC(
          context,
          GatherOutputsAndInvertPermutation(
              device, uniq_size, input_ptr, sorted_unique_input_inds_ptr,
              sorted_unique_perm_ptr, segment_ends_ptr, output_ptr,
              inv_sorted_unique_perm_ptr, count_ptr),
          done);

      Tensor* idx = nullptr;
      OP_REQUIRES_OK_ASYNC(
          context, context->allocate_output(1, TensorShape({input_size}), &idx),
          done);
      TIndex* idx_ptr = idx->flat<TIndex>().data();

      // Compute indices output.
      OP_REQUIRES_OK_ASYNC(
          context,
          LookupAndScatterUniqueIds(device, input_size, sorted_input_inds_ptr,
                                    sorted_input_unique_ids_ptr,
                                    inv_sorted_unique_perm_ptr, idx_ptr),
          done);

      auto async_done =
          [input, sorted_input, sorted_input_inds, sorted_input_unique_ids,
           unique_input_inds, segment_ends, sorted_unique_input_inds,
           sorted_unique_perm, inv_sorted_unique_perm, done]() -> void {
            (void)input;
            (void)sorted_input;
            (void)sorted_input_inds;
            (void)sorted_input_unique_ids;
            (void)unique_input_inds;
            (void)segment_ends;
            (void)sorted_unique_input_inds;
            (void)sorted_unique_perm;
            (void)inv_sorted_unique_perm;
            done();
          };
      context->device()
          ->tensorflow_accelerator_device_info()
          ->event_mgr->ThenExecute(stream, async_done);
    };

    context->device()
        ->tensorflow_accelerator_device_info()
        ->event_mgr->ThenExecute(stream, async_finish_computation);
  }
};

}  // end namespace tensorflow

#endif  // GOOGLE_CUDA

#endif  // TENSORFLOW_CORE_KERNELS_UNIQUE_OP_GPU_CU_H_
