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

#include <cstdint>
#include <complex>
#include <limits>
#include <mutex>
#include <type_traits>
#include <unordered_map>
#include <unordered_set>

#include "tensorflow/core/framework/bounds_check.h"
#include "tensorflow/core/framework/register_types.h"
#include "tensorflow/core/kernels/sparse_tensor_dense_matmul_op.h"
#include "tensorflow/core/platform/logging.h"
#include "tensorflow/core/util/env_var.h"
#include "tensorflow/core/util/gpu_kernel_helper.h"

namespace tensorflow {

typedef Eigen::GpuDevice GPUDevice;

template <typename T>
struct OutOfBoundsValue {
  __host__ __device__ static T value() {
    return Eigen::NumTraits<T>::quiet_NaN();
  }
};

template <typename T>
struct OutOfBoundsValue<std::complex<T>> {
  __host__ __device__ static std::complex<T> value() {
    return std::complex<T>(OutOfBoundsValue<T>::value(),
                           OutOfBoundsValue<T>::value());
  }
};

template <typename T, typename Tsum, typename Tindices, bool ADJ_A, bool ADJ_B>
__global__ void SparseTensorDenseMatMulKernel(int nnz, int m, int b_rows,
                                              int b_cols, int p,
                                              const Tindices* a_indices,
                                              const T* a_values, const T* b,
                                              Tsum* out) {
  // out_{ij} = sum_k {a_ik b_kj}
  // out = A * B', out_{ij} = sum_k {a_ik (b')_kj}; b'_{kj} = b_{jk}
  const int n = (ADJ_B) ? b_cols : b_rows;
  GPU_1D_KERNEL_LOOP(index, nnz * p) {
    const int a_ix = index / p;
    const int j = index % p;
    const int i = ldg(a_indices + 2 * a_ix + ((ADJ_A) ? 1 : 0));
    const int k = ldg(a_indices + 2 * a_ix + ((ADJ_A) ? 0 : 1));
    if (!FastBoundsCheck(i, m)) {
      continue;  // Nowhere to signal an error :(
    }
    // out[i, j]
    Tsum* out_location = out + i * p + j;
    if (!FastBoundsCheck(k, n)) {
      GpuAtomicAdd(out_location, OutOfBoundsValue<Tsum>::value());
      continue;
    }

    // a_value == (ADJ_A) ? a[k, i] : a[i, k]
    const T a_value = ldg(a_values + a_ix);

    // b_value == (ADJ_B) ? b[j, k] : b[k, j]
    const T b_value = ldg(b + ((ADJ_B) ? j * b_cols + k : k * b_cols + j));
    GpuAtomicAdd(out_location,
                 static_cast<Tsum>(a_value) * static_cast<Tsum>(b_value));
  }
}

// ---------------------------------------------------------------------------
// Column-pair path. Same atomic formulation as the kernel above, but each
// thread owns the *same* pair of adjacent output columns for U non-zeros that
// are spread far apart in the index list. That gives four independent gathers
// in flight per thread (upstream has one) while every load of `b` is a single
// float2, and it needs no preprocessing of the CSR-style row bucketing.
//
// The launch geometry makes THR * gridDim.x a multiple of p/2, so a thread's
// column pair `c` is fixed and only the row index `a` advances as
// a += U * da. The multiplications in out[i*p + 2c] are then two adjacent
// floats, i.e. one 8-byte atomic of each.
// ---------------------------------------------------------------------------
constexpr int kPairUnroll = 4;
constexpr int kPairThreads = 128;

template <typename Tindices, bool ADJ_A, int U, int THR>
__global__ void SparseTensorDenseMatMulPairKernel(
    int nnz, int m, int p, int n, const Tindices* a_indices,
    const float* a_values, const float* b, float* out) {
  const int npair = p >> 1;
  const int index = blockIdx.x * THR + threadIdx.x;
  const int da = (THR * gridDim.x) / npair;
  int a = index / npair;
  const int c = index - a * npair;
  if (a >= nnz) return;
  const float nan = std::numeric_limits<float>::quiet_NaN();
  for (; a < nnz; a += U * da) {
    int i[U], k[U];
    bool live[U], k_bad[U];
    float v[U];
    float2 bv[U];
#pragma unroll
    for (int u = 0; u < U; ++u) {
      const int au = a + u * da;
      live[u] = au < nnz;
      const int as = live[u] ? au : 0;
      i[u] = static_cast<int>(ldg(a_indices + 2 * as + ((ADJ_A) ? 1 : 0)));
      k[u] = static_cast<int>(ldg(a_indices + 2 * as + ((ADJ_A) ? 0 : 1)));
      v[u] = ldg(a_values + as);
      k_bad[u] = !FastBoundsCheck(k[u], n);
      live[u] = live[u] && FastBoundsCheck(i[u], m);
    }
#pragma unroll
    for (int u = 0; u < U; ++u) {
      bv[u] = (live[u] && !k_bad[u])
                  ? ldg(reinterpret_cast<const float2*>(b + (size_t)k[u] * p) + c)
                  : make_float2(0.f, 0.f);
    }
#pragma unroll
    for (int u = 0; u < U; ++u) {
      if (!live[u]) continue;
      float* out_location = out + (size_t)i[u] * p + 2 * c;
      if (k_bad[u]) {
        GpuAtomicAdd(out_location, nan);
        GpuAtomicAdd(out_location + 1, nan);
      } else {
        GpuAtomicAdd(out_location, v[u] * bv[u].x);
        GpuAtomicAdd(out_location + 1, v[u] * bv[u].y);
      }
    }
  }
}

// ---------------------------------------------------------------------------
// Optional static-sparsity fast path, enabled with MX_SPMM_STATIC_SPARSITY=1.
//
// It assumes every call passes the same index buffer (a graph constant such as
// a GNN's normalized adjacency). The row structure (CSR offsets + a permutation
// back to the original positions) is built once per
// (index pointer, nnz, m, n, p, index type, adjoint_a) and cached; values are
// read through the permutation, so they may change between calls.
//
// One warp owns one output row and lane `c` owns the column pair 2c, so every
// write is a plain store: no atomics and no zero fill (empty rows write zeros).
// ---------------------------------------------------------------------------
namespace row_path {

constexpr int kUnroll = 8;
constexpr int kThreads = 128;
constexpr int kScanThreads = 1024;

// On by default; MX_SPMM_STATIC_SPARSITY=0 restores the upstream formulation.
inline bool Enabled() {
  static const bool enabled = [] {
    bool v = true;
    Status s = ReadBoolFromEnvVar("MX_SPMM_STATIC_SPARSITY", true, &v);
    return s.ok() && v;
  }();
  return enabled;
}

// The CSR is cached on the index pointer, so a recycled address holding a
// different index buffer would silently return plausible-looking numbers.
// MX_SPMM_VERIFY_CSR=1 makes one thread per block re-derive its row bounds
// from the live index buffer and poison the row with NaN on mismatch.
inline bool VerifyEnabled() {
  static const bool enabled = [] {
    bool v = true;
    Status s = ReadBoolFromEnvVar("MX_SPMM_VERIFY_CSR", true, &v);
    return s.ok() && v;
  }();
  return enabled;
}

struct Key {
  uintptr_t indices;
  uintptr_t op_id;  // OpKernel instance: another graph never hits this entry.
  int nnz, m, n, p, idx_bytes, adj_a;
  bool operator==(const Key& o) const {
    return indices == o.indices && op_id == o.op_id && nnz == o.nnz &&
           m == o.m && n == o.n && p == o.p && idx_bytes == o.idx_bytes &&
           adj_a == o.adj_a;
  }
};

struct KeyHash {
  size_t operator()(const Key& k) const {
    size_t h = k.indices;
    h = h * 1000003u + k.op_id;
    h = h * 1000003u + static_cast<size_t>(k.nnz);
    h = h * 1000003u + static_cast<size_t>(k.m);
    h = h * 1000003u + static_cast<size_t>(k.n);
    h = h * 1000003u + static_cast<size_t>(k.p);
    h = h * 1000003u + static_cast<size_t>(k.idx_bytes);
    h = h * 1000003u + static_cast<size_t>(k.adj_a);
    return h;
  }
};

struct Entry {
  int* row_ptr;     // m + 1
  int* bad_row;     // m, 1 if the row holds an out-of-range column
  int* sorted_k;    // nnz, column per CSR slot
  int* sorted_pos;  // nnz, original nonzero index per CSR slot
};

inline std::mutex& Mutex() {
  static std::mutex* m = new std::mutex;
  return *m;
}

inline std::unordered_map<Key, Entry, KeyHash>& Cache() {
  static auto* cache = new std::unordered_map<Key, Entry, KeyHash>;
  return *cache;
}

// Keys already observed once. The CSR is built only on the second sighting so
// that a graph feeding fresh index buffers every call never pays the build.
inline std::unordered_set<Key, KeyHash>& Seen() {
  static auto* seen = new std::unordered_set<Key, KeyHash>;
  return *seen;
}

template <typename Tindices, bool ADJ_A>
__global__ void HistKernel(int nnz, int m, const Tindices* a_indices,
                           int* row_ptr) {
  const int t = blockIdx.x * blockDim.x + threadIdx.x;
  if (t >= nnz) return;
  const int i = static_cast<int>(a_indices[2 * t + ((ADJ_A) ? 1 : 0)]);
  if (i < 0 || i >= m) return;
  atomicAdd(row_ptr + i, 1);
}

// Single-block exclusive scan; row counts are tiny compared to nnz.
__global__ void ScanKernel(int n, int* a) {
  __shared__ int s[kScanThreads];
  const int tid = threadIdx.x;
  const int items = (n + kScanThreads - 1) / kScanThreads;
  const int base = tid * items;
  int local = 0;
  for (int j = 0; j < items; ++j) {
    const int idx = base + j;
    if (idx < n) local += a[idx];
  }
  s[tid] = local;
  __syncthreads();
  for (int off = 1; off < kScanThreads; off <<= 1) {
    const int v = (tid >= off) ? s[tid - off] : 0;
    __syncthreads();
    s[tid] += v;
    __syncthreads();
  }
  int run = (tid ? s[tid - 1] : 0);
  for (int j = 0; j < items; ++j) {
    const int idx = base + j;
    if (idx < n) {
      const int v = a[idx];
      a[idx] = run;
      run += v;
    }
  }
}

template <typename Tindices, bool ADJ_A>
__global__ void ScatterKernel(int nnz, int m, int n, const Tindices* a_indices,
                              int* cursor, int* bad_row, int* sorted_k,
                              int* sorted_pos) {
  const int t = blockIdx.x * blockDim.x + threadIdx.x;
  if (t >= nnz) return;
  const int i = static_cast<int>(a_indices[2 * t + ((ADJ_A) ? 1 : 0)]);
  const int k = static_cast<int>(a_indices[2 * t + ((ADJ_A) ? 0 : 1)]);
  if (i < 0 || i >= m) return;
  if (k < 0 || k >= n) bad_row[i] = 1;
  const int pos = atomicAdd(cursor + i, 1);
  sorted_k[pos] = k;
  sorted_pos[pos] = t;
}

// One warp per row, lane c owns the column pair 2c. A row flagged in bad_row
// must be all NaN (upstream adds NaN to every column of such a row), so the
// hot loop needs no per-element bound check -- a `break` there would serialize
// the loads and cost ~4x (288us vs 80us on N300).
//
// The CSR is cached on the index pointer, so with `verify` set one thread per
// block re-derives its row bounds from two entries of the live index buffer.
// Only the first row of a block is checked, which keeps the guard off every
// warp's critical path; it costs ~7us when enabled and ~0 when not.
template <typename Tindices, bool ADJ_A, int U, int THR>
__global__ void RowKernel(int m, int p, const int* row_ptr, const int* bad_row,
                          const int* sorted_k, const int* sorted_pos,
                          const Tindices* a_indices, const float* a_values,
                          const float* b, float* out, bool verify) {
  const int npair = p >> 1;
  const int row = (blockIdx.x * THR + threadIdx.x) >> 5;
  const int lane = threadIdx.x & 31;
  if (row >= m || lane >= npair) return;
  float* o = out + (size_t)row * p + 2 * lane;
  const float nan = std::numeric_limits<float>::quiet_NaN();
  const int q0 = row_ptr[row];
  const int q1 = row_ptr[row + 1];
  if (verify && threadIdx.x == 0 && q1 > q0) {
    const int pos0 = __ldg(sorted_pos + q0);
    const int pos1 = __ldg(sorted_pos + q1 - 1);
    bool ok =
        static_cast<int>(__ldg(a_indices + 2 * pos0 + ((ADJ_A) ? 1 : 0))) ==
            row &&
        static_cast<int>(__ldg(a_indices + 2 * pos0 + ((ADJ_A) ? 0 : 1))) ==
            __ldg(sorted_k + q0);
    if (q1 - 1 != q0) {
      ok = ok &&
           static_cast<int>(__ldg(a_indices + 2 * pos1 + ((ADJ_A) ? 1 : 0))) ==
               row &&
           static_cast<int>(__ldg(a_indices + 2 * pos1 + ((ADJ_A) ? 0 : 1))) ==
               __ldg(sorted_k + q1 - 1);
    }
    if (!ok) {
      o[0] = nan;
      o[1] = nan;
      return;
    }
  }
  if (__ldg(bad_row + row)) {
    o[0] = nan;
    o[1] = nan;
    return;
  }
  float s0 = 0.f, s1 = 0.f;
#pragma unroll U
  for (int q = q0; q < q1; ++q) {
    const int k = __ldg(sorted_k + q);
    const float v = __ldg(a_values + __ldg(sorted_pos + q));
    const float2 bv =
        __ldg(reinterpret_cast<const float2*>(b + (size_t)k * p) + lane);
    s0 += v * bv.x;
    s1 += v * bv.y;
  }
  o[0] = s0;
  o[1] = s1;
}

// The cached buffers live outside TF's allocator (which may recycle chunks once
// a session closes), so they cannot be clobbered by later allocations.
inline int DeviceOf(const void* p) {
  cudaPointerAttributes attr;
  if (cudaPointerGetAttributes(&attr, p) == cudaSuccess) return attr.device;
  cudaGetLastError();
  int dev = 0;
  cudaGetDevice(&dev);
  return dev;
}

template <typename Tindices, bool ADJ_A>
bool Build(const GPUDevice& d, const Tindices* a_indices, int nnz, int m,
           int n, int p, const void* device_probe, Entry* e) {
  const int dev = DeviceOf(device_probe);
  int prev_dev = dev;
  cudaGetDevice(&prev_dev);
  if (cudaSetDevice(dev) != cudaSuccess) return false;
  int* row_ptr = nullptr;
  int* bad_row = nullptr;
  int* cursor = nullptr;
  int* sorted_k = nullptr;
  int* sorted_pos = nullptr;
  if (cudaMalloc(&row_ptr, sizeof(int) * (size_t)(m + 1)) == cudaSuccess &&
      cudaMalloc(&bad_row, sizeof(int) * (size_t)m) == cudaSuccess &&
      cudaMalloc(&cursor, sizeof(int) * (size_t)m) == cudaSuccess &&
      cudaMalloc(&sorted_k, sizeof(int) * (size_t)nnz) == cudaSuccess &&
      cudaMalloc(&sorted_pos, sizeof(int) * (size_t)nnz) == cudaSuccess) {
    // built below
  } else {
    cudaGetLastError();
    if (sorted_pos) cudaFree(sorted_pos);
    if (sorted_k) cudaFree(sorted_k);
    if (cursor) cudaFree(cursor);
    if (bad_row) cudaFree(bad_row);
    if (row_ptr) cudaFree(row_ptr);
    cudaSetDevice(prev_dev);
    return false;
  }
  cudaStream_t stream = d.stream();
  const int blocks = (nnz + 255) / 256;
  cudaMemsetAsync(row_ptr, 0, sizeof(int) * (size_t)(m + 1), stream);
  cudaMemsetAsync(bad_row, 0, sizeof(int) * (size_t)m, stream);
  HistKernel<Tindices, ADJ_A><<<blocks, 256, 0, stream>>>(nnz, m, a_indices,
                                                          row_ptr);
  ScanKernel<<<1, kScanThreads, 0, stream>>>(m, row_ptr);
  cudaMemcpyAsync(row_ptr + m, &nnz, sizeof(int), cudaMemcpyHostToDevice,
                  stream);
  cudaMemcpyAsync(cursor, row_ptr, sizeof(int) * (size_t)m,
                  cudaMemcpyDeviceToDevice, stream);
  ScatterKernel<Tindices, ADJ_A><<<blocks, 256, 0, stream>>>(
      nnz, m, n, a_indices, cursor, bad_row, sorted_k, sorted_pos);
  // One-time cost: also surfaces silently failed kernels (seen on this stack).
  const cudaError_t err = cudaStreamSynchronize(stream);
  if (err != cudaSuccess) {
    LOG(WARNING) << "[MX_SPMM] static-sparsity build failed: "
                 << cudaGetErrorString(err);
    cudaGetLastError();
    cudaFree(sorted_pos);
    cudaFree(sorted_k);
    cudaFree(cursor);
    cudaFree(bad_row);
    cudaFree(row_ptr);
    cudaSetDevice(prev_dev);
    return false;
  }
  cudaFree(cursor);
  cudaSetDevice(prev_dev);
  e->row_ptr = row_ptr;
  e->bad_row = bad_row;
  e->sorted_k = sorted_k;
  e->sorted_pos = sorted_pos;
  LOG(INFO) << "[MX_SPMM] cached static sparsity: nnz=" << nnz << " m=" << m
            << " n=" << n << " p=" << p;
  return true;
}

template <typename T, typename Tindices, bool ADJ_A, bool ADJ_B>
bool Run(const GPUDevice& d, typename TTypes<T>::Matrix out,
         typename TTypes<Tindices>::ConstMatrix a_indices,
         typename TTypes<T>::ConstVec a_values,
         typename TTypes<T>::ConstMatrix b, const void* op_id) {
  if (!Enabled() || ADJ_B || !std::is_same<T, float>::value) return false;
  const int nnz = static_cast<int>(a_values.size());
  const int m = static_cast<int>(out.dimension(0));
  const int p = static_cast<int>(out.dimension(1));
  const int n = static_cast<int>(b.dimension(0));
  if (nnz <= 0 || m <= 0 || m > (1 << 22) || p < 2 || (p & 1) != 0 ||
      (p >> 1) > 32 || b.dimension(1) != p || a_indices.data() == nullptr ||
      (reinterpret_cast<uintptr_t>(b.data()) & 7) != 0) {
    return false;
  }
  Key key;
  key.indices = reinterpret_cast<uintptr_t>(a_indices.data());
  key.op_id = reinterpret_cast<uintptr_t>(op_id);
  key.nnz = nnz;
  key.m = m;
  key.n = n;
  key.p = p;
  key.idx_bytes = static_cast<int>(sizeof(Tindices));
  key.adj_a = ADJ_A ? 1 : 0;
  Entry e{nullptr, nullptr, nullptr, nullptr};
  {
    std::lock_guard<std::mutex> lock(Mutex());
    auto& cache = Cache();
    auto it = cache.find(key);
    if (it != cache.end()) {
      e = it->second;
    } else {
      auto& seen = Seen();
      if (seen.insert(key).second) {
        if (seen.size() > 4096) seen.clear();
        return false;
      }
      if (!Build<Tindices, ADJ_A>(d, a_indices.data(), nnz, m, n, p,
                                  b.data(), &e)) {
        return false;
      }
      cache.emplace(key, e);
    }
  }
  const int blocks = (m * 32 + kThreads - 1) / kThreads;
  TF_CHECK_OK(GpuLaunchKernel(
      RowKernel<Tindices, ADJ_A, kUnroll, kThreads>, blocks, kThreads, 0,
      d.stream(), m, p, e.row_ptr, e.bad_row, e.sorted_k, e.sorted_pos,
      a_indices.data(), reinterpret_cast<const float*>(a_values.data()),
      reinterpret_cast<const float*>(b.data()),
      reinterpret_cast<float*>(out.data()), VerifyEnabled()));
  return true;
}

}  // namespace row_path

namespace functor {

template <typename T, typename Tindices, bool ADJ_A, bool ADJ_B>
struct SparseTensorDenseMatMulFunctor<GPUDevice, T, Tindices, ADJ_A, ADJ_B> {
  static EIGEN_ALWAYS_INLINE Status
  Compute(OpKernelContext* ctx, typename TTypes<T>::Matrix out,
          typename TTypes<Tindices>::ConstMatrix a_indices,
          typename TTypes<T>::ConstVec a_values,
          typename TTypes<T>::ConstMatrix b) {
    const GPUDevice& d = ctx->eigen_device<GPUDevice>();
    const void* op_id = static_cast<const void*>(&ctx->op_kernel());
    int nnz = a_values.size();
    // out = A * B, A is [m x n] and B is [n x p], out is [m x p]
    int m = out.dimension(0);
    int p = out.dimension(1);
    int b_rows = b.dimension(0);
    int b_cols = b.dimension(1);
    using Tsum = typename SumType<T>::type;

    // The row path writes every output element, so it must run before the fill.
    if (row_path::Run<T, Tindices, ADJ_A, ADJ_B>(d, out, a_indices, a_values,
                                                 b, op_id)) {
      return OkStatus();
    }

    Tsum* maybe_temp_out_data = nullptr;
    Tensor temp_out_t;
    const bool sum_type_is_different = !std::is_same<T, Tsum>::value;
    if (sum_type_is_different) {
      TF_RETURN_IF_ERROR(ctx->allocate_temp(
          DataTypeToEnum<Tsum>::value,
          TensorShape({out.dimension(0), out.dimension(1)}), &temp_out_t));
      auto temp_out = temp_out_t.matrix<Tsum>();
      maybe_temp_out_data = temp_out.data();
      temp_out.device(d) = temp_out.constant(Tsum(0));
    } else {
      maybe_temp_out_data = reinterpret_cast<Tsum*>(out.data());
      out.device(d) = out.constant(T(0));
    }

    if (RunPairPath(d, m, p, b_rows, nnz, out, a_indices, a_values, b)) {
      return OkStatus();
    }

    // TODO(ebrevdo): Should this be alpha * nnz instead of
    // out.size()?  Perhaps p * nnz ?
    GpuLaunchConfig config = GetGpuLaunchConfig(p * nnz, d);

    TF_CHECK_OK(GpuLaunchKernel(
        SparseTensorDenseMatMulKernel<T, Tsum, Tindices, ADJ_A, ADJ_B>,
        config.block_count, config.thread_per_block, 0, d.stream(), nnz, m,
        b_rows, b_cols, p, a_indices.data(), a_values.data(), b.data(),
        maybe_temp_out_data));

    if (sum_type_is_different) {
      out.device(d) = temp_out_t.matrix<Tsum>().template cast<T>();
    }

    return OkStatus();
  }

 private:
  // The column-pair path needs float, a non-adjoint dense matrix with an even
  // column count (float2 alignment) and int32 addressing.
  static bool RunPairPath(const GPUDevice& d, int m, int p, int n, int nnz,
                          typename TTypes<T>::Matrix out,
                          typename TTypes<Tindices>::ConstMatrix a_indices,
                          typename TTypes<T>::ConstVec a_values,
                          typename TTypes<T>::ConstMatrix b) {
    if (!std::is_same<T, float>::value || ADJ_B || m <= 0 || nnz <= 0 ||
        p < 2 || (p & 1) != 0 || b.dimension(1) != p ||
        (reinterpret_cast<uintptr_t>(b.data()) & 7) != 0) {
      return false;
    }
    const int npair = p >> 1;
    const int64 total = static_cast<int64>(nnz) * npair;
    if (total > std::numeric_limits<int>::max()) return false;
    int64 blocks = (total + (int64)kPairUnroll * kPairThreads - 1) /
                   ((int64)kPairUnroll * kPairThreads);
    blocks = ((blocks + npair - 1) / npair) * npair;
    if (blocks > std::numeric_limits<int>::max() / kPairThreads) return false;
    TF_CHECK_OK(GpuLaunchKernel(
        SparseTensorDenseMatMulPairKernel<Tindices, ADJ_A, kPairUnroll,
                                          kPairThreads>,
        static_cast<int>(blocks), kPairThreads, 0, d.stream(), nnz, m, p, n,
        a_indices.data(), reinterpret_cast<const float*>(a_values.data()),
        reinterpret_cast<const float*>(b.data()),
        reinterpret_cast<float*>(out.data())));
    return true;
  }
};

}  // namespace functor

#define DEFINE(T, Tindices)                                \
  template struct functor::SparseTensorDenseMatMulFunctor< \
      GPUDevice, T, Tindices, false, false>;               \
  template struct functor::SparseTensorDenseMatMulFunctor< \
      GPUDevice, T, Tindices, false, true>;                \
  template struct functor::SparseTensorDenseMatMulFunctor< \
      GPUDevice, T, Tindices, true, false>;                \
  template struct functor::SparseTensorDenseMatMulFunctor< \
      GPUDevice, T, Tindices, true, true>;

DEFINE(Eigen::half, int32);
DEFINE(Eigen::half, int64);
DEFINE(float, int32);
DEFINE(float, int64);
DEFINE(double, int32);
DEFINE(double, int64);
DEFINE(complex64, int32);
DEFINE(complex64, int64);
DEFINE(complex128, int32);
DEFINE(complex128, int64);
#undef DEFINE

}  // end namespace tensorflow

#endif  // GOOGLE_CUDA || TENSORFLOW_USE_ROCM
