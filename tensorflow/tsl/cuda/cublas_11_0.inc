// 2026 - Modified by MetaX Integrated Circuits (Shanghai) Co., Ltd. All Rights Reserved.

// Auto-generated, do not edit.

#ifndef CUBLASWINAPI
#ifdef _WIN32
#define CUBLASWINAPI __stdcall
#else
#define CUBLASWINAPI
#endif
#endif


extern "C" {
cublasStatus_t CUBLASWINAPI cublasCreate_v2(cublasHandle_t *handle) {
  using FuncPtr = cublasStatus_t(CUBLASWINAPI *)(cublasHandle_t *);
  static auto func_ptr = LoadSymbol<FuncPtr>("mcblasCreate");
  if (!func_ptr) return GetSymbolNotFoundError();
  return func_ptr(handle);
}

cublasStatus_t CUBLASWINAPI cublasDestroy_v2(cublasHandle_t handle) {
  using FuncPtr = cublasStatus_t(CUBLASWINAPI *)(cublasHandle_t);
  static auto func_ptr = LoadSymbol<FuncPtr>("mcblasDestroy");
  if (!func_ptr) return GetSymbolNotFoundError();
  return func_ptr(handle);
}

cublasStatus_t CUBLASWINAPI cublasGetVersion_v2(cublasHandle_t handle,
                                                int *version) {
  using FuncPtr = cublasStatus_t(CUBLASWINAPI *)(cublasHandle_t, int *);
  static auto func_ptr = LoadSymbol<FuncPtr>("mcblasGetVersion");
  if (!func_ptr) return GetSymbolNotFoundError();
  return func_ptr(handle, version);
}

cublasStatus_t CUBLASWINAPI cublasGetProperty(libraryPropertyType type,
                                              int *value) {
  using FuncPtr = cublasStatus_t(CUBLASWINAPI *)(libraryPropertyType, int *);
  static auto func_ptr = LoadSymbol<FuncPtr>("mcblasGetProperty");
  if (!func_ptr) return GetSymbolNotFoundError();
  return func_ptr(type, value);
}

size_t CUBLASWINAPI cublasGetCudartVersion(void) {
  using FuncPtr = size_t(CUBLASWINAPI *)();
  static auto func_ptr = LoadSymbol<FuncPtr>("mcblasGetCudartVersion");
  if (!func_ptr) LogFatalSymbolNotFound("mcblasGetCudartVersion");
  return func_ptr();
}

cublasStatus_t CUBLASWINAPI cublasSetWorkspace_v2(cublasHandle_t handle,
                                                  void *workspace,
                                                  size_t workspaceSizeInBytes) {
  using FuncPtr =
      cublasStatus_t(CUBLASWINAPI *)(cublasHandle_t, void *, size_t);
  static auto func_ptr = LoadSymbol<FuncPtr>("mcblasSetWorkspace");
  if (!func_ptr) return GetSymbolNotFoundError();
  return func_ptr(handle, workspace, workspaceSizeInBytes);
}

cublasStatus_t CUBLASWINAPI cublasSetStream_v2(cublasHandle_t handle,
                                               cudaStream_t streamId) {
  using FuncPtr = cublasStatus_t(CUBLASWINAPI *)(cublasHandle_t, cudaStream_t);
  static auto func_ptr = LoadSymbol<FuncPtr>("mcblasSetStream");
  if (!func_ptr) return GetSymbolNotFoundError();
  return func_ptr(handle, streamId);
}

cublasStatus_t CUBLASWINAPI cublasGetStream_v2(cublasHandle_t handle,
                                               cudaStream_t *streamId) {
  using FuncPtr =
      cublasStatus_t(CUBLASWINAPI *)(cublasHandle_t, cudaStream_t *);
  static auto func_ptr = LoadSymbol<FuncPtr>("mcblasGetStream");
  if (!func_ptr) return GetSymbolNotFoundError();
  return func_ptr(handle, streamId);
}

cublasStatus_t CUBLASWINAPI cublasGetPointerMode_v2(cublasHandle_t handle,
                                                    cublasPointerMode_t *mode) {
  using FuncPtr =
      cublasStatus_t(CUBLASWINAPI *)(cublasHandle_t, cublasPointerMode_t *);
  static auto func_ptr = LoadSymbol<FuncPtr>("mcblasGetPointerMode");
  if (!func_ptr) return GetSymbolNotFoundError();
  return func_ptr(handle, mode);
}

cublasStatus_t CUBLASWINAPI cublasSetPointerMode_v2(cublasHandle_t handle,
                                                    cublasPointerMode_t mode) {
  using FuncPtr =
      cublasStatus_t(CUBLASWINAPI *)(cublasHandle_t, cublasPointerMode_t);
  static auto func_ptr = LoadSymbol<FuncPtr>("mcblasSetPointerMode");
  if (!func_ptr) return GetSymbolNotFoundError();
  return func_ptr(handle, mode);
}

cublasStatus_t CUBLASWINAPI cublasGetAtomicsMode(cublasHandle_t handle,
                                                 cublasAtomicsMode_t *mode) {
  using FuncPtr =
      cublasStatus_t(CUBLASWINAPI *)(cublasHandle_t, cublasAtomicsMode_t *);
  static auto func_ptr = LoadSymbol<FuncPtr>("mcblasGetAtomicsMode");
  if (!func_ptr) return GetSymbolNotFoundError();
  return func_ptr(handle, mode);
}

cublasStatus_t CUBLASWINAPI cublasSetAtomicsMode(cublasHandle_t handle,
                                                 cublasAtomicsMode_t mode) {
  using FuncPtr =
      cublasStatus_t(CUBLASWINAPI *)(cublasHandle_t, cublasAtomicsMode_t);
  static auto func_ptr = LoadSymbol<FuncPtr>("mcblasSetAtomicsMode");
  if (!func_ptr) return GetSymbolNotFoundError();
  return func_ptr(handle, mode);
}

cublasStatus_t CUBLASWINAPI cublasGetMathMode(cublasHandle_t handle,
                                              cublasMath_t *mode) {
  using FuncPtr =
      cublasStatus_t(CUBLASWINAPI *)(cublasHandle_t, cublasMath_t *);
  static auto func_ptr = LoadSymbol<FuncPtr>("mcblasGetMathMode");
  if (!func_ptr) return GetSymbolNotFoundError();
  return func_ptr(handle, mode);
}

cublasStatus_t CUBLASWINAPI cublasSetMathMode(cublasHandle_t handle,
                                              cublasMath_t mode) {
  using FuncPtr = cublasStatus_t(CUBLASWINAPI *)(cublasHandle_t, cublasMath_t);
  static auto func_ptr = LoadSymbol<FuncPtr>("mcblasSetMathMode");
  if (!func_ptr) return GetSymbolNotFoundError();
  return func_ptr(handle, mode);
}

cublasStatus_t CUBLASWINAPI cublasGetSmCountTarget(cublasHandle_t handle,
                                                   int *smCountTarget) {
  using FuncPtr = cublasStatus_t(CUBLASWINAPI *)(cublasHandle_t, int *);
  static auto func_ptr = LoadSymbol<FuncPtr>("mcblasGetSmCountTarget");
  if (!func_ptr) return GetSymbolNotFoundError();
  return func_ptr(handle, smCountTarget);
}

cublasStatus_t CUBLASWINAPI cublasSetSmCountTarget(cublasHandle_t handle,
                                                   int smCountTarget) {
  using FuncPtr = cublasStatus_t(CUBLASWINAPI *)(cublasHandle_t, int);
  static auto func_ptr = LoadSymbol<FuncPtr>("mcblasSetSmCountTarget");
  if (!func_ptr) return GetSymbolNotFoundError();
  return func_ptr(handle, smCountTarget);
}

const char *CUBLASWINAPI cublasGetStatusName(cublasStatus_t status) {
  using FuncPtr = const char *(CUBLASWINAPI *)(cublasStatus_t);
  static auto func_ptr = LoadSymbol<FuncPtr>("mcblasGetStatusName");
  if (!func_ptr) return "mcblasGetStatusName symbol not found.";
  return func_ptr(status);
}

const char *CUBLASWINAPI cublasGetStatusString(cublasStatus_t status) {
  using FuncPtr = const char *(CUBLASWINAPI *)(cublasStatus_t);
  static auto func_ptr = LoadSymbol<FuncPtr>("mcblasGetStatusString");
  if (!func_ptr) return "mcblasGetStatusString symbol not found.";
  return func_ptr(status);
}

cublasStatus_t CUBLASWINAPI cublasLoggerConfigure(int logIsOn, int logToStdOut,
                                                  int logToStdErr,
                                                  const char *logFileName) {
  using FuncPtr = cublasStatus_t(CUBLASWINAPI *)(int, int, int, const char *);
  static auto func_ptr = LoadSymbol<FuncPtr>("mcblasLoggerConfigure");
  if (!func_ptr) return GetSymbolNotFoundError();
  return func_ptr(logIsOn, logToStdOut, logToStdErr, logFileName);
}

cublasStatus_t CUBLASWINAPI
cublasSetLoggerCallback(cublasLogCallback userCallback) {
  using FuncPtr = cublasStatus_t(CUBLASWINAPI *)(cublasLogCallback);
  static auto func_ptr = LoadSymbol<FuncPtr>("mcblasSetLoggerCallback");
  if (!func_ptr) return GetSymbolNotFoundError();
  return func_ptr(userCallback);
}

cublasStatus_t CUBLASWINAPI
cublasGetLoggerCallback(cublasLogCallback *userCallback) {
  using FuncPtr = cublasStatus_t(CUBLASWINAPI *)(cublasLogCallback *);
  static auto func_ptr = LoadSymbol<FuncPtr>("mcblasGetLoggerCallback");
  if (!func_ptr) return GetSymbolNotFoundError();
  return func_ptr(userCallback);
}

cublasStatus_t CUBLASWINAPI cublasSetVector(int n, int elemSize, const void *x,
                                            int incx, void *devicePtr,
                                            int incy) {
  using FuncPtr =
      cublasStatus_t(CUBLASWINAPI *)(int, int, const void *, int, void *, int);
  static auto func_ptr = LoadSymbol<FuncPtr>("mcblasSetVector");
  if (!func_ptr) return GetSymbolNotFoundError();
  return func_ptr(n, elemSize, x, incx, devicePtr, incy);
}

cublasStatus_t CUBLASWINAPI cublasGetVector(int n, int elemSize, const void *x,
                                            int incx, void *y, int incy) {
  using FuncPtr =
      cublasStatus_t(CUBLASWINAPI *)(int, int, const void *, int, void *, int);
  static auto func_ptr = LoadSymbol<FuncPtr>("mcblasGetVector");
  if (!func_ptr) return GetSymbolNotFoundError();
  return func_ptr(n, elemSize, x, incx, y, incy);
}

cublasStatus_t CUBLASWINAPI cublasSetMatrix(int rows, int cols, int elemSize,
                                            const void *A, int lda, void *B,
                                            int ldb) {
  using FuncPtr = cublasStatus_t(CUBLASWINAPI *)(int, int, int, const void *,
                                                 int, void *, int);
  static auto func_ptr = LoadSymbol<FuncPtr>("mcblasSetMatrix");
  if (!func_ptr) return GetSymbolNotFoundError();
  return func_ptr(rows, cols, elemSize, A, lda, B, ldb);
}

cublasStatus_t CUBLASWINAPI cublasGetMatrix(int rows, int cols, int elemSize,
                                            const void *A, int lda, void *B,
                                            int ldb) {
  using FuncPtr = cublasStatus_t(CUBLASWINAPI *)(int, int, int, const void *,
                                                 int, void *, int);
  static auto func_ptr = LoadSymbol<FuncPtr>("mcblasGetMatrix");
  if (!func_ptr) return GetSymbolNotFoundError();
  return func_ptr(rows, cols, elemSize, A, lda, B, ldb);
}

cublasStatus_t CUBLASWINAPI cublasSetVectorAsync(int n, int elemSize,
                                                 const void *hostPtr, int incx,
                                                 void *devicePtr, int incy,
                                                 cudaStream_t stream) {
  using FuncPtr = cublasStatus_t(CUBLASWINAPI *)(int, int, const void *, int,
                                                 void *, int, cudaStream_t);
  static auto func_ptr = LoadSymbol<FuncPtr>("mcblasSetVectorAsync");
  if (!func_ptr) return GetSymbolNotFoundError();
  return func_ptr(n, elemSize, hostPtr, incx, devicePtr, incy, stream);
}

cublasStatus_t CUBLASWINAPI cublasGetVectorAsync(int n, int elemSize,
                                                 const void *devicePtr,
                                                 int incx, void *hostPtr,
                                                 int incy,
                                                 cudaStream_t stream) {
  using FuncPtr = cublasStatus_t(CUBLASWINAPI *)(int, int, const void *, int,
                                                 void *, int, cudaStream_t);
  static auto func_ptr = LoadSymbol<FuncPtr>("mcblasGetVectorAsync");
  if (!func_ptr) return GetSymbolNotFoundError();
  return func_ptr(n, elemSize, devicePtr, incx, hostPtr, incy, stream);
}

cublasStatus_t CUBLASWINAPI cublasSetMatrixAsync(int rows, int cols,
                                                 int elemSize, const void *A,
                                                 int lda, void *B, int ldb,
                                                 cudaStream_t stream) {
  using FuncPtr = cublasStatus_t(CUBLASWINAPI *)(
      int, int, int, const void *, int, void *, int, cudaStream_t);
  static auto func_ptr = LoadSymbol<FuncPtr>("mcblasSetMatrixAsync");
  if (!func_ptr) return GetSymbolNotFoundError();
  return func_ptr(rows, cols, elemSize, A, lda, B, ldb, stream);
}

cublasStatus_t CUBLASWINAPI cublasGetMatrixAsync(int rows, int cols,
                                                 int elemSize, const void *A,
                                                 int lda, void *B, int ldb,
                                                 cudaStream_t stream) {
  using FuncPtr = cublasStatus_t(CUBLASWINAPI *)(
      int, int, int, const void *, int, void *, int, cudaStream_t);
  static auto func_ptr = LoadSymbol<FuncPtr>("mcblasGetMatrixAsync");
  if (!func_ptr) return GetSymbolNotFoundError();
  return func_ptr(rows, cols, elemSize, A, lda, B, ldb, stream);
}

void CUBLASWINAPI cublasXerbla(const char *srName, int info) {
  using FuncPtr = void(CUBLASWINAPI *)(const char *, int);
  static auto func_ptr = LoadSymbol<FuncPtr>("mcblasXerbla");
  if (!func_ptr) LogFatalSymbolNotFound("mcblasXerbla");
  return func_ptr(srName, info);
}

cublasStatus_t CUBLASWINAPI cublasNrm2Ex(cublasHandle_t handle, int n,
                                         const void *x, cudaDataType xType,
                                         int incx, void *result,
                                         cudaDataType resultType,
                                         cudaDataType executionType) {
  using FuncPtr = cublasStatus_t(CUBLASWINAPI *)(
      cublasHandle_t, int, const void *, cudaDataType, int, void *,
      cudaDataType, cudaDataType);
  static auto func_ptr = LoadSymbol<FuncPtr>("mcblasNrm2Ex");
  if (!func_ptr) return GetSymbolNotFoundError();
  return func_ptr(handle, n, x, xType, incx, result, resultType, executionType);
}

cublasStatus_t CUBLASWINAPI cublasSnrm2_v2(cublasHandle_t handle, int n,
                                           const float *x, int incx,
                                           float *result) {
  using FuncPtr = cublasStatus_t(CUBLASWINAPI *)(cublasHandle_t, int,
                                                 const float *, int, float *);
  static auto func_ptr = LoadSymbol<FuncPtr>("mcblasSnrm2");
  if (!func_ptr) return GetSymbolNotFoundError();
  return func_ptr(handle, n, x, incx, result);
}

cublasStatus_t CUBLASWINAPI cublasDnrm2_v2(cublasHandle_t handle, int n,
                                           const double *x, int incx,
                                           double *result) {
  using FuncPtr = cublasStatus_t(CUBLASWINAPI *)(cublasHandle_t, int,
                                                 const double *, int, double *);
  static auto func_ptr = LoadSymbol<FuncPtr>("mcblasDnrm2");
  if (!func_ptr) return GetSymbolNotFoundError();
  return func_ptr(handle, n, x, incx, result);
}

cublasStatus_t CUBLASWINAPI cublasScnrm2_v2(cublasHandle_t handle, int n,
                                            const cuComplex *x, int incx,
                                            float *result) {
  using FuncPtr = cublasStatus_t(CUBLASWINAPI *)(
      cublasHandle_t, int, const cuComplex *, int, float *);
  static auto func_ptr = LoadSymbol<FuncPtr>("mcblasScnrm2");
  if (!func_ptr) return GetSymbolNotFoundError();
  return func_ptr(handle, n, x, incx, result);
}

cublasStatus_t CUBLASWINAPI cublasDznrm2_v2(cublasHandle_t handle, int n,
                                            const cuDoubleComplex *x, int incx,
                                            double *result) {
  using FuncPtr = cublasStatus_t(CUBLASWINAPI *)(
      cublasHandle_t, int, const cuDoubleComplex *, int, double *);
  static auto func_ptr = LoadSymbol<FuncPtr>("mcblasDznrm2");
  if (!func_ptr) return GetSymbolNotFoundError();
  return func_ptr(handle, n, x, incx, result);
}

cublasStatus_t CUBLASWINAPI cublasDotEx(cublasHandle_t handle, int n,
                                        const void *x, cudaDataType xType,
                                        int incx, const void *y,
                                        cudaDataType yType, int incy,
                                        void *result, cudaDataType resultType,
                                        cudaDataType executionType) {
  using FuncPtr = cublasStatus_t(CUBLASWINAPI *)(
      cublasHandle_t, int, const void *, cudaDataType, int, const void *,
      cudaDataType, int, void *, cudaDataType, cudaDataType);
  static auto func_ptr = LoadSymbol<FuncPtr>("mcblasDotEx");
  if (!func_ptr) return GetSymbolNotFoundError();
  return func_ptr(handle, n, x, xType, incx, y, yType, incy, result, resultType,
                  executionType);
}

cublasStatus_t CUBLASWINAPI cublasDotcEx(cublasHandle_t handle, int n,
                                         const void *x, cudaDataType xType,
                                         int incx, const void *y,
                                         cudaDataType yType, int incy,
                                         void *result, cudaDataType resultType,
                                         cudaDataType executionType) {
  using FuncPtr = cublasStatus_t(CUBLASWINAPI *)(
      cublasHandle_t, int, const void *, cudaDataType, int, const void *,
      cudaDataType, int, void *, cudaDataType, cudaDataType);
  static auto func_ptr = LoadSymbol<FuncPtr>("mcblasDotcEx");
  if (!func_ptr) return GetSymbolNotFoundError();
  return func_ptr(handle, n, x, xType, incx, y, yType, incy, result, resultType,
                  executionType);
}

cublasStatus_t CUBLASWINAPI cublasSdot_v2(cublasHandle_t handle, int n,
                                          const float *x, int incx,
                                          const float *y, int incy,
                                          float *result) {
  using FuncPtr = cublasStatus_t(CUBLASWINAPI *)(
      cublasHandle_t, int, const float *, int, const float *, int, float *);
  static auto func_ptr = LoadSymbol<FuncPtr>("mcblasSdot");
  if (!func_ptr) return GetSymbolNotFoundError();
  return func_ptr(handle, n, x, incx, y, incy, result);
}

cublasStatus_t CUBLASWINAPI cublasDdot_v2(cublasHandle_t handle, int n,
                                          const double *x, int incx,
                                          const double *y, int incy,
                                          double *result) {
  using FuncPtr = cublasStatus_t(CUBLASWINAPI *)(
      cublasHandle_t, int, const double *, int, const double *, int, double *);
  static auto func_ptr = LoadSymbol<FuncPtr>("mcblasDdot");
  if (!func_ptr) return GetSymbolNotFoundError();
  return func_ptr(handle, n, x, incx, y, incy, result);
}

cublasStatus_t CUBLASWINAPI cublasCdotu_v2(cublasHandle_t handle, int n,
                                           const cuComplex *x, int incx,
                                           const cuComplex *y, int incy,
                                           cuComplex *result) {
  using FuncPtr =
      cublasStatus_t(CUBLASWINAPI *)(cublasHandle_t, int, const cuComplex *,
                                     int, const cuComplex *, int, cuComplex *);
  static auto func_ptr = LoadSymbol<FuncPtr>("mcblasCdotu");
  if (!func_ptr) return GetSymbolNotFoundError();
  return func_ptr(handle, n, x, incx, y, incy, result);
}

cublasStatus_t CUBLASWINAPI cublasCdotc_v2(cublasHandle_t handle, int n,
                                           const cuComplex *x, int incx,
                                           const cuComplex *y, int incy,
                                           cuComplex *result) {
  using FuncPtr =
      cublasStatus_t(CUBLASWINAPI *)(cublasHandle_t, int, const cuComplex *,
                                     int, const cuComplex *, int, cuComplex *);
  static auto func_ptr = LoadSymbol<FuncPtr>("mcblasCdotc");
  if (!func_ptr) return GetSymbolNotFoundError();
  return func_ptr(handle, n, x, incx, y, incy, result);
}

cublasStatus_t CUBLASWINAPI cublasZdotu_v2(cublasHandle_t handle, int n,
                                           const cuDoubleComplex *x, int incx,
                                           const cuDoubleComplex *y, int incy,
                                           cuDoubleComplex *result) {
  using FuncPtr = cublasStatus_t(CUBLASWINAPI *)(
      cublasHandle_t, int, const cuDoubleComplex *, int,
      const cuDoubleComplex *, int, cuDoubleComplex *);
  static auto func_ptr = LoadSymbol<FuncPtr>("mcblasZdotu");
  if (!func_ptr) return GetSymbolNotFoundError();
  return func_ptr(handle, n, x, incx, y, incy, result);
}

cublasStatus_t CUBLASWINAPI cublasZdotc_v2(cublasHandle_t handle, int n,
                                           const cuDoubleComplex *x, int incx,
                                           const cuDoubleComplex *y, int incy,
                                           cuDoubleComplex *result) {
  using FuncPtr = cublasStatus_t(CUBLASWINAPI *)(
      cublasHandle_t, int, const cuDoubleComplex *, int,
      const cuDoubleComplex *, int, cuDoubleComplex *);
  static auto func_ptr = LoadSymbol<FuncPtr>("mcblasZdotc");
  if (!func_ptr) return GetSymbolNotFoundError();
  return func_ptr(handle, n, x, incx, y, incy, result);
}

cublasStatus_t CUBLASWINAPI
cublasScalEx(cublasHandle_t handle, int n,
             const void *alpha, /* host or device pointer */
             cudaDataType alphaType, void *x, cudaDataType xType, int incx,
             cudaDataType executionType) {
  using FuncPtr = cublasStatus_t(CUBLASWINAPI *)(
      cublasHandle_t, int, const void *, cudaDataType, void *, cudaDataType,
      int, cudaDataType);
  static auto func_ptr = LoadSymbol<FuncPtr>("mcblasScalEx");
  if (!func_ptr) return GetSymbolNotFoundError();
  return func_ptr(handle, n, alpha, alphaType, x, xType, incx, executionType);
}

cublasStatus_t CUBLASWINAPI
cublasSscal_v2(cublasHandle_t handle, int n,
               const float *alpha, /* host or device pointer */
               float *x, int incx) {
  using FuncPtr = cublasStatus_t(CUBLASWINAPI *)(cublasHandle_t, int,
                                                 const float *, float *, int);
  static auto func_ptr = LoadSymbol<FuncPtr>("mcblasSscal");
  if (!func_ptr) return GetSymbolNotFoundError();
  return func_ptr(handle, n, alpha, x, incx);
}

cublasStatus_t CUBLASWINAPI
cublasDscal_v2(cublasHandle_t handle, int n,
               const double *alpha, /* host or device pointer */
               double *x, int incx) {
  using FuncPtr = cublasStatus_t(CUBLASWINAPI *)(cublasHandle_t, int,
                                                 const double *, double *, int);
  static auto func_ptr = LoadSymbol<FuncPtr>("mcblasDscal");
  if (!func_ptr) return GetSymbolNotFoundError();
  return func_ptr(handle, n, alpha, x, incx);
}

cublasStatus_t CUBLASWINAPI
cublasCscal_v2(cublasHandle_t handle, int n,
               const cuComplex *alpha, /* host or device pointer */
               cuComplex *x, int incx) {
  using FuncPtr = cublasStatus_t(CUBLASWINAPI *)(
      cublasHandle_t, int, const cuComplex *, cuComplex *, int);
  static auto func_ptr = LoadSymbol<FuncPtr>("mcblasCscal");
  if (!func_ptr) return GetSymbolNotFoundError();
  return func_ptr(handle, n, alpha, x, incx);
}

cublasStatus_t CUBLASWINAPI
cublasCsscal_v2(cublasHandle_t handle, int n,
                const float *alpha, /* host or device pointer */
                cuComplex *x, int incx) {
  using FuncPtr = cublasStatus_t(CUBLASWINAPI *)(
      cublasHandle_t, int, const float *, cuComplex *, int);
  static auto func_ptr = LoadSymbol<FuncPtr>("mcblasCsscal");
  if (!func_ptr) return GetSymbolNotFoundError();
  return func_ptr(handle, n, alpha, x, incx);
}

cublasStatus_t CUBLASWINAPI
cublasZscal_v2(cublasHandle_t handle, int n,
               const cuDoubleComplex *alpha, /* host or device pointer */
               cuDoubleComplex *x, int incx) {
  using FuncPtr = cublasStatus_t(CUBLASWINAPI *)(
      cublasHandle_t, int, const cuDoubleComplex *, cuDoubleComplex *, int);
  static auto func_ptr = LoadSymbol<FuncPtr>("mcblasZscal");
  if (!func_ptr) return GetSymbolNotFoundError();
  return func_ptr(handle, n, alpha, x, incx);
}

cublasStatus_t CUBLASWINAPI
cublasZdscal_v2(cublasHandle_t handle, int n,
                const double *alpha, /* host or device pointer */
                cuDoubleComplex *x, int incx) {
  using FuncPtr = cublasStatus_t(CUBLASWINAPI *)(
      cublasHandle_t, int, const double *, cuDoubleComplex *, int);
  static auto func_ptr = LoadSymbol<FuncPtr>("mcblasZdscal");
  if (!func_ptr) return GetSymbolNotFoundError();
  return func_ptr(handle, n, alpha, x, incx);
}

cublasStatus_t CUBLASWINAPI cublasAxpyEx(
    cublasHandle_t handle, int n,
    const void *alpha, /* host or device pointer */
    cudaDataType alphaType, const void *x, cudaDataType xType, int incx,
    void *y, cudaDataType yType, int incy, cudaDataType executiontype) {
  using FuncPtr = cublasStatus_t(CUBLASWINAPI *)(
      cublasHandle_t, int, const void *, cudaDataType, const void *,
      cudaDataType, int, void *, cudaDataType, int, cudaDataType);
  static auto func_ptr = LoadSymbol<FuncPtr>("mcblasAxpyEx");
  if (!func_ptr) return GetSymbolNotFoundError();
  return func_ptr(handle, n, alpha, alphaType, x, xType, incx, y, yType, incy,
                  executiontype);
}

cublasStatus_t CUBLASWINAPI
cublasSaxpy_v2(cublasHandle_t handle, int n,
               const float *alpha, /* host or device pointer */
               const float *x, int incx, float *y, int incy) {
  using FuncPtr = cublasStatus_t(CUBLASWINAPI *)(
      cublasHandle_t, int, const float *, const float *, int, float *, int);
  static auto func_ptr = LoadSymbol<FuncPtr>("mcblasSaxpy");
  if (!func_ptr) return GetSymbolNotFoundError();
  return func_ptr(handle, n, alpha, x, incx, y, incy);
}

cublasStatus_t CUBLASWINAPI
cublasDaxpy_v2(cublasHandle_t handle, int n,
               const double *alpha, /* host or device pointer */
               const double *x, int incx, double *y, int incy) {
  using FuncPtr = cublasStatus_t(CUBLASWINAPI *)(
      cublasHandle_t, int, const double *, const double *, int, double *, int);
  static auto func_ptr = LoadSymbol<FuncPtr>("mcblasDaxpy");
  if (!func_ptr) return GetSymbolNotFoundError();
  return func_ptr(handle, n, alpha, x, incx, y, incy);
}

cublasStatus_t CUBLASWINAPI
cublasCaxpy_v2(cublasHandle_t handle, int n,
               const cuComplex *alpha, /* host or device pointer */
               const cuComplex *x, int incx, cuComplex *y, int incy) {
  using FuncPtr =
      cublasStatus_t(CUBLASWINAPI *)(cublasHandle_t, int, const cuComplex *,
                                     const cuComplex *, int, cuComplex *, int);
  static auto func_ptr = LoadSymbol<FuncPtr>("mcblasCaxpy");
  if (!func_ptr) return GetSymbolNotFoundError();
  return func_ptr(handle, n, alpha, x, incx, y, incy);
}

cublasStatus_t CUBLASWINAPI cublasZaxpy_v2(
    cublasHandle_t handle, int n,
    const cuDoubleComplex *alpha, /* host or device pointer */
    const cuDoubleComplex *x, int incx, cuDoubleComplex *y, int incy) {
  using FuncPtr = cublasStatus_t(CUBLASWINAPI *)(
      cublasHandle_t, int, const cuDoubleComplex *, const cuDoubleComplex *,
      int, cuDoubleComplex *, int);
  static auto func_ptr = LoadSymbol<FuncPtr>("mcblasZaxpy");
  if (!func_ptr) return GetSymbolNotFoundError();
  return func_ptr(handle, n, alpha, x, incx, y, incy);
}

cublasStatus_t CUBLASWINAPI cublasCopyEx(cublasHandle_t handle, int n,
                                         const void *x, cudaDataType xType,
                                         int incx, void *y, cudaDataType yType,
                                         int incy) {
  using FuncPtr = cublasStatus_t(CUBLASWINAPI *)(
      cublasHandle_t, int, const void *, cudaDataType, int, void *,
      cudaDataType, int);
  static auto func_ptr = LoadSymbol<FuncPtr>("mcblasCopyEx");
  if (!func_ptr) return GetSymbolNotFoundError();
  return func_ptr(handle, n, x, xType, incx, y, yType, incy);
}

cublasStatus_t CUBLASWINAPI cublasScopy_v2(cublasHandle_t handle, int n,
                                           const float *x, int incx, float *y,
                                           int incy) {
  using FuncPtr = cublasStatus_t(CUBLASWINAPI *)(
      cublasHandle_t, int, const float *, int, float *, int);
  static auto func_ptr = LoadSymbol<FuncPtr>("mcblasScopy");
  if (!func_ptr) return GetSymbolNotFoundError();
  return func_ptr(handle, n, x, incx, y, incy);
}

cublasStatus_t CUBLASWINAPI cublasDcopy_v2(cublasHandle_t handle, int n,
                                           const double *x, int incx, double *y,
                                           int incy) {
  using FuncPtr = cublasStatus_t(CUBLASWINAPI *)(
      cublasHandle_t, int, const double *, int, double *, int);
  static auto func_ptr = LoadSymbol<FuncPtr>("mcblasDcopy");
  if (!func_ptr) return GetSymbolNotFoundError();
  return func_ptr(handle, n, x, incx, y, incy);
}

cublasStatus_t CUBLASWINAPI cublasCcopy_v2(cublasHandle_t handle, int n,
                                           const cuComplex *x, int incx,
                                           cuComplex *y, int incy) {
  using FuncPtr = cublasStatus_t(CUBLASWINAPI *)(
      cublasHandle_t, int, const cuComplex *, int, cuComplex *, int);
  static auto func_ptr = LoadSymbol<FuncPtr>("mcblasCcopy");
  if (!func_ptr) return GetSymbolNotFoundError();
  return func_ptr(handle, n, x, incx, y, incy);
}

cublasStatus_t CUBLASWINAPI cublasZcopy_v2(cublasHandle_t handle, int n,
                                           const cuDoubleComplex *x, int incx,
                                           cuDoubleComplex *y, int incy) {
  using FuncPtr = cublasStatus_t(CUBLASWINAPI *)(cublasHandle_t, int,
                                                 const cuDoubleComplex *, int,
                                                 cuDoubleComplex *, int);
  static auto func_ptr = LoadSymbol<FuncPtr>("mcblasZcopy");
  if (!func_ptr) return GetSymbolNotFoundError();
  return func_ptr(handle, n, x, incx, y, incy);
}

cublasStatus_t CUBLASWINAPI cublasSswap_v2(cublasHandle_t handle, int n,
                                           float *x, int incx, float *y,
                                           int incy) {
  using FuncPtr = cublasStatus_t(CUBLASWINAPI *)(cublasHandle_t, int, float *,
                                                 int, float *, int);
  static auto func_ptr = LoadSymbol<FuncPtr>("mcblasSswap");
  if (!func_ptr) return GetSymbolNotFoundError();
  return func_ptr(handle, n, x, incx, y, incy);
}

cublasStatus_t CUBLASWINAPI cublasDswap_v2(cublasHandle_t handle, int n,
                                           double *x, int incx, double *y,
                                           int incy) {
  using FuncPtr = cublasStatus_t(CUBLASWINAPI *)(cublasHandle_t, int, double *,
                                                 int, double *, int);
  static auto func_ptr = LoadSymbol<FuncPtr>("mcblasDswap");
  if (!func_ptr) return GetSymbolNotFoundError();
  return func_ptr(handle, n, x, incx, y, incy);
}

cublasStatus_t CUBLASWINAPI cublasCswap_v2(cublasHandle_t handle, int n,
                                           cuComplex *x, int incx, cuComplex *y,
                                           int incy) {
  using FuncPtr = cublasStatus_t(CUBLASWINAPI *)(
      cublasHandle_t, int, cuComplex *, int, cuComplex *, int);
  static auto func_ptr = LoadSymbol<FuncPtr>("mcblasCswap");
  if (!func_ptr) return GetSymbolNotFoundError();
  return func_ptr(handle, n, x, incx, y, incy);
}

cublasStatus_t CUBLASWINAPI cublasZswap_v2(cublasHandle_t handle, int n,
                                           cuDoubleComplex *x, int incx,
                                           cuDoubleComplex *y, int incy) {
  using FuncPtr = cublasStatus_t(CUBLASWINAPI *)(
      cublasHandle_t, int, cuDoubleComplex *, int, cuDoubleComplex *, int);
  static auto func_ptr = LoadSymbol<FuncPtr>("mcblasZswap");
  if (!func_ptr) return GetSymbolNotFoundError();
  return func_ptr(handle, n, x, incx, y, incy);
}

cublasStatus_t CUBLASWINAPI cublasSwapEx(cublasHandle_t handle, int n, void *x,
                                         cudaDataType xType, int incx, void *y,
                                         cudaDataType yType, int incy) {
  using FuncPtr =
      cublasStatus_t(CUBLASWINAPI *)(cublasHandle_t, int, void *, cudaDataType,
                                     int, void *, cudaDataType, int);
  static auto func_ptr = LoadSymbol<FuncPtr>("mcblasSwapEx");
  if (!func_ptr) return GetSymbolNotFoundError();
  return func_ptr(handle, n, x, xType, incx, y, yType, incy);
}

cublasStatus_t CUBLASWINAPI cublasIsamax_v2(cublasHandle_t handle, int n,
                                            const float *x, int incx,
                                            int *result) {
  using FuncPtr = cublasStatus_t(CUBLASWINAPI *)(cublasHandle_t, int,
                                                 const float *, int, int *);
  static auto func_ptr = LoadSymbol<FuncPtr>("mcblasIsamax");
  if (!func_ptr) return GetSymbolNotFoundError();
  return func_ptr(handle, n, x, incx, result);
}

cublasStatus_t CUBLASWINAPI cublasIdamax_v2(cublasHandle_t handle, int n,
                                            const double *x, int incx,
                                            int *result) {
  using FuncPtr = cublasStatus_t(CUBLASWINAPI *)(cublasHandle_t, int,
                                                 const double *, int, int *);
  static auto func_ptr = LoadSymbol<FuncPtr>("mcblasIdamax");
  if (!func_ptr) return GetSymbolNotFoundError();
  return func_ptr(handle, n, x, incx, result);
}

cublasStatus_t CUBLASWINAPI cublasIcamax_v2(cublasHandle_t handle, int n,
                                            const cuComplex *x, int incx,
                                            int *result) {
  using FuncPtr = cublasStatus_t(CUBLASWINAPI *)(cublasHandle_t, int,
                                                 const cuComplex *, int, int *);
  static auto func_ptr = LoadSymbol<FuncPtr>("mcblasIcamax");
  if (!func_ptr) return GetSymbolNotFoundError();
  return func_ptr(handle, n, x, incx, result);
}

cublasStatus_t CUBLASWINAPI cublasIzamax_v2(cublasHandle_t handle, int n,
                                            const cuDoubleComplex *x, int incx,
                                            int *result) {
  using FuncPtr = cublasStatus_t(CUBLASWINAPI *)(
      cublasHandle_t, int, const cuDoubleComplex *, int, int *);
  static auto func_ptr = LoadSymbol<FuncPtr>("mcblasIzamax");
  if (!func_ptr) return GetSymbolNotFoundError();
  return func_ptr(handle, n, x, incx, result);
}

cublasStatus_t CUBLASWINAPI cublasIamaxEx(
    cublasHandle_t handle, int n, const void *x, cudaDataType xType, int incx,
    int *result /* host or device pointer */
) {
  using FuncPtr = cublasStatus_t(CUBLASWINAPI *)(
      cublasHandle_t, int, const void *, cudaDataType, int, int *);
  static auto func_ptr = LoadSymbol<FuncPtr>("mcblasIamaxEx");
  if (!func_ptr) return GetSymbolNotFoundError();
  return func_ptr(handle, n, x, xType, incx, result);
}

cublasStatus_t CUBLASWINAPI cublasIsamin_v2(cublasHandle_t handle, int n,
                                            const float *x, int incx,
                                            int *result) {
  using FuncPtr = cublasStatus_t(CUBLASWINAPI *)(cublasHandle_t, int,
                                                 const float *, int, int *);
  static auto func_ptr = LoadSymbol<FuncPtr>("mcblasIsamin");
  if (!func_ptr) return GetSymbolNotFoundError();
  return func_ptr(handle, n, x, incx, result);
}

cublasStatus_t CUBLASWINAPI cublasIdamin_v2(cublasHandle_t handle, int n,
                                            const double *x, int incx,
                                            int *result) {
  using FuncPtr = cublasStatus_t(CUBLASWINAPI *)(cublasHandle_t, int,
                                                 const double *, int, int *);
  static auto func_ptr = LoadSymbol<FuncPtr>("mcblasIdamin");
  if (!func_ptr) return GetSymbolNotFoundError();
  return func_ptr(handle, n, x, incx, result);
}

cublasStatus_t CUBLASWINAPI cublasIcamin_v2(cublasHandle_t handle, int n,
                                            const cuComplex *x, int incx,
                                            int *result) {
  using FuncPtr = cublasStatus_t(CUBLASWINAPI *)(cublasHandle_t, int,
                                                 const cuComplex *, int, int *);
  static auto func_ptr = LoadSymbol<FuncPtr>("mcblasIcamin");
  if (!func_ptr) return GetSymbolNotFoundError();
  return func_ptr(handle, n, x, incx, result);
}

cublasStatus_t CUBLASWINAPI cublasIzamin_v2(cublasHandle_t handle, int n,
                                            const cuDoubleComplex *x, int incx,
                                            int *result) {
  using FuncPtr = cublasStatus_t(CUBLASWINAPI *)(
      cublasHandle_t, int, const cuDoubleComplex *, int, int *);
  static auto func_ptr = LoadSymbol<FuncPtr>("mcblasIzamin");
  if (!func_ptr) return GetSymbolNotFoundError();
  return func_ptr(handle, n, x, incx, result);
}

cublasStatus_t CUBLASWINAPI cublasIaminEx(
    cublasHandle_t handle, int n, const void *x, cudaDataType xType, int incx,
    int *result /* host or device pointer */
) {
  using FuncPtr = cublasStatus_t(CUBLASWINAPI *)(
      cublasHandle_t, int, const void *, cudaDataType, int, int *);
  static auto func_ptr = LoadSymbol<FuncPtr>("mcblasIaminEx");
  if (!func_ptr) return GetSymbolNotFoundError();
  return func_ptr(handle, n, x, xType, incx, result);
}

cublasStatus_t CUBLASWINAPI cublasAsumEx(
    cublasHandle_t handle, int n, const void *x, cudaDataType xType, int incx,
    void *result, cudaDataType resultType, /* host or device pointer */
    cudaDataType executiontype) {
  using FuncPtr = cublasStatus_t(CUBLASWINAPI *)(
      cublasHandle_t, int, const void *, cudaDataType, int, void *,
      cudaDataType, cudaDataType);
  static auto func_ptr = LoadSymbol<FuncPtr>("mcblasAsumEx");
  if (!func_ptr) return GetSymbolNotFoundError();
  return func_ptr(handle, n, x, xType, incx, result, resultType, executiontype);
}

cublasStatus_t CUBLASWINAPI cublasSasum_v2(cublasHandle_t handle, int n,
                                           const float *x, int incx,
                                           float *result) {
  using FuncPtr = cublasStatus_t(CUBLASWINAPI *)(cublasHandle_t, int,
                                                 const float *, int, float *);
  static auto func_ptr = LoadSymbol<FuncPtr>("mcblasSasum");
  if (!func_ptr) return GetSymbolNotFoundError();
  return func_ptr(handle, n, x, incx, result);
}

cublasStatus_t CUBLASWINAPI cublasDasum_v2(cublasHandle_t handle, int n,
                                           const double *x, int incx,
                                           double *result) {
  using FuncPtr = cublasStatus_t(CUBLASWINAPI *)(cublasHandle_t, int,
                                                 const double *, int, double *);
  static auto func_ptr = LoadSymbol<FuncPtr>("mcblasDasum");
  if (!func_ptr) return GetSymbolNotFoundError();
  return func_ptr(handle, n, x, incx, result);
}

cublasStatus_t CUBLASWINAPI cublasScasum_v2(cublasHandle_t handle, int n,
                                            const cuComplex *x, int incx,
                                            float *result) {
  using FuncPtr = cublasStatus_t(CUBLASWINAPI *)(
      cublasHandle_t, int, const cuComplex *, int, float *);
  static auto func_ptr = LoadSymbol<FuncPtr>("mcblasScasum");
  if (!func_ptr) return GetSymbolNotFoundError();
  return func_ptr(handle, n, x, incx, result);
}

cublasStatus_t CUBLASWINAPI cublasDzasum_v2(cublasHandle_t handle, int n,
                                            const cuDoubleComplex *x, int incx,
                                            double *result) {
  using FuncPtr = cublasStatus_t(CUBLASWINAPI *)(
      cublasHandle_t, int, const cuDoubleComplex *, int, double *);
  static auto func_ptr = LoadSymbol<FuncPtr>("mcblasDzasum");
  if (!func_ptr) return GetSymbolNotFoundError();
  return func_ptr(handle, n, x, incx, result);
}

cublasStatus_t CUBLASWINAPI
cublasSrot_v2(cublasHandle_t handle, int n, float *x, int incx, float *y,
              int incy, const float *c, /* host or device pointer */
              const float *s) {
  using FuncPtr =
      cublasStatus_t(CUBLASWINAPI *)(cublasHandle_t, int, float *, int, float *,
                                     int, const float *, const float *);
  static auto func_ptr = LoadSymbol<FuncPtr>("mcblasSrot");
  if (!func_ptr) return GetSymbolNotFoundError();
  return func_ptr(handle, n, x, incx, y, incy, c, s);
}

cublasStatus_t CUBLASWINAPI
cublasDrot_v2(cublasHandle_t handle, int n, double *x, int incx, double *y,
              int incy, const double *c, /* host or device pointer */
              const double *s) {
  using FuncPtr = cublasStatus_t(CUBLASWINAPI *)(
      cublasHandle_t, int, double *, int, double *, int, const double *,
      const double *);
  static auto func_ptr = LoadSymbol<FuncPtr>("mcblasDrot");
  if (!func_ptr) return GetSymbolNotFoundError();
  return func_ptr(handle, n, x, incx, y, incy, c, s);
}

cublasStatus_t CUBLASWINAPI cublasCrot_v2(
    cublasHandle_t handle, int n, cuComplex *x, int incx, cuComplex *y,
    int incy, const float *c, /* host or device pointer */
    const cuComplex *s) {
  using FuncPtr = cublasStatus_t(CUBLASWINAPI *)(
      cublasHandle_t, int, cuComplex *, int, cuComplex *, int, const float *,
      const cuComplex *);
  static auto func_ptr = LoadSymbol<FuncPtr>("mcblasCrot");
  if (!func_ptr) return GetSymbolNotFoundError();
  return func_ptr(handle, n, x, incx, y, incy, c, s);
}

cublasStatus_t CUBLASWINAPI cublasCsrot_v2(
    cublasHandle_t handle, int n, cuComplex *x, int incx, cuComplex *y,
    int incy, const float *c, /* host or device pointer */
    const float *s) {
  using FuncPtr = cublasStatus_t(CUBLASWINAPI *)(
      cublasHandle_t, int, cuComplex *, int, cuComplex *, int, const float *,
      const float *);
  static auto func_ptr = LoadSymbol<FuncPtr>("mcblasCsrot");
  if (!func_ptr) return GetSymbolNotFoundError();
  return func_ptr(handle, n, x, incx, y, incy, c, s);
}

cublasStatus_t CUBLASWINAPI cublasZrot_v2(
    cublasHandle_t handle, int n, cuDoubleComplex *x, int incx,
    cuDoubleComplex *y, int incy, const double *c, /* host or device pointer */
    const cuDoubleComplex *s) {
  using FuncPtr = cublasStatus_t(CUBLASWINAPI *)(
      cublasHandle_t, int, cuDoubleComplex *, int, cuDoubleComplex *, int,
      const double *, const cuDoubleComplex *);
  static auto func_ptr = LoadSymbol<FuncPtr>("mcblasZrot");
  if (!func_ptr) return GetSymbolNotFoundError();
  return func_ptr(handle, n, x, incx, y, incy, c, s);
}

cublasStatus_t CUBLASWINAPI cublasZdrot_v2(
    cublasHandle_t handle, int n, cuDoubleComplex *x, int incx,
    cuDoubleComplex *y, int incy, const double *c, /* host or device pointer */
    const double *s) {
  using FuncPtr = cublasStatus_t(CUBLASWINAPI *)(
      cublasHandle_t, int, cuDoubleComplex *, int, cuDoubleComplex *, int,
      const double *, const double *);
  static auto func_ptr = LoadSymbol<FuncPtr>("mcblasZdrot");
  if (!func_ptr) return GetSymbolNotFoundError();
  return func_ptr(handle, n, x, incx, y, incy, c, s);
}

cublasStatus_t CUBLASWINAPI
cublasRotEx(cublasHandle_t handle, int n, void *x, cudaDataType xType, int incx,
            void *y, cudaDataType yType, int incy,
            const void *c, /* host or device pointer */
            const void *s, cudaDataType csType, cudaDataType executiontype) {
  using FuncPtr = cublasStatus_t(CUBLASWINAPI *)(
      cublasHandle_t, int, void *, cudaDataType, int, void *, cudaDataType, int,
      const void *, const void *, cudaDataType, cudaDataType);
  static auto func_ptr = LoadSymbol<FuncPtr>("mcblasRotEx");
  if (!func_ptr) return GetSymbolNotFoundError();
  return func_ptr(handle, n, x, xType, incx, y, yType, incy, c, s, csType,
                  executiontype);
}

cublasStatus_t CUBLASWINAPI
cublasSrotg_v2(cublasHandle_t handle, float *a, /* host or device pointer */
               float *b,                        /* host or device pointer */
               float *c,                        /* host or device pointer */
               float *s) {
  using FuncPtr = cublasStatus_t(CUBLASWINAPI *)(cublasHandle_t, float *,
                                                 float *, float *, float *);
  static auto func_ptr = LoadSymbol<FuncPtr>("mcblasSrotg");
  if (!func_ptr) return GetSymbolNotFoundError();
  return func_ptr(handle, a, b, c, s);
}

cublasStatus_t CUBLASWINAPI
cublasDrotg_v2(cublasHandle_t handle, double *a, /* host or device pointer */
               double *b,                        /* host or device pointer */
               double *c,                        /* host or device pointer */
               double *s) {
  using FuncPtr = cublasStatus_t(CUBLASWINAPI *)(cublasHandle_t, double *,
                                                 double *, double *, double *);
  static auto func_ptr = LoadSymbol<FuncPtr>("mcblasDrotg");
  if (!func_ptr) return GetSymbolNotFoundError();
  return func_ptr(handle, a, b, c, s);
}

cublasStatus_t CUBLASWINAPI
cublasCrotg_v2(cublasHandle_t handle, cuComplex *a, /* host or device pointer */
               cuComplex *b,                        /* host or device pointer */
               float *c,                            /* host or device pointer */
               cuComplex *s) {
  using FuncPtr = cublasStatus_t(CUBLASWINAPI *)(
      cublasHandle_t, cuComplex *, cuComplex *, float *, cuComplex *);
  static auto func_ptr = LoadSymbol<FuncPtr>("mcblasCrotg");
  if (!func_ptr) return GetSymbolNotFoundError();
  return func_ptr(handle, a, b, c, s);
}

cublasStatus_t CUBLASWINAPI cublasZrotg_v2(
    cublasHandle_t handle, cuDoubleComplex *a, /* host or device pointer */
    cuDoubleComplex *b,                        /* host or device pointer */
    double *c,                                 /* host or device pointer */
    cuDoubleComplex *s) {
  using FuncPtr = cublasStatus_t(CUBLASWINAPI *)(
      cublasHandle_t, cuDoubleComplex *, cuDoubleComplex *, double *,
      cuDoubleComplex *);
  static auto func_ptr = LoadSymbol<FuncPtr>("mcblasZrotg");
  if (!func_ptr) return GetSymbolNotFoundError();
  return func_ptr(handle, a, b, c, s);
}

cublasStatus_t CUBLASWINAPI cublasRotgEx(cublasHandle_t handle,
                                         void *a, /* host or device pointer */
                                         void *b, /* host or device pointer */
                                         cudaDataType abType,
                                         void *c, /* host or device pointer */
                                         void *s, /* host or device pointer */
                                         cudaDataType csType,
                                         cudaDataType executiontype) {
  using FuncPtr = cublasStatus_t(CUBLASWINAPI *)(cublasHandle_t, void *, void *,
                                                 cudaDataType, void *, void *,
                                                 cudaDataType, cudaDataType);
  static auto func_ptr = LoadSymbol<FuncPtr>("mcblasRotgEx");
  if (!func_ptr) return GetSymbolNotFoundError();
  return func_ptr(handle, a, b, abType, c, s, csType, executiontype);
}

cublasStatus_t CUBLASWINAPI cublasSrotm_v2(cublasHandle_t handle, int n,
                                           float *x, int incx, float *y,
                                           int incy, const float *param) {
  using FuncPtr = cublasStatus_t(CUBLASWINAPI *)(
      cublasHandle_t, int, float *, int, float *, int, const float *);
  static auto func_ptr = LoadSymbol<FuncPtr>("mcblasSrotm");
  if (!func_ptr) return GetSymbolNotFoundError();
  return func_ptr(handle, n, x, incx, y, incy, param);
}

cublasStatus_t CUBLASWINAPI cublasDrotm_v2(cublasHandle_t handle, int n,
                                           double *x, int incx, double *y,
                                           int incy, const double *param) {
  using FuncPtr = cublasStatus_t(CUBLASWINAPI *)(
      cublasHandle_t, int, double *, int, double *, int, const double *);
  static auto func_ptr = LoadSymbol<FuncPtr>("mcblasDrotm");
  if (!func_ptr) return GetSymbolNotFoundError();
  return func_ptr(handle, n, x, incx, y, incy, param);
}

cublasStatus_t CUBLASWINAPI
cublasRotmEx(cublasHandle_t handle, int n, void *x, cudaDataType xType,
             int incx, void *y, cudaDataType yType, int incy,
             const void *param, /* host or device pointer */
             cudaDataType paramType, cudaDataType executiontype) {
  using FuncPtr = cublasStatus_t(CUBLASWINAPI *)(
      cublasHandle_t, int, void *, cudaDataType, int, void *, cudaDataType, int,
      const void *, cudaDataType, cudaDataType);
  static auto func_ptr = LoadSymbol<FuncPtr>("mcblasRotmEx");
  if (!func_ptr) return GetSymbolNotFoundError();
  return func_ptr(handle, n, x, xType, incx, y, yType, incy, param, paramType,
                  executiontype);
}

cublasStatus_t CUBLASWINAPI
cublasSrotmg_v2(cublasHandle_t handle, float *d1, /* host or device pointer */
                float *d2,                        /* host or device pointer */
                float *x1,                        /* host or device pointer */
                const float *y1,                  /* host or device pointer */
                float *param) {
  using FuncPtr = cublasStatus_t(CUBLASWINAPI *)(
      cublasHandle_t, float *, float *, float *, const float *, float *);
  static auto func_ptr = LoadSymbol<FuncPtr>("mcblasSrotmg");
  if (!func_ptr) return GetSymbolNotFoundError();
  return func_ptr(handle, d1, d2, x1, y1, param);
}

cublasStatus_t CUBLASWINAPI
cublasDrotmg_v2(cublasHandle_t handle, double *d1, /* host or device pointer */
                double *d2,                        /* host or device pointer */
                double *x1,                        /* host or device pointer */
                const double *y1,                  /* host or device pointer */
                double *param) {
  using FuncPtr = cublasStatus_t(CUBLASWINAPI *)(
      cublasHandle_t, double *, double *, double *, const double *, double *);
  static auto func_ptr = LoadSymbol<FuncPtr>("mcblasDrotmg");
  if (!func_ptr) return GetSymbolNotFoundError();
  return func_ptr(handle, d1, d2, x1, y1, param);
}

cublasStatus_t CUBLASWINAPI
cublasRotmgEx(cublasHandle_t handle, void *d1,     /* host or device pointer */
              cudaDataType d1Type, void *d2,       /* host or device pointer */
              cudaDataType d2Type, void *x1,       /* host or device pointer */
              cudaDataType x1Type, const void *y1, /* host or device pointer */
              cudaDataType y1Type, void *param,    /* host or device pointer */
              cudaDataType paramType, cudaDataType executiontype) {
  using FuncPtr = cublasStatus_t(CUBLASWINAPI *)(
      cublasHandle_t, void *, cudaDataType, void *, cudaDataType, void *,
      cudaDataType, const void *, cudaDataType, void *, cudaDataType,
      cudaDataType);
  static auto func_ptr = LoadSymbol<FuncPtr>("mcblasRotmgEx");
  if (!func_ptr) return GetSymbolNotFoundError();
  return func_ptr(handle, d1, d1Type, d2, d2Type, x1, x1Type, y1, y1Type, param,
                  paramType, executiontype);
}

cublasStatus_t CUBLASWINAPI
cublasSgemv_v2(cublasHandle_t handle, cublasOperation_t trans, int m, int n,
               const float *alpha, /* host or device pointer */
               const float *A, int lda, const float *x, int incx,
               const float *beta, /* host or device pointer */
               float *y, int incy) {
  using FuncPtr = cublasStatus_t(CUBLASWINAPI *)(
      cublasHandle_t, cublasOperation_t, int, int, const float *, const float *,
      int, const float *, int, const float *, float *, int);
  static auto func_ptr = LoadSymbol<FuncPtr>("mcblasSgemv");
  if (!func_ptr) return GetSymbolNotFoundError();
  return func_ptr(handle, trans, m, n, alpha, A, lda, x, incx, beta, y, incy);
}

cublasStatus_t CUBLASWINAPI
cublasDgemv_v2(cublasHandle_t handle, cublasOperation_t trans, int m, int n,
               const double *alpha, /* host or device pointer */
               const double *A, int lda, const double *x, int incx,
               const double *beta, /* host or device pointer */
               double *y, int incy) {
  using FuncPtr = cublasStatus_t(CUBLASWINAPI *)(
      cublasHandle_t, cublasOperation_t, int, int, const double *,
      const double *, int, const double *, int, const double *, double *, int);
  static auto func_ptr = LoadSymbol<FuncPtr>("mcblasDgemv");
  if (!func_ptr) return GetSymbolNotFoundError();
  return func_ptr(handle, trans, m, n, alpha, A, lda, x, incx, beta, y, incy);
}

cublasStatus_t CUBLASWINAPI
cublasCgemv_v2(cublasHandle_t handle, cublasOperation_t trans, int m, int n,
               const cuComplex *alpha, /* host or device pointer */
               const cuComplex *A, int lda, const cuComplex *x, int incx,
               const cuComplex *beta, /* host or device pointer */
               cuComplex *y, int incy) {
  using FuncPtr = cublasStatus_t(CUBLASWINAPI *)(
      cublasHandle_t, cublasOperation_t, int, int, const cuComplex *,
      const cuComplex *, int, const cuComplex *, int, const cuComplex *,
      cuComplex *, int);
  static auto func_ptr = LoadSymbol<FuncPtr>("mcblasCgemv");
  if (!func_ptr) return GetSymbolNotFoundError();
  return func_ptr(handle, trans, m, n, alpha, A, lda, x, incx, beta, y, incy);
}

cublasStatus_t CUBLASWINAPI cublasZgemv_v2(
    cublasHandle_t handle, cublasOperation_t trans, int m, int n,
    const cuDoubleComplex *alpha, /* host or device pointer */
    const cuDoubleComplex *A, int lda, const cuDoubleComplex *x, int incx,
    const cuDoubleComplex *beta, /* host or device pointer */
    cuDoubleComplex *y, int incy) {
  using FuncPtr = cublasStatus_t(CUBLASWINAPI *)(
      cublasHandle_t, cublasOperation_t, int, int, const cuDoubleComplex *,
      const cuDoubleComplex *, int, const cuDoubleComplex *, int,
      const cuDoubleComplex *, cuDoubleComplex *, int);
  static auto func_ptr = LoadSymbol<FuncPtr>("mcblasZgemv");
  if (!func_ptr) return GetSymbolNotFoundError();
  return func_ptr(handle, trans, m, n, alpha, A, lda, x, incx, beta, y, incy);
}

cublasStatus_t CUBLASWINAPI
cublasSgbmv_v2(cublasHandle_t handle, cublasOperation_t trans, int m, int n,
               int kl, int ku, const float *alpha, /* host or device pointer */
               const float *A, int lda, const float *x, int incx,
               const float *beta, /* host or device pointer */
               float *y, int incy) {
  using FuncPtr = cublasStatus_t(CUBLASWINAPI *)(
      cublasHandle_t, cublasOperation_t, int, int, int, int, const float *,
      const float *, int, const float *, int, const float *, float *, int);
  static auto func_ptr = LoadSymbol<FuncPtr>("mcblasSgbmv");
  if (!func_ptr) return GetSymbolNotFoundError();
  return func_ptr(handle, trans, m, n, kl, ku, alpha, A, lda, x, incx, beta, y,
                  incy);
}

cublasStatus_t CUBLASWINAPI
cublasDgbmv_v2(cublasHandle_t handle, cublasOperation_t trans, int m, int n,
               int kl, int ku, const double *alpha, /* host or device pointer */
               const double *A, int lda, const double *x, int incx,
               const double *beta, /* host or device pointer */
               double *y, int incy) {
  using FuncPtr = cublasStatus_t(CUBLASWINAPI *)(
      cublasHandle_t, cublasOperation_t, int, int, int, int, const double *,
      const double *, int, const double *, int, const double *, double *, int);
  static auto func_ptr = LoadSymbol<FuncPtr>("mcblasDgbmv");
  if (!func_ptr) return GetSymbolNotFoundError();
  return func_ptr(handle, trans, m, n, kl, ku, alpha, A, lda, x, incx, beta, y,
                  incy);
}

cublasStatus_t CUBLASWINAPI cublasCgbmv_v2(
    cublasHandle_t handle, cublasOperation_t trans, int m, int n, int kl,
    int ku, const cuComplex *alpha, /* host or device pointer */
    const cuComplex *A, int lda, const cuComplex *x, int incx,
    const cuComplex *beta, /* host or device pointer */
    cuComplex *y, int incy) {
  using FuncPtr = cublasStatus_t(CUBLASWINAPI *)(
      cublasHandle_t, cublasOperation_t, int, int, int, int, const cuComplex *,
      const cuComplex *, int, const cuComplex *, int, const cuComplex *,
      cuComplex *, int);
  static auto func_ptr = LoadSymbol<FuncPtr>("mcblasCgbmv");
  if (!func_ptr) return GetSymbolNotFoundError();
  return func_ptr(handle, trans, m, n, kl, ku, alpha, A, lda, x, incx, beta, y,
                  incy);
}

cublasStatus_t CUBLASWINAPI cublasZgbmv_v2(
    cublasHandle_t handle, cublasOperation_t trans, int m, int n, int kl,
    int ku, const cuDoubleComplex *alpha, /* host or device pointer */
    const cuDoubleComplex *A, int lda, const cuDoubleComplex *x, int incx,
    const cuDoubleComplex *beta, /* host or device pointer */
    cuDoubleComplex *y, int incy) {
  using FuncPtr = cublasStatus_t(CUBLASWINAPI *)(
      cublasHandle_t, cublasOperation_t, int, int, int, int,
      const cuDoubleComplex *, const cuDoubleComplex *, int,
      const cuDoubleComplex *, int, const cuDoubleComplex *, cuDoubleComplex *,
      int);
  static auto func_ptr = LoadSymbol<FuncPtr>("mcblasZgbmv");
  if (!func_ptr) return GetSymbolNotFoundError();
  return func_ptr(handle, trans, m, n, kl, ku, alpha, A, lda, x, incx, beta, y,
                  incy);
}

cublasStatus_t CUBLASWINAPI cublasStrmv_v2(
    cublasHandle_t handle, cublasFillMode_t uplo, cublasOperation_t trans,
    cublasDiagType_t diag, int n, const float *A, int lda, float *x, int incx) {
  using FuncPtr = cublasStatus_t(CUBLASWINAPI *)(
      cublasHandle_t, cublasFillMode_t, cublasOperation_t, cublasDiagType_t,
      int, const float *, int, float *, int);
  static auto func_ptr = LoadSymbol<FuncPtr>("mcblasStrmv");
  if (!func_ptr) return GetSymbolNotFoundError();
  return func_ptr(handle, uplo, trans, diag, n, A, lda, x, incx);
}

cublasStatus_t CUBLASWINAPI cublasDtrmv_v2(cublasHandle_t handle,
                                           cublasFillMode_t uplo,
                                           cublasOperation_t trans,
                                           cublasDiagType_t diag, int n,
                                           const double *A, int lda, double *x,
                                           int incx) {
  using FuncPtr = cublasStatus_t(CUBLASWINAPI *)(
      cublasHandle_t, cublasFillMode_t, cublasOperation_t, cublasDiagType_t,
      int, const double *, int, double *, int);
  static auto func_ptr = LoadSymbol<FuncPtr>("mcblasDtrmv");
  if (!func_ptr) return GetSymbolNotFoundError();
  return func_ptr(handle, uplo, trans, diag, n, A, lda, x, incx);
}

cublasStatus_t CUBLASWINAPI cublasCtrmv_v2(cublasHandle_t handle,
                                           cublasFillMode_t uplo,
                                           cublasOperation_t trans,
                                           cublasDiagType_t diag, int n,
                                           const cuComplex *A, int lda,
                                           cuComplex *x, int incx) {
  using FuncPtr = cublasStatus_t(CUBLASWINAPI *)(
      cublasHandle_t, cublasFillMode_t, cublasOperation_t, cublasDiagType_t,
      int, const cuComplex *, int, cuComplex *, int);
  static auto func_ptr = LoadSymbol<FuncPtr>("mcblasCtrmv");
  if (!func_ptr) return GetSymbolNotFoundError();
  return func_ptr(handle, uplo, trans, diag, n, A, lda, x, incx);
}

cublasStatus_t CUBLASWINAPI cublasZtrmv_v2(cublasHandle_t handle,
                                           cublasFillMode_t uplo,
                                           cublasOperation_t trans,
                                           cublasDiagType_t diag, int n,
                                           const cuDoubleComplex *A, int lda,
                                           cuDoubleComplex *x, int incx) {
  using FuncPtr = cublasStatus_t(CUBLASWINAPI *)(
      cublasHandle_t, cublasFillMode_t, cublasOperation_t, cublasDiagType_t,
      int, const cuDoubleComplex *, int, cuDoubleComplex *, int);
  static auto func_ptr = LoadSymbol<FuncPtr>("mcblasZtrmv");
  if (!func_ptr) return GetSymbolNotFoundError();
  return func_ptr(handle, uplo, trans, diag, n, A, lda, x, incx);
}

cublasStatus_t CUBLASWINAPI cublasStbmv_v2(cublasHandle_t handle,
                                           cublasFillMode_t uplo,
                                           cublasOperation_t trans,
                                           cublasDiagType_t diag, int n, int k,
                                           const float *A, int lda, float *x,
                                           int incx) {
  using FuncPtr = cublasStatus_t(CUBLASWINAPI *)(
      cublasHandle_t, cublasFillMode_t, cublasOperation_t, cublasDiagType_t,
      int, int, const float *, int, float *, int);
  static auto func_ptr = LoadSymbol<FuncPtr>("mcblasStbmv");
  if (!func_ptr) return GetSymbolNotFoundError();
  return func_ptr(handle, uplo, trans, diag, n, k, A, lda, x, incx);
}

cublasStatus_t CUBLASWINAPI cublasDtbmv_v2(cublasHandle_t handle,
                                           cublasFillMode_t uplo,
                                           cublasOperation_t trans,
                                           cublasDiagType_t diag, int n, int k,
                                           const double *A, int lda, double *x,
                                           int incx) {
  using FuncPtr = cublasStatus_t(CUBLASWINAPI *)(
      cublasHandle_t, cublasFillMode_t, cublasOperation_t, cublasDiagType_t,
      int, int, const double *, int, double *, int);
  static auto func_ptr = LoadSymbol<FuncPtr>("mcblasDtbmv");
  if (!func_ptr) return GetSymbolNotFoundError();
  return func_ptr(handle, uplo, trans, diag, n, k, A, lda, x, incx);
}

cublasStatus_t CUBLASWINAPI cublasCtbmv_v2(cublasHandle_t handle,
                                           cublasFillMode_t uplo,
                                           cublasOperation_t trans,
                                           cublasDiagType_t diag, int n, int k,
                                           const cuComplex *A, int lda,
                                           cuComplex *x, int incx) {
  using FuncPtr = cublasStatus_t(CUBLASWINAPI *)(
      cublasHandle_t, cublasFillMode_t, cublasOperation_t, cublasDiagType_t,
      int, int, const cuComplex *, int, cuComplex *, int);
  static auto func_ptr = LoadSymbol<FuncPtr>("mcblasCtbmv");
  if (!func_ptr) return GetSymbolNotFoundError();
  return func_ptr(handle, uplo, trans, diag, n, k, A, lda, x, incx);
}

cublasStatus_t CUBLASWINAPI cublasZtbmv_v2(cublasHandle_t handle,
                                           cublasFillMode_t uplo,
                                           cublasOperation_t trans,
                                           cublasDiagType_t diag, int n, int k,
                                           const cuDoubleComplex *A, int lda,
                                           cuDoubleComplex *x, int incx) {
  using FuncPtr = cublasStatus_t(CUBLASWINAPI *)(
      cublasHandle_t, cublasFillMode_t, cublasOperation_t, cublasDiagType_t,
      int, int, const cuDoubleComplex *, int, cuDoubleComplex *, int);
  static auto func_ptr = LoadSymbol<FuncPtr>("mcblasZtbmv");
  if (!func_ptr) return GetSymbolNotFoundError();
  return func_ptr(handle, uplo, trans, diag, n, k, A, lda, x, incx);
}

cublasStatus_t CUBLASWINAPI cublasStpmv_v2(
    cublasHandle_t handle, cublasFillMode_t uplo, cublasOperation_t trans,
    cublasDiagType_t diag, int n, const float *AP, float *x, int incx) {
  using FuncPtr = cublasStatus_t(CUBLASWINAPI *)(
      cublasHandle_t, cublasFillMode_t, cublasOperation_t, cublasDiagType_t,
      int, const float *, float *, int);
  static auto func_ptr = LoadSymbol<FuncPtr>("mcblasStpmv");
  if (!func_ptr) return GetSymbolNotFoundError();
  return func_ptr(handle, uplo, trans, diag, n, AP, x, incx);
}

cublasStatus_t CUBLASWINAPI cublasDtpmv_v2(
    cublasHandle_t handle, cublasFillMode_t uplo, cublasOperation_t trans,
    cublasDiagType_t diag, int n, const double *AP, double *x, int incx) {
  using FuncPtr = cublasStatus_t(CUBLASWINAPI *)(
      cublasHandle_t, cublasFillMode_t, cublasOperation_t, cublasDiagType_t,
      int, const double *, double *, int);
  static auto func_ptr = LoadSymbol<FuncPtr>("mcblasDtpmv");
  if (!func_ptr) return GetSymbolNotFoundError();
  return func_ptr(handle, uplo, trans, diag, n, AP, x, incx);
}

cublasStatus_t CUBLASWINAPI cublasCtpmv_v2(
    cublasHandle_t handle, cublasFillMode_t uplo, cublasOperation_t trans,
    cublasDiagType_t diag, int n, const cuComplex *AP, cuComplex *x, int incx) {
  using FuncPtr = cublasStatus_t(CUBLASWINAPI *)(
      cublasHandle_t, cublasFillMode_t, cublasOperation_t, cublasDiagType_t,
      int, const cuComplex *, cuComplex *, int);
  static auto func_ptr = LoadSymbol<FuncPtr>("mcblasCtpmv");
  if (!func_ptr) return GetSymbolNotFoundError();
  return func_ptr(handle, uplo, trans, diag, n, AP, x, incx);
}

cublasStatus_t CUBLASWINAPI cublasZtpmv_v2(cublasHandle_t handle,
                                           cublasFillMode_t uplo,
                                           cublasOperation_t trans,
                                           cublasDiagType_t diag, int n,
                                           const cuDoubleComplex *AP,
                                           cuDoubleComplex *x, int incx) {
  using FuncPtr = cublasStatus_t(CUBLASWINAPI *)(
      cublasHandle_t, cublasFillMode_t, cublasOperation_t, cublasDiagType_t,
      int, const cuDoubleComplex *, cuDoubleComplex *, int);
  static auto func_ptr = LoadSymbol<FuncPtr>("mcblasZtpmv");
  if (!func_ptr) return GetSymbolNotFoundError();
  return func_ptr(handle, uplo, trans, diag, n, AP, x, incx);
}

cublasStatus_t CUBLASWINAPI cublasStrsv_v2(
    cublasHandle_t handle, cublasFillMode_t uplo, cublasOperation_t trans,
    cublasDiagType_t diag, int n, const float *A, int lda, float *x, int incx) {
  using FuncPtr = cublasStatus_t(CUBLASWINAPI *)(
      cublasHandle_t, cublasFillMode_t, cublasOperation_t, cublasDiagType_t,
      int, const float *, int, float *, int);
  static auto func_ptr = LoadSymbol<FuncPtr>("mcblasStrsv");
  if (!func_ptr) return GetSymbolNotFoundError();
  return func_ptr(handle, uplo, trans, diag, n, A, lda, x, incx);
}

cublasStatus_t CUBLASWINAPI cublasDtrsv_v2(cublasHandle_t handle,
                                           cublasFillMode_t uplo,
                                           cublasOperation_t trans,
                                           cublasDiagType_t diag, int n,
                                           const double *A, int lda, double *x,
                                           int incx) {
  using FuncPtr = cublasStatus_t(CUBLASWINAPI *)(
      cublasHandle_t, cublasFillMode_t, cublasOperation_t, cublasDiagType_t,
      int, const double *, int, double *, int);
  static auto func_ptr = LoadSymbol<FuncPtr>("mcblasDtrsv");
  if (!func_ptr) return GetSymbolNotFoundError();
  return func_ptr(handle, uplo, trans, diag, n, A, lda, x, incx);
}

cublasStatus_t CUBLASWINAPI cublasCtrsv_v2(cublasHandle_t handle,
                                           cublasFillMode_t uplo,
                                           cublasOperation_t trans,
                                           cublasDiagType_t diag, int n,
                                           const cuComplex *A, int lda,
                                           cuComplex *x, int incx) {
  using FuncPtr = cublasStatus_t(CUBLASWINAPI *)(
      cublasHandle_t, cublasFillMode_t, cublasOperation_t, cublasDiagType_t,
      int, const cuComplex *, int, cuComplex *, int);
  static auto func_ptr = LoadSymbol<FuncPtr>("mcblasCtrsv");
  if (!func_ptr) return GetSymbolNotFoundError();
  return func_ptr(handle, uplo, trans, diag, n, A, lda, x, incx);
}

cublasStatus_t CUBLASWINAPI cublasZtrsv_v2(cublasHandle_t handle,
                                           cublasFillMode_t uplo,
                                           cublasOperation_t trans,
                                           cublasDiagType_t diag, int n,
                                           const cuDoubleComplex *A, int lda,
                                           cuDoubleComplex *x, int incx) {
  using FuncPtr = cublasStatus_t(CUBLASWINAPI *)(
      cublasHandle_t, cublasFillMode_t, cublasOperation_t, cublasDiagType_t,
      int, const cuDoubleComplex *, int, cuDoubleComplex *, int);
  static auto func_ptr = LoadSymbol<FuncPtr>("mcblasZtrsv");
  if (!func_ptr) return GetSymbolNotFoundError();
  return func_ptr(handle, uplo, trans, diag, n, A, lda, x, incx);
}

cublasStatus_t CUBLASWINAPI cublasStpsv_v2(
    cublasHandle_t handle, cublasFillMode_t uplo, cublasOperation_t trans,
    cublasDiagType_t diag, int n, const float *AP, float *x, int incx) {
  using FuncPtr = cublasStatus_t(CUBLASWINAPI *)(
      cublasHandle_t, cublasFillMode_t, cublasOperation_t, cublasDiagType_t,
      int, const float *, float *, int);
  static auto func_ptr = LoadSymbol<FuncPtr>("mcblasStpsv");
  if (!func_ptr) return GetSymbolNotFoundError();
  return func_ptr(handle, uplo, trans, diag, n, AP, x, incx);
}

cublasStatus_t CUBLASWINAPI cublasDtpsv_v2(
    cublasHandle_t handle, cublasFillMode_t uplo, cublasOperation_t trans,
    cublasDiagType_t diag, int n, const double *AP, double *x, int incx) {
  using FuncPtr = cublasStatus_t(CUBLASWINAPI *)(
      cublasHandle_t, cublasFillMode_t, cublasOperation_t, cublasDiagType_t,
      int, const double *, double *, int);
  static auto func_ptr = LoadSymbol<FuncPtr>("mcblasDtpsv");
  if (!func_ptr) return GetSymbolNotFoundError();
  return func_ptr(handle, uplo, trans, diag, n, AP, x, incx);
}

cublasStatus_t CUBLASWINAPI cublasCtpsv_v2(
    cublasHandle_t handle, cublasFillMode_t uplo, cublasOperation_t trans,
    cublasDiagType_t diag, int n, const cuComplex *AP, cuComplex *x, int incx) {
  using FuncPtr = cublasStatus_t(CUBLASWINAPI *)(
      cublasHandle_t, cublasFillMode_t, cublasOperation_t, cublasDiagType_t,
      int, const cuComplex *, cuComplex *, int);
  static auto func_ptr = LoadSymbol<FuncPtr>("mcblasCtpsv");
  if (!func_ptr) return GetSymbolNotFoundError();
  return func_ptr(handle, uplo, trans, diag, n, AP, x, incx);
}

cublasStatus_t CUBLASWINAPI cublasZtpsv_v2(cublasHandle_t handle,
                                           cublasFillMode_t uplo,
                                           cublasOperation_t trans,
                                           cublasDiagType_t diag, int n,
                                           const cuDoubleComplex *AP,
                                           cuDoubleComplex *x, int incx) {
  using FuncPtr = cublasStatus_t(CUBLASWINAPI *)(
      cublasHandle_t, cublasFillMode_t, cublasOperation_t, cublasDiagType_t,
      int, const cuDoubleComplex *, cuDoubleComplex *, int);
  static auto func_ptr = LoadSymbol<FuncPtr>("mcblasZtpsv");
  if (!func_ptr) return GetSymbolNotFoundError();
  return func_ptr(handle, uplo, trans, diag, n, AP, x, incx);
}

cublasStatus_t CUBLASWINAPI cublasStbsv_v2(cublasHandle_t handle,
                                           cublasFillMode_t uplo,
                                           cublasOperation_t trans,
                                           cublasDiagType_t diag, int n, int k,
                                           const float *A, int lda, float *x,
                                           int incx) {
  using FuncPtr = cublasStatus_t(CUBLASWINAPI *)(
      cublasHandle_t, cublasFillMode_t, cublasOperation_t, cublasDiagType_t,
      int, int, const float *, int, float *, int);
  static auto func_ptr = LoadSymbol<FuncPtr>("mcblasStbsv");
  if (!func_ptr) return GetSymbolNotFoundError();
  return func_ptr(handle, uplo, trans, diag, n, k, A, lda, x, incx);
}

cublasStatus_t CUBLASWINAPI cublasDtbsv_v2(cublasHandle_t handle,
                                           cublasFillMode_t uplo,
                                           cublasOperation_t trans,
                                           cublasDiagType_t diag, int n, int k,
                                           const double *A, int lda, double *x,
                                           int incx) {
  using FuncPtr = cublasStatus_t(CUBLASWINAPI *)(
      cublasHandle_t, cublasFillMode_t, cublasOperation_t, cublasDiagType_t,
      int, int, const double *, int, double *, int);
  static auto func_ptr = LoadSymbol<FuncPtr>("mcblasDtbsv");
  if (!func_ptr) return GetSymbolNotFoundError();
  return func_ptr(handle, uplo, trans, diag, n, k, A, lda, x, incx);
}

cublasStatus_t CUBLASWINAPI cublasCtbsv_v2(cublasHandle_t handle,
                                           cublasFillMode_t uplo,
                                           cublasOperation_t trans,
                                           cublasDiagType_t diag, int n, int k,
                                           const cuComplex *A, int lda,
                                           cuComplex *x, int incx) {
  using FuncPtr = cublasStatus_t(CUBLASWINAPI *)(
      cublasHandle_t, cublasFillMode_t, cublasOperation_t, cublasDiagType_t,
      int, int, const cuComplex *, int, cuComplex *, int);
  static auto func_ptr = LoadSymbol<FuncPtr>("mcblasCtbsv");
  if (!func_ptr) return GetSymbolNotFoundError();
  return func_ptr(handle, uplo, trans, diag, n, k, A, lda, x, incx);
}

cublasStatus_t CUBLASWINAPI cublasZtbsv_v2(cublasHandle_t handle,
                                           cublasFillMode_t uplo,
                                           cublasOperation_t trans,
                                           cublasDiagType_t diag, int n, int k,
                                           const cuDoubleComplex *A, int lda,
                                           cuDoubleComplex *x, int incx) {
  using FuncPtr = cublasStatus_t(CUBLASWINAPI *)(
      cublasHandle_t, cublasFillMode_t, cublasOperation_t, cublasDiagType_t,
      int, int, const cuDoubleComplex *, int, cuDoubleComplex *, int);
  static auto func_ptr = LoadSymbol<FuncPtr>("mcblasZtbsv");
  if (!func_ptr) return GetSymbolNotFoundError();
  return func_ptr(handle, uplo, trans, diag, n, k, A, lda, x, incx);
}

cublasStatus_t CUBLASWINAPI
cublasSsymv_v2(cublasHandle_t handle, cublasFillMode_t uplo, int n,
               const float *alpha, /* host or device pointer */
               const float *A, int lda, const float *x, int incx,
               const float *beta, /* host or device pointer */
               float *y, int incy) {
  using FuncPtr = cublasStatus_t(CUBLASWINAPI *)(
      cublasHandle_t, cublasFillMode_t, int, const float *, const float *, int,
      const float *, int, const float *, float *, int);
  static auto func_ptr = LoadSymbol<FuncPtr>("mcblasSsymv");
  if (!func_ptr) return GetSymbolNotFoundError();
  return func_ptr(handle, uplo, n, alpha, A, lda, x, incx, beta, y, incy);
}

cublasStatus_t CUBLASWINAPI
cublasDsymv_v2(cublasHandle_t handle, cublasFillMode_t uplo, int n,
               const double *alpha, /* host or device pointer */
               const double *A, int lda, const double *x, int incx,
               const double *beta, /* host or device pointer */
               double *y, int incy) {
  using FuncPtr = cublasStatus_t(CUBLASWINAPI *)(
      cublasHandle_t, cublasFillMode_t, int, const double *, const double *,
      int, const double *, int, const double *, double *, int);
  static auto func_ptr = LoadSymbol<FuncPtr>("mcblasDsymv");
  if (!func_ptr) return GetSymbolNotFoundError();
  return func_ptr(handle, uplo, n, alpha, A, lda, x, incx, beta, y, incy);
}

cublasStatus_t CUBLASWINAPI
cublasCsymv_v2(cublasHandle_t handle, cublasFillMode_t uplo, int n,
               const cuComplex *alpha, /* host or device pointer */
               const cuComplex *A, int lda, const cuComplex *x, int incx,
               const cuComplex *beta, /* host or device pointer */
               cuComplex *y, int incy) {
  using FuncPtr = cublasStatus_t(CUBLASWINAPI *)(
      cublasHandle_t, cublasFillMode_t, int, const cuComplex *,
      const cuComplex *, int, const cuComplex *, int, const cuComplex *,
      cuComplex *, int);
  static auto func_ptr = LoadSymbol<FuncPtr>("mcblasCsymv");
  if (!func_ptr) return GetSymbolNotFoundError();
  return func_ptr(handle, uplo, n, alpha, A, lda, x, incx, beta, y, incy);
}

cublasStatus_t CUBLASWINAPI cublasZsymv_v2(
    cublasHandle_t handle, cublasFillMode_t uplo, int n,
    const cuDoubleComplex *alpha, /* host or device pointer */
    const cuDoubleComplex *A, int lda, const cuDoubleComplex *x, int incx,
    const cuDoubleComplex *beta, /* host or device pointer */
    cuDoubleComplex *y, int incy) {
  using FuncPtr = cublasStatus_t(CUBLASWINAPI *)(
      cublasHandle_t, cublasFillMode_t, int, const cuDoubleComplex *,
      const cuDoubleComplex *, int, const cuDoubleComplex *, int,
      const cuDoubleComplex *, cuDoubleComplex *, int);
  static auto func_ptr = LoadSymbol<FuncPtr>("mcblasZsymv");
  if (!func_ptr) return GetSymbolNotFoundError();
  return func_ptr(handle, uplo, n, alpha, A, lda, x, incx, beta, y, incy);
}

cublasStatus_t CUBLASWINAPI
cublasChemv_v2(cublasHandle_t handle, cublasFillMode_t uplo, int n,
               const cuComplex *alpha, /* host or device pointer */
               const cuComplex *A, int lda, const cuComplex *x, int incx,
               const cuComplex *beta, /* host or device pointer */
               cuComplex *y, int incy) {
  using FuncPtr = cublasStatus_t(CUBLASWINAPI *)(
      cublasHandle_t, cublasFillMode_t, int, const cuComplex *,
      const cuComplex *, int, const cuComplex *, int, const cuComplex *,
      cuComplex *, int);
  static auto func_ptr = LoadSymbol<FuncPtr>("mcblasChemv");
  if (!func_ptr) return GetSymbolNotFoundError();
  return func_ptr(handle, uplo, n, alpha, A, lda, x, incx, beta, y, incy);
}

cublasStatus_t CUBLASWINAPI cublasZhemv_v2(
    cublasHandle_t handle, cublasFillMode_t uplo, int n,
    const cuDoubleComplex *alpha, /* host or device pointer */
    const cuDoubleComplex *A, int lda, const cuDoubleComplex *x, int incx,
    const cuDoubleComplex *beta, /* host or device pointer */
    cuDoubleComplex *y, int incy) {
  using FuncPtr = cublasStatus_t(CUBLASWINAPI *)(
      cublasHandle_t, cublasFillMode_t, int, const cuDoubleComplex *,
      const cuDoubleComplex *, int, const cuDoubleComplex *, int,
      const cuDoubleComplex *, cuDoubleComplex *, int);
  static auto func_ptr = LoadSymbol<FuncPtr>("mcblasZhemv");
  if (!func_ptr) return GetSymbolNotFoundError();
  return func_ptr(handle, uplo, n, alpha, A, lda, x, incx, beta, y, incy);
}

cublasStatus_t CUBLASWINAPI
cublasSsbmv_v2(cublasHandle_t handle, cublasFillMode_t uplo, int n, int k,
               const float *alpha, /* host or device pointer */
               const float *A, int lda, const float *x, int incx,
               const float *beta, /* host or device pointer */
               float *y, int incy) {
  using FuncPtr = cublasStatus_t(CUBLASWINAPI *)(
      cublasHandle_t, cublasFillMode_t, int, int, const float *, const float *,
      int, const float *, int, const float *, float *, int);
  static auto func_ptr = LoadSymbol<FuncPtr>("mcblasSsbmv");
  if (!func_ptr) return GetSymbolNotFoundError();
  return func_ptr(handle, uplo, n, k, alpha, A, lda, x, incx, beta, y, incy);
}

cublasStatus_t CUBLASWINAPI
cublasDsbmv_v2(cublasHandle_t handle, cublasFillMode_t uplo, int n, int k,
               const double *alpha, /* host or device pointer */
               const double *A, int lda, const double *x, int incx,
               const double *beta, /* host or device pointer */
               double *y, int incy) {
  using FuncPtr = cublasStatus_t(CUBLASWINAPI *)(
      cublasHandle_t, cublasFillMode_t, int, int, const double *,
      const double *, int, const double *, int, const double *, double *, int);
  static auto func_ptr = LoadSymbol<FuncPtr>("mcblasDsbmv");
  if (!func_ptr) return GetSymbolNotFoundError();
  return func_ptr(handle, uplo, n, k, alpha, A, lda, x, incx, beta, y, incy);
}

cublasStatus_t CUBLASWINAPI
cublasChbmv_v2(cublasHandle_t handle, cublasFillMode_t uplo, int n, int k,
               const cuComplex *alpha, /* host or device pointer */
               const cuComplex *A, int lda, const cuComplex *x, int incx,
               const cuComplex *beta, /* host or device pointer */
               cuComplex *y, int incy) {
  using FuncPtr = cublasStatus_t(CUBLASWINAPI *)(
      cublasHandle_t, cublasFillMode_t, int, int, const cuComplex *,
      const cuComplex *, int, const cuComplex *, int, const cuComplex *,
      cuComplex *, int);
  static auto func_ptr = LoadSymbol<FuncPtr>("mcblasChbmv");
  if (!func_ptr) return GetSymbolNotFoundError();
  return func_ptr(handle, uplo, n, k, alpha, A, lda, x, incx, beta, y, incy);
}

cublasStatus_t CUBLASWINAPI cublasZhbmv_v2(
    cublasHandle_t handle, cublasFillMode_t uplo, int n, int k,
    const cuDoubleComplex *alpha, /* host or device pointer */
    const cuDoubleComplex *A, int lda, const cuDoubleComplex *x, int incx,
    const cuDoubleComplex *beta, /* host or device pointer */
    cuDoubleComplex *y, int incy) {
  using FuncPtr = cublasStatus_t(CUBLASWINAPI *)(
      cublasHandle_t, cublasFillMode_t, int, int, const cuDoubleComplex *,
      const cuDoubleComplex *, int, const cuDoubleComplex *, int,
      const cuDoubleComplex *, cuDoubleComplex *, int);
  static auto func_ptr = LoadSymbol<FuncPtr>("mcblasZhbmv");
  if (!func_ptr) return GetSymbolNotFoundError();
  return func_ptr(handle, uplo, n, k, alpha, A, lda, x, incx, beta, y, incy);
}

cublasStatus_t CUBLASWINAPI
cublasSspmv_v2(cublasHandle_t handle, cublasFillMode_t uplo, int n,
               const float *alpha, /* host or device pointer */
               const float *AP, const float *x, int incx,
               const float *beta, /* host or device pointer */
               float *y, int incy) {
  using FuncPtr = cublasStatus_t(CUBLASWINAPI *)(
      cublasHandle_t, cublasFillMode_t, int, const float *, const float *,
      const float *, int, const float *, float *, int);
  static auto func_ptr = LoadSymbol<FuncPtr>("mcblasSspmv");
  if (!func_ptr) return GetSymbolNotFoundError();
  return func_ptr(handle, uplo, n, alpha, AP, x, incx, beta, y, incy);
}

cublasStatus_t CUBLASWINAPI
cublasDspmv_v2(cublasHandle_t handle, cublasFillMode_t uplo, int n,
               const double *alpha, /* host or device pointer */
               const double *AP, const double *x, int incx,
               const double *beta, /* host or device pointer */
               double *y, int incy) {
  using FuncPtr = cublasStatus_t(CUBLASWINAPI *)(
      cublasHandle_t, cublasFillMode_t, int, const double *, const double *,
      const double *, int, const double *, double *, int);
  static auto func_ptr = LoadSymbol<FuncPtr>("mcblasDspmv");
  if (!func_ptr) return GetSymbolNotFoundError();
  return func_ptr(handle, uplo, n, alpha, AP, x, incx, beta, y, incy);
}

cublasStatus_t CUBLASWINAPI
cublasChpmv_v2(cublasHandle_t handle, cublasFillMode_t uplo, int n,
               const cuComplex *alpha, /* host or device pointer */
               const cuComplex *AP, const cuComplex *x, int incx,
               const cuComplex *beta, /* host or device pointer */
               cuComplex *y, int incy) {
  using FuncPtr = cublasStatus_t(CUBLASWINAPI *)(
      cublasHandle_t, cublasFillMode_t, int, const cuComplex *,
      const cuComplex *, const cuComplex *, int, const cuComplex *, cuComplex *,
      int);
  static auto func_ptr = LoadSymbol<FuncPtr>("mcblasChpmv");
  if (!func_ptr) return GetSymbolNotFoundError();
  return func_ptr(handle, uplo, n, alpha, AP, x, incx, beta, y, incy);
}

cublasStatus_t CUBLASWINAPI
cublasZhpmv_v2(cublasHandle_t handle, cublasFillMode_t uplo, int n,
               const cuDoubleComplex *alpha, /* host or device pointer */
               const cuDoubleComplex *AP, const cuDoubleComplex *x, int incx,
               const cuDoubleComplex *beta, /* host or device pointer */
               cuDoubleComplex *y, int incy) {
  using FuncPtr = cublasStatus_t(CUBLASWINAPI *)(
      cublasHandle_t, cublasFillMode_t, int, const cuDoubleComplex *,
      const cuDoubleComplex *, const cuDoubleComplex *, int,
      const cuDoubleComplex *, cuDoubleComplex *, int);
  static auto func_ptr = LoadSymbol<FuncPtr>("mcblasZhpmv");
  if (!func_ptr) return GetSymbolNotFoundError();
  return func_ptr(handle, uplo, n, alpha, AP, x, incx, beta, y, incy);
}

cublasStatus_t CUBLASWINAPI cublasSger_v2(
    cublasHandle_t handle, int m, int n,
    const float *alpha, /* host or device pointer */
    const float *x, int incx, const float *y, int incy, float *A, int lda) {
  using FuncPtr = cublasStatus_t(CUBLASWINAPI *)(
      cublasHandle_t, int, int, const float *, const float *, int,
      const float *, int, float *, int);
  static auto func_ptr = LoadSymbol<FuncPtr>("mcblasSger");
  if (!func_ptr) return GetSymbolNotFoundError();
  return func_ptr(handle, m, n, alpha, x, incx, y, incy, A, lda);
}

cublasStatus_t CUBLASWINAPI cublasDger_v2(
    cublasHandle_t handle, int m, int n,
    const double *alpha, /* host or device pointer */
    const double *x, int incx, const double *y, int incy, double *A, int lda) {
  using FuncPtr = cublasStatus_t(CUBLASWINAPI *)(
      cublasHandle_t, int, int, const double *, const double *, int,
      const double *, int, double *, int);
  static auto func_ptr = LoadSymbol<FuncPtr>("mcblasDger");
  if (!func_ptr) return GetSymbolNotFoundError();
  return func_ptr(handle, m, n, alpha, x, incx, y, incy, A, lda);
}

cublasStatus_t CUBLASWINAPI
cublasCgeru_v2(cublasHandle_t handle, int m, int n,
               const cuComplex *alpha, /* host or device pointer */
               const cuComplex *x, int incx, const cuComplex *y, int incy,
               cuComplex *A, int lda) {
  using FuncPtr = cublasStatus_t(CUBLASWINAPI *)(
      cublasHandle_t, int, int, const cuComplex *, const cuComplex *, int,
      const cuComplex *, int, cuComplex *, int);
  static auto func_ptr = LoadSymbol<FuncPtr>("mcblasCgeru");
  if (!func_ptr) return GetSymbolNotFoundError();
  return func_ptr(handle, m, n, alpha, x, incx, y, incy, A, lda);
}

cublasStatus_t CUBLASWINAPI
cublasCgerc_v2(cublasHandle_t handle, int m, int n,
               const cuComplex *alpha, /* host or device pointer */
               const cuComplex *x, int incx, const cuComplex *y, int incy,
               cuComplex *A, int lda) {
  using FuncPtr = cublasStatus_t(CUBLASWINAPI *)(
      cublasHandle_t, int, int, const cuComplex *, const cuComplex *, int,
      const cuComplex *, int, cuComplex *, int);
  static auto func_ptr = LoadSymbol<FuncPtr>("mcblasCgerc");
  if (!func_ptr) return GetSymbolNotFoundError();
  return func_ptr(handle, m, n, alpha, x, incx, y, incy, A, lda);
}

cublasStatus_t CUBLASWINAPI
cublasZgeru_v2(cublasHandle_t handle, int m, int n,
               const cuDoubleComplex *alpha, /* host or device pointer */
               const cuDoubleComplex *x, int incx, const cuDoubleComplex *y,
               int incy, cuDoubleComplex *A, int lda) {
  using FuncPtr = cublasStatus_t(CUBLASWINAPI *)(
      cublasHandle_t, int, int, const cuDoubleComplex *,
      const cuDoubleComplex *, int, const cuDoubleComplex *, int,
      cuDoubleComplex *, int);
  static auto func_ptr = LoadSymbol<FuncPtr>("mcblasZgeru");
  if (!func_ptr) return GetSymbolNotFoundError();
  return func_ptr(handle, m, n, alpha, x, incx, y, incy, A, lda);
}

cublasStatus_t CUBLASWINAPI
cublasZgerc_v2(cublasHandle_t handle, int m, int n,
               const cuDoubleComplex *alpha, /* host or device pointer */
               const cuDoubleComplex *x, int incx, const cuDoubleComplex *y,
               int incy, cuDoubleComplex *A, int lda) {
  using FuncPtr = cublasStatus_t(CUBLASWINAPI *)(
      cublasHandle_t, int, int, const cuDoubleComplex *,
      const cuDoubleComplex *, int, const cuDoubleComplex *, int,
      cuDoubleComplex *, int);
  static auto func_ptr = LoadSymbol<FuncPtr>("mcblasZgerc");
  if (!func_ptr) return GetSymbolNotFoundError();
  return func_ptr(handle, m, n, alpha, x, incx, y, incy, A, lda);
}

cublasStatus_t CUBLASWINAPI
cublasSsyr_v2(cublasHandle_t handle, cublasFillMode_t uplo, int n,
              const float *alpha, /* host or device pointer */
              const float *x, int incx, float *A, int lda) {
  using FuncPtr = cublasStatus_t(CUBLASWINAPI *)(
      cublasHandle_t, cublasFillMode_t, int, const float *, const float *, int,
      float *, int);
  static auto func_ptr = LoadSymbol<FuncPtr>("mcblasSsyr");
  if (!func_ptr) return GetSymbolNotFoundError();
  return func_ptr(handle, uplo, n, alpha, x, incx, A, lda);
}

cublasStatus_t CUBLASWINAPI
cublasDsyr_v2(cublasHandle_t handle, cublasFillMode_t uplo, int n,
              const double *alpha, /* host or device pointer */
              const double *x, int incx, double *A, int lda) {
  using FuncPtr = cublasStatus_t(CUBLASWINAPI *)(
      cublasHandle_t, cublasFillMode_t, int, const double *, const double *,
      int, double *, int);
  static auto func_ptr = LoadSymbol<FuncPtr>("mcblasDsyr");
  if (!func_ptr) return GetSymbolNotFoundError();
  return func_ptr(handle, uplo, n, alpha, x, incx, A, lda);
}

cublasStatus_t CUBLASWINAPI
cublasCsyr_v2(cublasHandle_t handle, cublasFillMode_t uplo, int n,
              const cuComplex *alpha, /* host or device pointer */
              const cuComplex *x, int incx, cuComplex *A, int lda) {
  using FuncPtr = cublasStatus_t(CUBLASWINAPI *)(
      cublasHandle_t, cublasFillMode_t, int, const cuComplex *,
      const cuComplex *, int, cuComplex *, int);
  static auto func_ptr = LoadSymbol<FuncPtr>("mcblasCsyr");
  if (!func_ptr) return GetSymbolNotFoundError();
  return func_ptr(handle, uplo, n, alpha, x, incx, A, lda);
}

cublasStatus_t CUBLASWINAPI
cublasZsyr_v2(cublasHandle_t handle, cublasFillMode_t uplo, int n,
              const cuDoubleComplex *alpha, /* host or device pointer */
              const cuDoubleComplex *x, int incx, cuDoubleComplex *A, int lda) {
  using FuncPtr = cublasStatus_t(CUBLASWINAPI *)(
      cublasHandle_t, cublasFillMode_t, int, const cuDoubleComplex *,
      const cuDoubleComplex *, int, cuDoubleComplex *, int);
  static auto func_ptr = LoadSymbol<FuncPtr>("mcblasZsyr");
  if (!func_ptr) return GetSymbolNotFoundError();
  return func_ptr(handle, uplo, n, alpha, x, incx, A, lda);
}

cublasStatus_t CUBLASWINAPI
cublasCher_v2(cublasHandle_t handle, cublasFillMode_t uplo, int n,
              const float *alpha, /* host or device pointer */
              const cuComplex *x, int incx, cuComplex *A, int lda) {
  using FuncPtr = cublasStatus_t(CUBLASWINAPI *)(
      cublasHandle_t, cublasFillMode_t, int, const float *, const cuComplex *,
      int, cuComplex *, int);
  static auto func_ptr = LoadSymbol<FuncPtr>("mcblasCher");
  if (!func_ptr) return GetSymbolNotFoundError();
  return func_ptr(handle, uplo, n, alpha, x, incx, A, lda);
}

cublasStatus_t CUBLASWINAPI
cublasZher_v2(cublasHandle_t handle, cublasFillMode_t uplo, int n,
              const double *alpha, /* host or device pointer */
              const cuDoubleComplex *x, int incx, cuDoubleComplex *A, int lda) {
  using FuncPtr = cublasStatus_t(CUBLASWINAPI *)(
      cublasHandle_t, cublasFillMode_t, int, const double *,
      const cuDoubleComplex *, int, cuDoubleComplex *, int);
  static auto func_ptr = LoadSymbol<FuncPtr>("mcblasZher");
  if (!func_ptr) return GetSymbolNotFoundError();
  return func_ptr(handle, uplo, n, alpha, x, incx, A, lda);
}

cublasStatus_t CUBLASWINAPI
cublasSspr_v2(cublasHandle_t handle, cublasFillMode_t uplo, int n,
              const float *alpha, /* host or device pointer */
              const float *x, int incx, float *AP) {
  using FuncPtr = cublasStatus_t(CUBLASWINAPI *)(
      cublasHandle_t, cublasFillMode_t, int, const float *, const float *, int,
      float *);
  static auto func_ptr = LoadSymbol<FuncPtr>("mcblasSspr");
  if (!func_ptr) return GetSymbolNotFoundError();
  return func_ptr(handle, uplo, n, alpha, x, incx, AP);
}

cublasStatus_t CUBLASWINAPI
cublasDspr_v2(cublasHandle_t handle, cublasFillMode_t uplo, int n,
              const double *alpha, /* host or device pointer */
              const double *x, int incx, double *AP) {
  using FuncPtr = cublasStatus_t(CUBLASWINAPI *)(
      cublasHandle_t, cublasFillMode_t, int, const double *, const double *,
      int, double *);
  static auto func_ptr = LoadSymbol<FuncPtr>("mcblasDspr");
  if (!func_ptr) return GetSymbolNotFoundError();
  return func_ptr(handle, uplo, n, alpha, x, incx, AP);
}

cublasStatus_t CUBLASWINAPI
cublasChpr_v2(cublasHandle_t handle, cublasFillMode_t uplo, int n,
              const float *alpha, /* host or device pointer */
              const cuComplex *x, int incx, cuComplex *AP) {
  using FuncPtr = cublasStatus_t(CUBLASWINAPI *)(
      cublasHandle_t, cublasFillMode_t, int, const float *, const cuComplex *,
      int, cuComplex *);
  static auto func_ptr = LoadSymbol<FuncPtr>("mcblasChpr");
  if (!func_ptr) return GetSymbolNotFoundError();
  return func_ptr(handle, uplo, n, alpha, x, incx, AP);
}

cublasStatus_t CUBLASWINAPI
cublasZhpr_v2(cublasHandle_t handle, cublasFillMode_t uplo, int n,
              const double *alpha, /* host or device pointer */
              const cuDoubleComplex *x, int incx, cuDoubleComplex *AP) {
  using FuncPtr = cublasStatus_t(CUBLASWINAPI *)(
      cublasHandle_t, cublasFillMode_t, int, const double *,
      const cuDoubleComplex *, int, cuDoubleComplex *);
  static auto func_ptr = LoadSymbol<FuncPtr>("mcblasZhpr");
  if (!func_ptr) return GetSymbolNotFoundError();
  return func_ptr(handle, uplo, n, alpha, x, incx, AP);
}

cublasStatus_t CUBLASWINAPI cublasSsyr2_v2(
    cublasHandle_t handle, cublasFillMode_t uplo, int n,
    const float *alpha, /* host or device pointer */
    const float *x, int incx, const float *y, int incy, float *A, int lda) {
  using FuncPtr = cublasStatus_t(CUBLASWINAPI *)(
      cublasHandle_t, cublasFillMode_t, int, const float *, const float *, int,
      const float *, int, float *, int);
  static auto func_ptr = LoadSymbol<FuncPtr>("mcblasSsyr2");
  if (!func_ptr) return GetSymbolNotFoundError();
  return func_ptr(handle, uplo, n, alpha, x, incx, y, incy, A, lda);
}

cublasStatus_t CUBLASWINAPI cublasDsyr2_v2(
    cublasHandle_t handle, cublasFillMode_t uplo, int n,
    const double *alpha, /* host or device pointer */
    const double *x, int incx, const double *y, int incy, double *A, int lda) {
  using FuncPtr = cublasStatus_t(CUBLASWINAPI *)(
      cublasHandle_t, cublasFillMode_t, int, const double *, const double *,
      int, const double *, int, double *, int);
  static auto func_ptr = LoadSymbol<FuncPtr>("mcblasDsyr2");
  if (!func_ptr) return GetSymbolNotFoundError();
  return func_ptr(handle, uplo, n, alpha, x, incx, y, incy, A, lda);
}

cublasStatus_t CUBLASWINAPI
cublasCsyr2_v2(cublasHandle_t handle, cublasFillMode_t uplo, int n,
               const cuComplex *alpha, /* host or device pointer */
               const cuComplex *x, int incx, const cuComplex *y, int incy,
               cuComplex *A, int lda) {
  using FuncPtr = cublasStatus_t(CUBLASWINAPI *)(
      cublasHandle_t, cublasFillMode_t, int, const cuComplex *,
      const cuComplex *, int, const cuComplex *, int, cuComplex *, int);
  static auto func_ptr = LoadSymbol<FuncPtr>("mcblasCsyr2");
  if (!func_ptr) return GetSymbolNotFoundError();
  return func_ptr(handle, uplo, n, alpha, x, incx, y, incy, A, lda);
}

cublasStatus_t CUBLASWINAPI
cublasZsyr2_v2(cublasHandle_t handle, cublasFillMode_t uplo, int n,
               const cuDoubleComplex *alpha, /* host or device pointer */
               const cuDoubleComplex *x, int incx, const cuDoubleComplex *y,
               int incy, cuDoubleComplex *A, int lda) {
  using FuncPtr = cublasStatus_t(CUBLASWINAPI *)(
      cublasHandle_t, cublasFillMode_t, int, const cuDoubleComplex *,
      const cuDoubleComplex *, int, const cuDoubleComplex *, int,
      cuDoubleComplex *, int);
  static auto func_ptr = LoadSymbol<FuncPtr>("mcblasZsyr2");
  if (!func_ptr) return GetSymbolNotFoundError();
  return func_ptr(handle, uplo, n, alpha, x, incx, y, incy, A, lda);
}

cublasStatus_t CUBLASWINAPI
cublasCher2_v2(cublasHandle_t handle, cublasFillMode_t uplo, int n,
               const cuComplex *alpha, /* host or device pointer */
               const cuComplex *x, int incx, const cuComplex *y, int incy,
               cuComplex *A, int lda) {
  using FuncPtr = cublasStatus_t(CUBLASWINAPI *)(
      cublasHandle_t, cublasFillMode_t, int, const cuComplex *,
      const cuComplex *, int, const cuComplex *, int, cuComplex *, int);
  static auto func_ptr = LoadSymbol<FuncPtr>("mcblasCher2");
  if (!func_ptr) return GetSymbolNotFoundError();
  return func_ptr(handle, uplo, n, alpha, x, incx, y, incy, A, lda);
}

cublasStatus_t CUBLASWINAPI
cublasZher2_v2(cublasHandle_t handle, cublasFillMode_t uplo, int n,
               const cuDoubleComplex *alpha, /* host or device pointer */
               const cuDoubleComplex *x, int incx, const cuDoubleComplex *y,
               int incy, cuDoubleComplex *A, int lda) {
  using FuncPtr = cublasStatus_t(CUBLASWINAPI *)(
      cublasHandle_t, cublasFillMode_t, int, const cuDoubleComplex *,
      const cuDoubleComplex *, int, const cuDoubleComplex *, int,
      cuDoubleComplex *, int);
  static auto func_ptr = LoadSymbol<FuncPtr>("mcblasZher2");
  if (!func_ptr) return GetSymbolNotFoundError();
  return func_ptr(handle, uplo, n, alpha, x, incx, y, incy, A, lda);
}

cublasStatus_t CUBLASWINAPI
cublasSspr2_v2(cublasHandle_t handle, cublasFillMode_t uplo, int n,
               const float *alpha, /* host or device pointer */
               const float *x, int incx, const float *y, int incy, float *AP) {
  using FuncPtr = cublasStatus_t(CUBLASWINAPI *)(
      cublasHandle_t, cublasFillMode_t, int, const float *, const float *, int,
      const float *, int, float *);
  static auto func_ptr = LoadSymbol<FuncPtr>("mcblasSspr2");
  if (!func_ptr) return GetSymbolNotFoundError();
  return func_ptr(handle, uplo, n, alpha, x, incx, y, incy, AP);
}

cublasStatus_t CUBLASWINAPI cublasDspr2_v2(
    cublasHandle_t handle, cublasFillMode_t uplo, int n,
    const double *alpha, /* host or device pointer */
    const double *x, int incx, const double *y, int incy, double *AP) {
  using FuncPtr = cublasStatus_t(CUBLASWINAPI *)(
      cublasHandle_t, cublasFillMode_t, int, const double *, const double *,
      int, const double *, int, double *);
  static auto func_ptr = LoadSymbol<FuncPtr>("mcblasDspr2");
  if (!func_ptr) return GetSymbolNotFoundError();
  return func_ptr(handle, uplo, n, alpha, x, incx, y, incy, AP);
}

cublasStatus_t CUBLASWINAPI cublasChpr2_v2(
    cublasHandle_t handle, cublasFillMode_t uplo, int n,
    const cuComplex *alpha, /* host or device pointer */
    const cuComplex *x, int incx, const cuComplex *y, int incy, cuComplex *AP) {
  using FuncPtr = cublasStatus_t(CUBLASWINAPI *)(
      cublasHandle_t, cublasFillMode_t, int, const cuComplex *,
      const cuComplex *, int, const cuComplex *, int, cuComplex *);
  static auto func_ptr = LoadSymbol<FuncPtr>("mcblasChpr2");
  if (!func_ptr) return GetSymbolNotFoundError();
  return func_ptr(handle, uplo, n, alpha, x, incx, y, incy, AP);
}

cublasStatus_t CUBLASWINAPI
cublasZhpr2_v2(cublasHandle_t handle, cublasFillMode_t uplo, int n,
               const cuDoubleComplex *alpha, /* host or device pointer */
               const cuDoubleComplex *x, int incx, const cuDoubleComplex *y,
               int incy, cuDoubleComplex *AP) {
  using FuncPtr = cublasStatus_t(CUBLASWINAPI *)(
      cublasHandle_t, cublasFillMode_t, int, const cuDoubleComplex *,
      const cuDoubleComplex *, int, const cuDoubleComplex *, int,
      cuDoubleComplex *);
  static auto func_ptr = LoadSymbol<FuncPtr>("mcblasZhpr2");
  if (!func_ptr) return GetSymbolNotFoundError();
  return func_ptr(handle, uplo, n, alpha, x, incx, y, incy, AP);
}

cublasStatus_t CUBLASWINAPI cublasSgemvBatched(
    cublasHandle_t handle, cublasOperation_t trans, int m, int n,
    const float *alpha, /* host or device pointer */
    const float *const Aarray[], int lda, const float *const xarray[], int incx,
    const float *beta, /* host or device pointer */
    float *const yarray[], int incy, int batchCount) {
  using FuncPtr = cublasStatus_t(CUBLASWINAPI *)(
      cublasHandle_t, cublasOperation_t, int, int, const float *,
      const float *const[], int, const float *const[], int, const float *,
      float *const[], int, int);
  static auto func_ptr = LoadSymbol<FuncPtr>("mcblasSgemvBatched");
  if (!func_ptr) return GetSymbolNotFoundError();
  return func_ptr(handle, trans, m, n, alpha, Aarray, lda, xarray, incx, beta,
                  yarray, incy, batchCount);
}

cublasStatus_t CUBLASWINAPI cublasDgemvBatched(
    cublasHandle_t handle, cublasOperation_t trans, int m, int n,
    const double *alpha, /* host or device pointer */
    const double *const Aarray[], int lda, const double *const xarray[],
    int incx, const double *beta, /* host or device pointer */
    double *const yarray[], int incy, int batchCount) {
  using FuncPtr = cublasStatus_t(CUBLASWINAPI *)(
      cublasHandle_t, cublasOperation_t, int, int, const double *,
      const double *const[], int, const double *const[], int, const double *,
      double *const[], int, int);
  static auto func_ptr = LoadSymbol<FuncPtr>("mcblasDgemvBatched");
  if (!func_ptr) return GetSymbolNotFoundError();
  return func_ptr(handle, trans, m, n, alpha, Aarray, lda, xarray, incx, beta,
                  yarray, incy, batchCount);
}

cublasStatus_t CUBLASWINAPI cublasCgemvBatched(
    cublasHandle_t handle, cublasOperation_t trans, int m, int n,
    const cuComplex *alpha, /* host or device pointer */
    const cuComplex *const Aarray[], int lda, const cuComplex *const xarray[],
    int incx, const cuComplex *beta, /* host or device pointer */
    cuComplex *const yarray[], int incy, int batchCount) {
  using FuncPtr = cublasStatus_t(CUBLASWINAPI *)(
      cublasHandle_t, cublasOperation_t, int, int, const cuComplex *,
      const cuComplex *const[], int, const cuComplex *const[], int,
      const cuComplex *, cuComplex *const[], int, int);
  static auto func_ptr = LoadSymbol<FuncPtr>("mcblasCgemvBatched");
  if (!func_ptr) return GetSymbolNotFoundError();
  return func_ptr(handle, trans, m, n, alpha, Aarray, lda, xarray, incx, beta,
                  yarray, incy, batchCount);
}

cublasStatus_t CUBLASWINAPI
cublasZgemvBatched(cublasHandle_t handle, cublasOperation_t trans, int m, int n,
                   const cuDoubleComplex *alpha, /* host or device pointer */
                   const cuDoubleComplex *const Aarray[], int lda,
                   const cuDoubleComplex *const xarray[], int incx,
                   const cuDoubleComplex *beta, /* host or device pointer */
                   cuDoubleComplex *const yarray[], int incy, int batchCount) {
  using FuncPtr = cublasStatus_t(CUBLASWINAPI *)(
      cublasHandle_t, cublasOperation_t, int, int, const cuDoubleComplex *,
      const cuDoubleComplex *const[], int, const cuDoubleComplex *const[], int,
      const cuDoubleComplex *, cuDoubleComplex *const[], int, int);
  static auto func_ptr = LoadSymbol<FuncPtr>("mcblasZgemvBatched");
  if (!func_ptr) return GetSymbolNotFoundError();
  return func_ptr(handle, trans, m, n, alpha, Aarray, lda, xarray, incx, beta,
                  yarray, incy, batchCount);
}

cublasStatus_t CUBLASWINAPI cublasSgemvStridedBatched(
    cublasHandle_t handle, cublasOperation_t trans, int m, int n,
    const float *alpha,                             /* host or device pointer */
    const float *A, int lda, long long int strideA, /* purposely signed */
    const float *x, int incx, long long int stridex,
    const float *beta, /* host or device pointer */
    float *y, int incy, long long int stridey, int batchCount) {
  using FuncPtr = cublasStatus_t(CUBLASWINAPI *)(
      cublasHandle_t, cublasOperation_t, int, int, const float *, const float *,
      int, long long, const float *, int, long long, const float *, float *,
      int, long long, int);
  static auto func_ptr = LoadSymbol<FuncPtr>("mcblasSgemvStridedBatched");
  if (!func_ptr) return GetSymbolNotFoundError();
  return func_ptr(handle, trans, m, n, alpha, A, lda, strideA, x, incx, stridex,
                  beta, y, incy, stridey, batchCount);
}

cublasStatus_t CUBLASWINAPI cublasDgemvStridedBatched(
    cublasHandle_t handle, cublasOperation_t trans, int m, int n,
    const double *alpha, /* host or device pointer */
    const double *A, int lda, long long int strideA, /* purposely signed */
    const double *x, int incx, long long int stridex,
    const double *beta, /* host or device pointer */
    double *y, int incy, long long int stridey, int batchCount) {
  using FuncPtr = cublasStatus_t(CUBLASWINAPI *)(
      cublasHandle_t, cublasOperation_t, int, int, const double *,
      const double *, int, long long, const double *, int, long long,
      const double *, double *, int, long long, int);
  static auto func_ptr = LoadSymbol<FuncPtr>("mcblasDgemvStridedBatched");
  if (!func_ptr) return GetSymbolNotFoundError();
  return func_ptr(handle, trans, m, n, alpha, A, lda, strideA, x, incx, stridex,
                  beta, y, incy, stridey, batchCount);
}

cublasStatus_t CUBLASWINAPI cublasCgemvStridedBatched(
    cublasHandle_t handle, cublasOperation_t trans, int m, int n,
    const cuComplex *alpha, /* host or device pointer */
    const cuComplex *A, int lda, long long int strideA, /* purposely signed */
    const cuComplex *x, int incx, long long int stridex,
    const cuComplex *beta, /* host or device pointer */
    cuComplex *y, int incy, long long int stridey, int batchCount) {
  using FuncPtr = cublasStatus_t(CUBLASWINAPI *)(
      cublasHandle_t, cublasOperation_t, int, int, const cuComplex *,
      const cuComplex *, int, long long, const cuComplex *, int, long long,
      const cuComplex *, cuComplex *, int, long long, int);
  static auto func_ptr = LoadSymbol<FuncPtr>("mcblasCgemvStridedBatched");
  if (!func_ptr) return GetSymbolNotFoundError();
  return func_ptr(handle, trans, m, n, alpha, A, lda, strideA, x, incx, stridex,
                  beta, y, incy, stridey, batchCount);
}

cublasStatus_t CUBLASWINAPI cublasZgemvStridedBatched(
    cublasHandle_t handle, cublasOperation_t trans, int m, int n,
    const cuDoubleComplex *alpha, /* host or device pointer */
    const cuDoubleComplex *A, int lda,
    long long int strideA, /* purposely signed */
    const cuDoubleComplex *x, int incx, long long int stridex,
    const cuDoubleComplex *beta, /* host or device pointer */
    cuDoubleComplex *y, int incy, long long int stridey, int batchCount) {
  using FuncPtr = cublasStatus_t(CUBLASWINAPI *)(
      cublasHandle_t, cublasOperation_t, int, int, const cuDoubleComplex *,
      const cuDoubleComplex *, int, long long, const cuDoubleComplex *, int,
      long long, const cuDoubleComplex *, cuDoubleComplex *, int, long long,
      int);
  static auto func_ptr = LoadSymbol<FuncPtr>("mcblasZgemvStridedBatched");
  if (!func_ptr) return GetSymbolNotFoundError();
  return func_ptr(handle, trans, m, n, alpha, A, lda, strideA, x, incx, stridex,
                  beta, y, incy, stridey, batchCount);
}

cublasStatus_t CUBLASWINAPI cublasSgemm_v2(
    cublasHandle_t handle, cublasOperation_t transa, cublasOperation_t transb,
    int m, int n, int k, const float *alpha, /* host or device pointer */
    const float *A, int lda, const float *B, int ldb,
    const float *beta, /* host or device pointer */
    float *C, int ldc) {
  using FuncPtr = cublasStatus_t(CUBLASWINAPI *)(
      cublasHandle_t, cublasOperation_t, cublasOperation_t, int, int, int,
      const float *, const float *, int, const float *, int, const float *,
      float *, int);
  static auto func_ptr = LoadSymbol<FuncPtr>("mcblasSgemm");
  if (!func_ptr) return GetSymbolNotFoundError();
  return func_ptr(handle, transa, transb, m, n, k, alpha, A, lda, B, ldb, beta,
                  C, ldc);
}

cublasStatus_t CUBLASWINAPI cublasDgemm_v2(
    cublasHandle_t handle, cublasOperation_t transa, cublasOperation_t transb,
    int m, int n, int k, const double *alpha, /* host or device pointer */
    const double *A, int lda, const double *B, int ldb,
    const double *beta, /* host or device pointer */
    double *C, int ldc) {
  using FuncPtr = cublasStatus_t(CUBLASWINAPI *)(
      cublasHandle_t, cublasOperation_t, cublasOperation_t, int, int, int,
      const double *, const double *, int, const double *, int, const double *,
      double *, int);
  static auto func_ptr = LoadSymbol<FuncPtr>("mcblasDgemm");
  if (!func_ptr) return GetSymbolNotFoundError();
  return func_ptr(handle, transa, transb, m, n, k, alpha, A, lda, B, ldb, beta,
                  C, ldc);
}

cublasStatus_t CUBLASWINAPI cublasCgemm_v2(
    cublasHandle_t handle, cublasOperation_t transa, cublasOperation_t transb,
    int m, int n, int k, const cuComplex *alpha, /* host or device pointer */
    const cuComplex *A, int lda, const cuComplex *B, int ldb,
    const cuComplex *beta, /* host or device pointer */
    cuComplex *C, int ldc) {
  using FuncPtr = cublasStatus_t(CUBLASWINAPI *)(
      cublasHandle_t, cublasOperation_t, cublasOperation_t, int, int, int,
      const cuComplex *, const cuComplex *, int, const cuComplex *, int,
      const cuComplex *, cuComplex *, int);
  static auto func_ptr = LoadSymbol<FuncPtr>("mcblasCgemm");
  if (!func_ptr) return GetSymbolNotFoundError();
  return func_ptr(handle, transa, transb, m, n, k, alpha, A, lda, B, ldb, beta,
                  C, ldc);
}

cublasStatus_t CUBLASWINAPI cublasCgemm3m(
    cublasHandle_t handle, cublasOperation_t transa, cublasOperation_t transb,
    int m, int n, int k, const cuComplex *alpha, /* host or device pointer */
    const cuComplex *A, int lda, const cuComplex *B, int ldb,
    const cuComplex *beta, /* host or device pointer */
    cuComplex *C, int ldc) {
  using FuncPtr = cublasStatus_t(CUBLASWINAPI *)(
      cublasHandle_t, cublasOperation_t, cublasOperation_t, int, int, int,
      const cuComplex *, const cuComplex *, int, const cuComplex *, int,
      const cuComplex *, cuComplex *, int);
  static auto func_ptr = LoadSymbol<FuncPtr>("mcblasCgemm3m");
  if (!func_ptr) return GetSymbolNotFoundError();
  return func_ptr(handle, transa, transb, m, n, k, alpha, A, lda, B, ldb, beta,
                  C, ldc);
}

cublasStatus_t CUBLASWINAPI cublasCgemm3mEx(
    cublasHandle_t handle, cublasOperation_t transa, cublasOperation_t transb,
    int m, int n, int k, const cuComplex *alpha, const void *A,
    cudaDataType Atype, int lda, const void *B, cudaDataType Btype, int ldb,
    const cuComplex *beta, void *C, cudaDataType Ctype, int ldc) {
  using FuncPtr = cublasStatus_t(CUBLASWINAPI *)(
      cublasHandle_t, cublasOperation_t, cublasOperation_t, int, int, int,
      const cuComplex *, const void *, cudaDataType, int, const void *,
      cudaDataType, int, const cuComplex *, void *, cudaDataType, int);
  static auto func_ptr = LoadSymbol<FuncPtr>("mcblasCgemm3mEx");
  if (!func_ptr) return GetSymbolNotFoundError();
  return func_ptr(handle, transa, transb, m, n, k, alpha, A, Atype, lda, B,
                  Btype, ldb, beta, C, Ctype, ldc);
}

cublasStatus_t CUBLASWINAPI cublasZgemm_v2(
    cublasHandle_t handle, cublasOperation_t transa, cublasOperation_t transb,
    int m, int n, int k,
    const cuDoubleComplex *alpha, /* host or device pointer */
    const cuDoubleComplex *A, int lda, const cuDoubleComplex *B, int ldb,
    const cuDoubleComplex *beta, /* host or device pointer */
    cuDoubleComplex *C, int ldc) {
  using FuncPtr = cublasStatus_t(CUBLASWINAPI *)(
      cublasHandle_t, cublasOperation_t, cublasOperation_t, int, int, int,
      const cuDoubleComplex *, const cuDoubleComplex *, int,
      const cuDoubleComplex *, int, const cuDoubleComplex *, cuDoubleComplex *,
      int);
  static auto func_ptr = LoadSymbol<FuncPtr>("mcblasZgemm");
  if (!func_ptr) return GetSymbolNotFoundError();
  return func_ptr(handle, transa, transb, m, n, k, alpha, A, lda, B, ldb, beta,
                  C, ldc);
}

cublasStatus_t CUBLASWINAPI
cublasZgemm3m(cublasHandle_t handle, cublasOperation_t transa,
              cublasOperation_t transb, int m, int n, int k,
              const cuDoubleComplex *alpha, /* host or device pointer */
              const cuDoubleComplex *A, int lda, const cuDoubleComplex *B,
              int ldb, const cuDoubleComplex *beta, /* host or device pointer */
              cuDoubleComplex *C, int ldc) {
  using FuncPtr = cublasStatus_t(CUBLASWINAPI *)(
      cublasHandle_t, cublasOperation_t, cublasOperation_t, int, int, int,
      const cuDoubleComplex *, const cuDoubleComplex *, int,
      const cuDoubleComplex *, int, const cuDoubleComplex *, cuDoubleComplex *,
      int);
  static auto func_ptr = LoadSymbol<FuncPtr>("mcblasZgemm3m");
  if (!func_ptr) return GetSymbolNotFoundError();
  return func_ptr(handle, transa, transb, m, n, k, alpha, A, lda, B, ldb, beta,
                  C, ldc);
}

cublasStatus_t CUBLASWINAPI cublasSgemmEx(
    cublasHandle_t handle, cublasOperation_t transa, cublasOperation_t transb,
    int m, int n, int k, const float *alpha, /* host or device pointer */
    const void *A, cudaDataType Atype, int lda, const void *B,
    cudaDataType Btype, int ldb, const float *beta, /* host or device pointer */
    void *C, cudaDataType Ctype, int ldc) {
  using FuncPtr = cublasStatus_t(CUBLASWINAPI *)(
      cublasHandle_t, cublasOperation_t, cublasOperation_t, int, int, int,
      const float *, const void *, cudaDataType, int, const void *,
      cudaDataType, int, const float *, void *, cudaDataType, int);
  static auto func_ptr = LoadSymbol<FuncPtr>("mcblasSgemmEx");
  if (!func_ptr) return GetSymbolNotFoundError();
  return func_ptr(handle, transa, transb, m, n, k, alpha, A, Atype, lda, B,
                  Btype, ldb, beta, C, Ctype, ldc);
}

cublasStatus_t CUBLASWINAPI cublasGemmEx(
    cublasHandle_t handle, cublasOperation_t transa, cublasOperation_t transb,
    int m, int n, int k, const void *alpha, /* host or device pointer */
    const void *A, cudaDataType Atype, int lda, const void *B,
    cudaDataType Btype, int ldb, const void *beta, /* host or device pointer */
    void *C, cudaDataType Ctype, int ldc, cublasComputeType_t computeType,
    cublasGemmAlgo_t algo) {
  using FuncPtr = cublasStatus_t(CUBLASWINAPI *)(
      cublasHandle_t, cublasOperation_t, cublasOperation_t, int, int, int,
      const void *, const void *, cudaDataType, int, const void *, cudaDataType,
      int, const void *, void *, cudaDataType, int, cublasComputeType_t,
      cublasGemmAlgo_t);
  static auto func_ptr = LoadSymbol<FuncPtr>("mcblasGemmEx");
  if (!func_ptr) return GetSymbolNotFoundError();
  return func_ptr(handle, transa, transb, m, n, k, alpha, A, Atype, lda, B,
                  Btype, ldb, beta, C, Ctype, ldc, computeType, algo);
}

cublasStatus_t CUBLASWINAPI cublasCgemmEx(
    cublasHandle_t handle, cublasOperation_t transa, cublasOperation_t transb,
    int m, int n, int k, const cuComplex *alpha, const void *A,
    cudaDataType Atype, int lda, const void *B, cudaDataType Btype, int ldb,
    const cuComplex *beta, void *C, cudaDataType Ctype, int ldc) {
  using FuncPtr = cublasStatus_t(CUBLASWINAPI *)(
      cublasHandle_t, cublasOperation_t, cublasOperation_t, int, int, int,
      const cuComplex *, const void *, cudaDataType, int, const void *,
      cudaDataType, int, const cuComplex *, void *, cudaDataType, int);
  static auto func_ptr = LoadSymbol<FuncPtr>("mcblasCgemmEx");
  if (!func_ptr) return GetSymbolNotFoundError();
  return func_ptr(handle, transa, transb, m, n, k, alpha, A, Atype, lda, B,
                  Btype, ldb, beta, C, Ctype, ldc);
}

cublasStatus_t CUBLASWINAPI cublasUint8gemmBias(
    cublasHandle_t handle, cublasOperation_t transa, cublasOperation_t transb,
    cublasOperation_t transc, int m, int n, int k, const unsigned char *A,
    int A_bias, int lda, const unsigned char *B, int B_bias, int ldb,
    unsigned char *C, int C_bias, int ldc, int C_mult, int C_shift) {
  using FuncPtr = cublasStatus_t(CUBLASWINAPI *)(
      cublasHandle_t, cublasOperation_t, cublasOperation_t, cublasOperation_t,
      int, int, int, const unsigned char *, int, int, const unsigned char *,
      int, int, unsigned char *, int, int, int, int);
  static auto func_ptr = LoadSymbol<FuncPtr>("mcblasUint8gemmBias");
  if (!func_ptr) return GetSymbolNotFoundError();
  return func_ptr(handle, transa, transb, transc, m, n, k, A, A_bias, lda, B,
                  B_bias, ldb, C, C_bias, ldc, C_mult, C_shift);
}

cublasStatus_t CUBLASWINAPI cublasSsyrk_v2(
    cublasHandle_t handle, cublasFillMode_t uplo, cublasOperation_t trans,
    int n, int k, const float *alpha,           /* host or device pointer */
    const float *A, int lda, const float *beta, /* host or device pointer */
    float *C, int ldc) {
  using FuncPtr = cublasStatus_t(CUBLASWINAPI *)(
      cublasHandle_t, cublasFillMode_t, cublasOperation_t, int, int,
      const float *, const float *, int, const float *, float *, int);
  static auto func_ptr = LoadSymbol<FuncPtr>("mcblasSsyrk");
  if (!func_ptr) return GetSymbolNotFoundError();
  return func_ptr(handle, uplo, trans, n, k, alpha, A, lda, beta, C, ldc);
}

cublasStatus_t CUBLASWINAPI cublasDsyrk_v2(
    cublasHandle_t handle, cublasFillMode_t uplo, cublasOperation_t trans,
    int n, int k, const double *alpha,            /* host or device pointer */
    const double *A, int lda, const double *beta, /* host or device pointer */
    double *C, int ldc) {
  using FuncPtr = cublasStatus_t(CUBLASWINAPI *)(
      cublasHandle_t, cublasFillMode_t, cublasOperation_t, int, int,
      const double *, const double *, int, const double *, double *, int);
  static auto func_ptr = LoadSymbol<FuncPtr>("mcblasDsyrk");
  if (!func_ptr) return GetSymbolNotFoundError();
  return func_ptr(handle, uplo, trans, n, k, alpha, A, lda, beta, C, ldc);
}

cublasStatus_t CUBLASWINAPI cublasCsyrk_v2(
    cublasHandle_t handle, cublasFillMode_t uplo, cublasOperation_t trans,
    int n, int k, const cuComplex *alpha, /* host or device pointer */
    const cuComplex *A, int lda,
    const cuComplex *beta, /* host or device pointer */
    cuComplex *C, int ldc) {
  using FuncPtr = cublasStatus_t(CUBLASWINAPI *)(
      cublasHandle_t, cublasFillMode_t, cublasOperation_t, int, int,
      const cuComplex *, const cuComplex *, int, const cuComplex *, cuComplex *,
      int);
  static auto func_ptr = LoadSymbol<FuncPtr>("mcblasCsyrk");
  if (!func_ptr) return GetSymbolNotFoundError();
  return func_ptr(handle, uplo, trans, n, k, alpha, A, lda, beta, C, ldc);
}

cublasStatus_t CUBLASWINAPI cublasZsyrk_v2(
    cublasHandle_t handle, cublasFillMode_t uplo, cublasOperation_t trans,
    int n, int k, const cuDoubleComplex *alpha, /* host or device pointer */
    const cuDoubleComplex *A, int lda,
    const cuDoubleComplex *beta, /* host or device pointer */
    cuDoubleComplex *C, int ldc) {
  using FuncPtr = cublasStatus_t(CUBLASWINAPI *)(
      cublasHandle_t, cublasFillMode_t, cublasOperation_t, int, int,
      const cuDoubleComplex *, const cuDoubleComplex *, int,
      const cuDoubleComplex *, cuDoubleComplex *, int);
  static auto func_ptr = LoadSymbol<FuncPtr>("mcblasZsyrk");
  if (!func_ptr) return GetSymbolNotFoundError();
  return func_ptr(handle, uplo, trans, n, k, alpha, A, lda, beta, C, ldc);
}

cublasStatus_t CUBLASWINAPI cublasCsyrkEx(
    cublasHandle_t handle, cublasFillMode_t uplo, cublasOperation_t trans,
    int n, int k, const cuComplex *alpha, /* host or device pointer */
    const void *A, cudaDataType Atype, int lda,
    const cuComplex *beta, /* host or device pointer */
    void *C, cudaDataType Ctype, int ldc) {
  using FuncPtr = cublasStatus_t(CUBLASWINAPI *)(
      cublasHandle_t, cublasFillMode_t, cublasOperation_t, int, int,
      const cuComplex *, const void *, cudaDataType, int, const cuComplex *,
      void *, cudaDataType, int);
  static auto func_ptr = LoadSymbol<FuncPtr>("mcblasCsyrkEx");
  if (!func_ptr) return GetSymbolNotFoundError();
  return func_ptr(handle, uplo, trans, n, k, alpha, A, Atype, lda, beta, C,
                  Ctype, ldc);
}

cublasStatus_t CUBLASWINAPI cublasCsyrk3mEx(
    cublasHandle_t handle, cublasFillMode_t uplo, cublasOperation_t trans,
    int n, int k, const cuComplex *alpha, const void *A, cudaDataType Atype,
    int lda, const cuComplex *beta, void *C, cudaDataType Ctype, int ldc) {
  using FuncPtr = cublasStatus_t(CUBLASWINAPI *)(
      cublasHandle_t, cublasFillMode_t, cublasOperation_t, int, int,
      const cuComplex *, const void *, cudaDataType, int, const cuComplex *,
      void *, cudaDataType, int);
  static auto func_ptr = LoadSymbol<FuncPtr>("mcblasCsyrk3mEx");
  if (!func_ptr) return GetSymbolNotFoundError();
  return func_ptr(handle, uplo, trans, n, k, alpha, A, Atype, lda, beta, C,
                  Ctype, ldc);
}

cublasStatus_t CUBLASWINAPI cublasCherk_v2(
    cublasHandle_t handle, cublasFillMode_t uplo, cublasOperation_t trans,
    int n, int k, const float *alpha,               /* host or device pointer */
    const cuComplex *A, int lda, const float *beta, /* host or device pointer */
    cuComplex *C, int ldc) {
  using FuncPtr = cublasStatus_t(CUBLASWINAPI *)(
      cublasHandle_t, cublasFillMode_t, cublasOperation_t, int, int,
      const float *, const cuComplex *, int, const float *, cuComplex *, int);
  static auto func_ptr = LoadSymbol<FuncPtr>("mcblasCherk");
  if (!func_ptr) return GetSymbolNotFoundError();
  return func_ptr(handle, uplo, trans, n, k, alpha, A, lda, beta, C, ldc);
}

cublasStatus_t CUBLASWINAPI cublasZherk_v2(
    cublasHandle_t handle, cublasFillMode_t uplo, cublasOperation_t trans,
    int n, int k, const double *alpha, /* host or device pointer */
    const cuDoubleComplex *A, int lda,
    const double *beta, /* host or device pointer */
    cuDoubleComplex *C, int ldc) {
  using FuncPtr = cublasStatus_t(CUBLASWINAPI *)(
      cublasHandle_t, cublasFillMode_t, cublasOperation_t, int, int,
      const double *, const cuDoubleComplex *, int, const double *,
      cuDoubleComplex *, int);
  static auto func_ptr = LoadSymbol<FuncPtr>("mcblasZherk");
  if (!func_ptr) return GetSymbolNotFoundError();
  return func_ptr(handle, uplo, trans, n, k, alpha, A, lda, beta, C, ldc);
}

cublasStatus_t CUBLASWINAPI cublasCherkEx(
    cublasHandle_t handle, cublasFillMode_t uplo, cublasOperation_t trans,
    int n, int k, const float *alpha, /* host or device pointer */
    const void *A, cudaDataType Atype, int lda,
    const float *beta, /* host or device pointer */
    void *C, cudaDataType Ctype, int ldc) {
  using FuncPtr = cublasStatus_t(CUBLASWINAPI *)(
      cublasHandle_t, cublasFillMode_t, cublasOperation_t, int, int,
      const float *, const void *, cudaDataType, int, const float *, void *,
      cudaDataType, int);
  static auto func_ptr = LoadSymbol<FuncPtr>("mcblasCherkEx");
  if (!func_ptr) return GetSymbolNotFoundError();
  return func_ptr(handle, uplo, trans, n, k, alpha, A, Atype, lda, beta, C,
                  Ctype, ldc);
}

cublasStatus_t CUBLASWINAPI cublasCherk3mEx(
    cublasHandle_t handle, cublasFillMode_t uplo, cublasOperation_t trans,
    int n, int k, const float *alpha, const void *A, cudaDataType Atype,
    int lda, const float *beta, void *C, cudaDataType Ctype, int ldc) {
  using FuncPtr = cublasStatus_t(CUBLASWINAPI *)(
      cublasHandle_t, cublasFillMode_t, cublasOperation_t, int, int,
      const float *, const void *, cudaDataType, int, const float *, void *,
      cudaDataType, int);
  static auto func_ptr = LoadSymbol<FuncPtr>("mcblasCherk3mEx");
  if (!func_ptr) return GetSymbolNotFoundError();
  return func_ptr(handle, uplo, trans, n, k, alpha, A, Atype, lda, beta, C,
                  Ctype, ldc);
}

cublasStatus_t CUBLASWINAPI cublasSsyr2k_v2(
    cublasHandle_t handle, cublasFillMode_t uplo, cublasOperation_t trans,
    int n, int k, const float *alpha, /* host or device pointer */
    const float *A, int lda, const float *B, int ldb,
    const float *beta, /* host or device pointer */
    float *C, int ldc) {
  using FuncPtr = cublasStatus_t(CUBLASWINAPI *)(
      cublasHandle_t, cublasFillMode_t, cublasOperation_t, int, int,
      const float *, const float *, int, const float *, int, const float *,
      float *, int);
  static auto func_ptr = LoadSymbol<FuncPtr>("mcblasSsyr2k");
  if (!func_ptr) return GetSymbolNotFoundError();
  return func_ptr(handle, uplo, trans, n, k, alpha, A, lda, B, ldb, beta, C,
                  ldc);
}

cublasStatus_t CUBLASWINAPI cublasDsyr2k_v2(
    cublasHandle_t handle, cublasFillMode_t uplo, cublasOperation_t trans,
    int n, int k, const double *alpha, /* host or device pointer */
    const double *A, int lda, const double *B, int ldb,
    const double *beta, /* host or device pointer */
    double *C, int ldc) {
  using FuncPtr = cublasStatus_t(CUBLASWINAPI *)(
      cublasHandle_t, cublasFillMode_t, cublasOperation_t, int, int,
      const double *, const double *, int, const double *, int, const double *,
      double *, int);
  static auto func_ptr = LoadSymbol<FuncPtr>("mcblasDsyr2k");
  if (!func_ptr) return GetSymbolNotFoundError();
  return func_ptr(handle, uplo, trans, n, k, alpha, A, lda, B, ldb, beta, C,
                  ldc);
}

cublasStatus_t CUBLASWINAPI cublasCsyr2k_v2(
    cublasHandle_t handle, cublasFillMode_t uplo, cublasOperation_t trans,
    int n, int k, const cuComplex *alpha, /* host or device pointer */
    const cuComplex *A, int lda, const cuComplex *B, int ldb,
    const cuComplex *beta, /* host or device pointer */
    cuComplex *C, int ldc) {
  using FuncPtr = cublasStatus_t(CUBLASWINAPI *)(
      cublasHandle_t, cublasFillMode_t, cublasOperation_t, int, int,
      const cuComplex *, const cuComplex *, int, const cuComplex *, int,
      const cuComplex *, cuComplex *, int);
  static auto func_ptr = LoadSymbol<FuncPtr>("mcblasCsyr2k");
  if (!func_ptr) return GetSymbolNotFoundError();
  return func_ptr(handle, uplo, trans, n, k, alpha, A, lda, B, ldb, beta, C,
                  ldc);
}

cublasStatus_t CUBLASWINAPI cublasZsyr2k_v2(
    cublasHandle_t handle, cublasFillMode_t uplo, cublasOperation_t trans,
    int n, int k, const cuDoubleComplex *alpha, /* host or device pointer */
    const cuDoubleComplex *A, int lda, const cuDoubleComplex *B, int ldb,
    const cuDoubleComplex *beta, /* host or device pointer */
    cuDoubleComplex *C, int ldc) {
  using FuncPtr = cublasStatus_t(CUBLASWINAPI *)(
      cublasHandle_t, cublasFillMode_t, cublasOperation_t, int, int,
      const cuDoubleComplex *, const cuDoubleComplex *, int,
      const cuDoubleComplex *, int, const cuDoubleComplex *, cuDoubleComplex *,
      int);
  static auto func_ptr = LoadSymbol<FuncPtr>("mcblasZsyr2k");
  if (!func_ptr) return GetSymbolNotFoundError();
  return func_ptr(handle, uplo, trans, n, k, alpha, A, lda, B, ldb, beta, C,
                  ldc);
}

cublasStatus_t CUBLASWINAPI cublasCher2k_v2(
    cublasHandle_t handle, cublasFillMode_t uplo, cublasOperation_t trans,
    int n, int k, const cuComplex *alpha, /* host or device pointer */
    const cuComplex *A, int lda, const cuComplex *B, int ldb,
    const float *beta, /* host or device pointer */
    cuComplex *C, int ldc) {
  using FuncPtr = cublasStatus_t(CUBLASWINAPI *)(
      cublasHandle_t, cublasFillMode_t, cublasOperation_t, int, int,
      const cuComplex *, const cuComplex *, int, const cuComplex *, int,
      const float *, cuComplex *, int);
  static auto func_ptr = LoadSymbol<FuncPtr>("mcblasCher2k");
  if (!func_ptr) return GetSymbolNotFoundError();
  return func_ptr(handle, uplo, trans, n, k, alpha, A, lda, B, ldb, beta, C,
                  ldc);
}

cublasStatus_t CUBLASWINAPI cublasZher2k_v2(
    cublasHandle_t handle, cublasFillMode_t uplo, cublasOperation_t trans,
    int n, int k, const cuDoubleComplex *alpha, /* host or device pointer */
    const cuDoubleComplex *A, int lda, const cuDoubleComplex *B, int ldb,
    const double *beta, /* host or device pointer */
    cuDoubleComplex *C, int ldc) {
  using FuncPtr = cublasStatus_t(CUBLASWINAPI *)(
      cublasHandle_t, cublasFillMode_t, cublasOperation_t, int, int,
      const cuDoubleComplex *, const cuDoubleComplex *, int,
      const cuDoubleComplex *, int, const double *, cuDoubleComplex *, int);
  static auto func_ptr = LoadSymbol<FuncPtr>("mcblasZher2k");
  if (!func_ptr) return GetSymbolNotFoundError();
  return func_ptr(handle, uplo, trans, n, k, alpha, A, lda, B, ldb, beta, C,
                  ldc);
}

cublasStatus_t CUBLASWINAPI cublasSsyrkx(
    cublasHandle_t handle, cublasFillMode_t uplo, cublasOperation_t trans,
    int n, int k, const float *alpha, /* host or device pointer */
    const float *A, int lda, const float *B, int ldb,
    const float *beta, /* host or device pointer */
    float *C, int ldc) {
  using FuncPtr = cublasStatus_t(CUBLASWINAPI *)(
      cublasHandle_t, cublasFillMode_t, cublasOperation_t, int, int,
      const float *, const float *, int, const float *, int, const float *,
      float *, int);
  static auto func_ptr = LoadSymbol<FuncPtr>("mcblasSsyrkx");
  if (!func_ptr) return GetSymbolNotFoundError();
  return func_ptr(handle, uplo, trans, n, k, alpha, A, lda, B, ldb, beta, C,
                  ldc);
}

cublasStatus_t CUBLASWINAPI cublasDsyrkx(
    cublasHandle_t handle, cublasFillMode_t uplo, cublasOperation_t trans,
    int n, int k, const double *alpha, /* host or device pointer */
    const double *A, int lda, const double *B, int ldb,
    const double *beta, /* host or device pointer */
    double *C, int ldc) {
  using FuncPtr = cublasStatus_t(CUBLASWINAPI *)(
      cublasHandle_t, cublasFillMode_t, cublasOperation_t, int, int,
      const double *, const double *, int, const double *, int, const double *,
      double *, int);
  static auto func_ptr = LoadSymbol<FuncPtr>("mcblasDsyrkx");
  if (!func_ptr) return GetSymbolNotFoundError();
  return func_ptr(handle, uplo, trans, n, k, alpha, A, lda, B, ldb, beta, C,
                  ldc);
}

cublasStatus_t CUBLASWINAPI cublasCsyrkx(
    cublasHandle_t handle, cublasFillMode_t uplo, cublasOperation_t trans,
    int n, int k, const cuComplex *alpha, /* host or device pointer */
    const cuComplex *A, int lda, const cuComplex *B, int ldb,
    const cuComplex *beta, /* host or device pointer */
    cuComplex *C, int ldc) {
  using FuncPtr = cublasStatus_t(CUBLASWINAPI *)(
      cublasHandle_t, cublasFillMode_t, cublasOperation_t, int, int,
      const cuComplex *, const cuComplex *, int, const cuComplex *, int,
      const cuComplex *, cuComplex *, int);
  static auto func_ptr = LoadSymbol<FuncPtr>("mcblasCsyrkx");
  if (!func_ptr) return GetSymbolNotFoundError();
  return func_ptr(handle, uplo, trans, n, k, alpha, A, lda, B, ldb, beta, C,
                  ldc);
}

cublasStatus_t CUBLASWINAPI cublasZsyrkx(
    cublasHandle_t handle, cublasFillMode_t uplo, cublasOperation_t trans,
    int n, int k, const cuDoubleComplex *alpha, /* host or device pointer */
    const cuDoubleComplex *A, int lda, const cuDoubleComplex *B, int ldb,
    const cuDoubleComplex *beta, /* host or device pointer */
    cuDoubleComplex *C, int ldc) {
  using FuncPtr = cublasStatus_t(CUBLASWINAPI *)(
      cublasHandle_t, cublasFillMode_t, cublasOperation_t, int, int,
      const cuDoubleComplex *, const cuDoubleComplex *, int,
      const cuDoubleComplex *, int, const cuDoubleComplex *, cuDoubleComplex *,
      int);
  static auto func_ptr = LoadSymbol<FuncPtr>("mcblasZsyrkx");
  if (!func_ptr) return GetSymbolNotFoundError();
  return func_ptr(handle, uplo, trans, n, k, alpha, A, lda, B, ldb, beta, C,
                  ldc);
}

cublasStatus_t CUBLASWINAPI cublasCherkx(
    cublasHandle_t handle, cublasFillMode_t uplo, cublasOperation_t trans,
    int n, int k, const cuComplex *alpha, /* host or device pointer */
    const cuComplex *A, int lda, const cuComplex *B, int ldb,
    const float *beta, /* host or device pointer */
    cuComplex *C, int ldc) {
  using FuncPtr = cublasStatus_t(CUBLASWINAPI *)(
      cublasHandle_t, cublasFillMode_t, cublasOperation_t, int, int,
      const cuComplex *, const cuComplex *, int, const cuComplex *, int,
      const float *, cuComplex *, int);
  static auto func_ptr = LoadSymbol<FuncPtr>("mcblasCherkx");
  if (!func_ptr) return GetSymbolNotFoundError();
  return func_ptr(handle, uplo, trans, n, k, alpha, A, lda, B, ldb, beta, C,
                  ldc);
}

cublasStatus_t CUBLASWINAPI cublasZherkx(
    cublasHandle_t handle, cublasFillMode_t uplo, cublasOperation_t trans,
    int n, int k, const cuDoubleComplex *alpha, /* host or device pointer */
    const cuDoubleComplex *A, int lda, const cuDoubleComplex *B, int ldb,
    const double *beta, /* host or device pointer */
    cuDoubleComplex *C, int ldc) {
  using FuncPtr = cublasStatus_t(CUBLASWINAPI *)(
      cublasHandle_t, cublasFillMode_t, cublasOperation_t, int, int,
      const cuDoubleComplex *, const cuDoubleComplex *, int,
      const cuDoubleComplex *, int, const double *, cuDoubleComplex *, int);
  static auto func_ptr = LoadSymbol<FuncPtr>("mcblasZherkx");
  if (!func_ptr) return GetSymbolNotFoundError();
  return func_ptr(handle, uplo, trans, n, k, alpha, A, lda, B, ldb, beta, C,
                  ldc);
}

cublasStatus_t CUBLASWINAPI cublasSsymm_v2(
    cublasHandle_t handle, cublasSideMode_t side, cublasFillMode_t uplo, int m,
    int n, const float *alpha, /* host or device pointer */
    const float *A, int lda, const float *B, int ldb,
    const float *beta, /* host or device pointer */
    float *C, int ldc) {
  using FuncPtr = cublasStatus_t(CUBLASWINAPI *)(
      cublasHandle_t, cublasSideMode_t, cublasFillMode_t, int, int,
      const float *, const float *, int, const float *, int, const float *,
      float *, int);
  static auto func_ptr = LoadSymbol<FuncPtr>("mcblasSsymm");
  if (!func_ptr) return GetSymbolNotFoundError();
  return func_ptr(handle, side, uplo, m, n, alpha, A, lda, B, ldb, beta, C,
                  ldc);
}

cublasStatus_t CUBLASWINAPI cublasDsymm_v2(
    cublasHandle_t handle, cublasSideMode_t side, cublasFillMode_t uplo, int m,
    int n, const double *alpha, /* host or device pointer */
    const double *A, int lda, const double *B, int ldb,
    const double *beta, /* host or device pointer */
    double *C, int ldc) {
  using FuncPtr = cublasStatus_t(CUBLASWINAPI *)(
      cublasHandle_t, cublasSideMode_t, cublasFillMode_t, int, int,
      const double *, const double *, int, const double *, int, const double *,
      double *, int);
  static auto func_ptr = LoadSymbol<FuncPtr>("mcblasDsymm");
  if (!func_ptr) return GetSymbolNotFoundError();
  return func_ptr(handle, side, uplo, m, n, alpha, A, lda, B, ldb, beta, C,
                  ldc);
}

cublasStatus_t CUBLASWINAPI cublasCsymm_v2(
    cublasHandle_t handle, cublasSideMode_t side, cublasFillMode_t uplo, int m,
    int n, const cuComplex *alpha, /* host or device pointer */
    const cuComplex *A, int lda, const cuComplex *B, int ldb,
    const cuComplex *beta, /* host or device pointer */
    cuComplex *C, int ldc) {
  using FuncPtr = cublasStatus_t(CUBLASWINAPI *)(
      cublasHandle_t, cublasSideMode_t, cublasFillMode_t, int, int,
      const cuComplex *, const cuComplex *, int, const cuComplex *, int,
      const cuComplex *, cuComplex *, int);
  static auto func_ptr = LoadSymbol<FuncPtr>("mcblasCsymm");
  if (!func_ptr) return GetSymbolNotFoundError();
  return func_ptr(handle, side, uplo, m, n, alpha, A, lda, B, ldb, beta, C,
                  ldc);
}

cublasStatus_t CUBLASWINAPI cublasZsymm_v2(
    cublasHandle_t handle, cublasSideMode_t side, cublasFillMode_t uplo, int m,
    int n, const cuDoubleComplex *alpha, /* host or device pointer */
    const cuDoubleComplex *A, int lda, const cuDoubleComplex *B, int ldb,
    const cuDoubleComplex *beta, /* host or device pointer */
    cuDoubleComplex *C, int ldc) {
  using FuncPtr = cublasStatus_t(CUBLASWINAPI *)(
      cublasHandle_t, cublasSideMode_t, cublasFillMode_t, int, int,
      const cuDoubleComplex *, const cuDoubleComplex *, int,
      const cuDoubleComplex *, int, const cuDoubleComplex *, cuDoubleComplex *,
      int);
  static auto func_ptr = LoadSymbol<FuncPtr>("mcblasZsymm");
  if (!func_ptr) return GetSymbolNotFoundError();
  return func_ptr(handle, side, uplo, m, n, alpha, A, lda, B, ldb, beta, C,
                  ldc);
}

cublasStatus_t CUBLASWINAPI cublasChemm_v2(
    cublasHandle_t handle, cublasSideMode_t side, cublasFillMode_t uplo, int m,
    int n, const cuComplex *alpha, /* host or device pointer */
    const cuComplex *A, int lda, const cuComplex *B, int ldb,
    const cuComplex *beta, /* host or device pointer */
    cuComplex *C, int ldc) {
  using FuncPtr = cublasStatus_t(CUBLASWINAPI *)(
      cublasHandle_t, cublasSideMode_t, cublasFillMode_t, int, int,
      const cuComplex *, const cuComplex *, int, const cuComplex *, int,
      const cuComplex *, cuComplex *, int);
  static auto func_ptr = LoadSymbol<FuncPtr>("mcblasChemm");
  if (!func_ptr) return GetSymbolNotFoundError();
  return func_ptr(handle, side, uplo, m, n, alpha, A, lda, B, ldb, beta, C,
                  ldc);
}

cublasStatus_t CUBLASWINAPI cublasZhemm_v2(
    cublasHandle_t handle, cublasSideMode_t side, cublasFillMode_t uplo, int m,
    int n, const cuDoubleComplex *alpha, /* host or device pointer */
    const cuDoubleComplex *A, int lda, const cuDoubleComplex *B, int ldb,
    const cuDoubleComplex *beta, /* host or device pointer */
    cuDoubleComplex *C, int ldc) {
  using FuncPtr = cublasStatus_t(CUBLASWINAPI *)(
      cublasHandle_t, cublasSideMode_t, cublasFillMode_t, int, int,
      const cuDoubleComplex *, const cuDoubleComplex *, int,
      const cuDoubleComplex *, int, const cuDoubleComplex *, cuDoubleComplex *,
      int);
  static auto func_ptr = LoadSymbol<FuncPtr>("mcblasZhemm");
  if (!func_ptr) return GetSymbolNotFoundError();
  return func_ptr(handle, side, uplo, m, n, alpha, A, lda, B, ldb, beta, C,
                  ldc);
}

cublasStatus_t CUBLASWINAPI cublasStrsm_v2(
    cublasHandle_t handle, cublasSideMode_t side, cublasFillMode_t uplo,
    cublasOperation_t trans, cublasDiagType_t diag, int m, int n,
    const float *alpha, /* host or device pointer */
    const float *A, int lda, float *B, int ldb) {
  using FuncPtr = cublasStatus_t(CUBLASWINAPI *)(
      cublasHandle_t, cublasSideMode_t, cublasFillMode_t, cublasOperation_t,
      cublasDiagType_t, int, int, const float *, const float *, int, float *,
      int);
  static auto func_ptr = LoadSymbol<FuncPtr>("mcblasStrsm");
  if (!func_ptr) return GetSymbolNotFoundError();
  return func_ptr(handle, side, uplo, trans, diag, m, n, alpha, A, lda, B, ldb);
}

cublasStatus_t CUBLASWINAPI cublasDtrsm_v2(
    cublasHandle_t handle, cublasSideMode_t side, cublasFillMode_t uplo,
    cublasOperation_t trans, cublasDiagType_t diag, int m, int n,
    const double *alpha, /* host or device pointer */
    const double *A, int lda, double *B, int ldb) {
  using FuncPtr = cublasStatus_t(CUBLASWINAPI *)(
      cublasHandle_t, cublasSideMode_t, cublasFillMode_t, cublasOperation_t,
      cublasDiagType_t, int, int, const double *, const double *, int, double *,
      int);
  static auto func_ptr = LoadSymbol<FuncPtr>("mcblasDtrsm");
  if (!func_ptr) return GetSymbolNotFoundError();
  return func_ptr(handle, side, uplo, trans, diag, m, n, alpha, A, lda, B, ldb);
}

cublasStatus_t CUBLASWINAPI cublasCtrsm_v2(
    cublasHandle_t handle, cublasSideMode_t side, cublasFillMode_t uplo,
    cublasOperation_t trans, cublasDiagType_t diag, int m, int n,
    const cuComplex *alpha, /* host or device pointer */
    const cuComplex *A, int lda, cuComplex *B, int ldb) {
  using FuncPtr = cublasStatus_t(CUBLASWINAPI *)(
      cublasHandle_t, cublasSideMode_t, cublasFillMode_t, cublasOperation_t,
      cublasDiagType_t, int, int, const cuComplex *, const cuComplex *, int,
      cuComplex *, int);
  static auto func_ptr = LoadSymbol<FuncPtr>("mcblasCtrsm");
  if (!func_ptr) return GetSymbolNotFoundError();
  return func_ptr(handle, side, uplo, trans, diag, m, n, alpha, A, lda, B, ldb);
}

cublasStatus_t CUBLASWINAPI cublasZtrsm_v2(
    cublasHandle_t handle, cublasSideMode_t side, cublasFillMode_t uplo,
    cublasOperation_t trans, cublasDiagType_t diag, int m, int n,
    const cuDoubleComplex *alpha, /* host or device pointer */
    const cuDoubleComplex *A, int lda, cuDoubleComplex *B, int ldb) {
  using FuncPtr = cublasStatus_t(CUBLASWINAPI *)(
      cublasHandle_t, cublasSideMode_t, cublasFillMode_t, cublasOperation_t,
      cublasDiagType_t, int, int, const cuDoubleComplex *,
      const cuDoubleComplex *, int, cuDoubleComplex *, int);
  static auto func_ptr = LoadSymbol<FuncPtr>("mcblasZtrsm");
  if (!func_ptr) return GetSymbolNotFoundError();
  return func_ptr(handle, side, uplo, trans, diag, m, n, alpha, A, lda, B, ldb);
}

cublasStatus_t CUBLASWINAPI cublasStrmm_v2(
    cublasHandle_t handle, cublasSideMode_t side, cublasFillMode_t uplo,
    cublasOperation_t trans, cublasDiagType_t diag, int m, int n,
    const float *alpha, /* host or device pointer */
    const float *A, int lda, const float *B, int ldb, float *C, int ldc) {
  using FuncPtr = cublasStatus_t(CUBLASWINAPI *)(
      cublasHandle_t, cublasSideMode_t, cublasFillMode_t, cublasOperation_t,
      cublasDiagType_t, int, int, const float *, const float *, int,
      const float *, int, float *, int);
  static auto func_ptr = LoadSymbol<FuncPtr>("mcblasStrmm");
  if (!func_ptr) return GetSymbolNotFoundError();
  return func_ptr(handle, side, uplo, trans, diag, m, n, alpha, A, lda, B, ldb,
                  C, ldc);
}

cublasStatus_t CUBLASWINAPI cublasDtrmm_v2(
    cublasHandle_t handle, cublasSideMode_t side, cublasFillMode_t uplo,
    cublasOperation_t trans, cublasDiagType_t diag, int m, int n,
    const double *alpha, /* host or device pointer */
    const double *A, int lda, const double *B, int ldb, double *C, int ldc) {
  using FuncPtr = cublasStatus_t(CUBLASWINAPI *)(
      cublasHandle_t, cublasSideMode_t, cublasFillMode_t, cublasOperation_t,
      cublasDiagType_t, int, int, const double *, const double *, int,
      const double *, int, double *, int);
  static auto func_ptr = LoadSymbol<FuncPtr>("mcblasDtrmm");
  if (!func_ptr) return GetSymbolNotFoundError();
  return func_ptr(handle, side, uplo, trans, diag, m, n, alpha, A, lda, B, ldb,
                  C, ldc);
}

cublasStatus_t CUBLASWINAPI cublasCtrmm_v2(
    cublasHandle_t handle, cublasSideMode_t side, cublasFillMode_t uplo,
    cublasOperation_t trans, cublasDiagType_t diag, int m, int n,
    const cuComplex *alpha, /* host or device pointer */
    const cuComplex *A, int lda, const cuComplex *B, int ldb, cuComplex *C,
    int ldc) {
  using FuncPtr = cublasStatus_t(CUBLASWINAPI *)(
      cublasHandle_t, cublasSideMode_t, cublasFillMode_t, cublasOperation_t,
      cublasDiagType_t, int, int, const cuComplex *, const cuComplex *, int,
      const cuComplex *, int, cuComplex *, int);
  static auto func_ptr = LoadSymbol<FuncPtr>("mcblasCtrmm");
  if (!func_ptr) return GetSymbolNotFoundError();
  return func_ptr(handle, side, uplo, trans, diag, m, n, alpha, A, lda, B, ldb,
                  C, ldc);
}

cublasStatus_t CUBLASWINAPI cublasZtrmm_v2(
    cublasHandle_t handle, cublasSideMode_t side, cublasFillMode_t uplo,
    cublasOperation_t trans, cublasDiagType_t diag, int m, int n,
    const cuDoubleComplex *alpha, /* host or device pointer */
    const cuDoubleComplex *A, int lda, const cuDoubleComplex *B, int ldb,
    cuDoubleComplex *C, int ldc) {
  using FuncPtr = cublasStatus_t(CUBLASWINAPI *)(
      cublasHandle_t, cublasSideMode_t, cublasFillMode_t, cublasOperation_t,
      cublasDiagType_t, int, int, const cuDoubleComplex *,
      const cuDoubleComplex *, int, const cuDoubleComplex *, int,
      cuDoubleComplex *, int);
  static auto func_ptr = LoadSymbol<FuncPtr>("mcblasZtrmm");
  if (!func_ptr) return GetSymbolNotFoundError();
  return func_ptr(handle, side, uplo, trans, diag, m, n, alpha, A, lda, B, ldb,
                  C, ldc);
}

cublasStatus_t CUBLASWINAPI cublasSgemmBatched(
    cublasHandle_t handle, cublasOperation_t transa, cublasOperation_t transb,
    int m, int n, int k, const float *alpha, /* host or device pointer */
    const float *const Aarray[], int lda, const float *const Barray[], int ldb,
    const float *beta, /* host or device pointer */
    float *const Carray[], int ldc, int batchCount) {
  using FuncPtr = cublasStatus_t(CUBLASWINAPI *)(
      cublasHandle_t, cublasOperation_t, cublasOperation_t, int, int, int,
      const float *, const float *const[], int, const float *const[], int,
      const float *, float *const[], int, int);
  static auto func_ptr = LoadSymbol<FuncPtr>("mcblasSgemmBatched");
  if (!func_ptr) return GetSymbolNotFoundError();
  return func_ptr(handle, transa, transb, m, n, k, alpha, Aarray, lda, Barray,
                  ldb, beta, Carray, ldc, batchCount);
}

cublasStatus_t CUBLASWINAPI cublasDgemmBatched(
    cublasHandle_t handle, cublasOperation_t transa, cublasOperation_t transb,
    int m, int n, int k, const double *alpha, /* host or device pointer */
    const double *const Aarray[], int lda, const double *const Barray[],
    int ldb, const double *beta, /* host or device pointer */
    double *const Carray[], int ldc, int batchCount) {
  using FuncPtr = cublasStatus_t(CUBLASWINAPI *)(
      cublasHandle_t, cublasOperation_t, cublasOperation_t, int, int, int,
      const double *, const double *const[], int, const double *const[], int,
      const double *, double *const[], int, int);
  static auto func_ptr = LoadSymbol<FuncPtr>("mcblasDgemmBatched");
  if (!func_ptr) return GetSymbolNotFoundError();
  return func_ptr(handle, transa, transb, m, n, k, alpha, Aarray, lda, Barray,
                  ldb, beta, Carray, ldc, batchCount);
}

cublasStatus_t CUBLASWINAPI cublasCgemmBatched(
    cublasHandle_t handle, cublasOperation_t transa, cublasOperation_t transb,
    int m, int n, int k, const cuComplex *alpha, /* host or device pointer */
    const cuComplex *const Aarray[], int lda, const cuComplex *const Barray[],
    int ldb, const cuComplex *beta, /* host or device pointer */
    cuComplex *const Carray[], int ldc, int batchCount) {
  using FuncPtr = cublasStatus_t(CUBLASWINAPI *)(
      cublasHandle_t, cublasOperation_t, cublasOperation_t, int, int, int,
      const cuComplex *, const cuComplex *const[], int,
      const cuComplex *const[], int, const cuComplex *, cuComplex *const[], int,
      int);
  static auto func_ptr = LoadSymbol<FuncPtr>("mcblasCgemmBatched");
  if (!func_ptr) return GetSymbolNotFoundError();
  return func_ptr(handle, transa, transb, m, n, k, alpha, Aarray, lda, Barray,
                  ldb, beta, Carray, ldc, batchCount);
}

cublasStatus_t CUBLASWINAPI cublasCgemm3mBatched(
    cublasHandle_t handle, cublasOperation_t transa, cublasOperation_t transb,
    int m, int n, int k, const cuComplex *alpha, /* host or device pointer */
    const cuComplex *const Aarray[], int lda, const cuComplex *const Barray[],
    int ldb, const cuComplex *beta, /* host or device pointer */
    cuComplex *const Carray[], int ldc, int batchCount) {
  using FuncPtr = cublasStatus_t(CUBLASWINAPI *)(
      cublasHandle_t, cublasOperation_t, cublasOperation_t, int, int, int,
      const cuComplex *, const cuComplex *const[], int,
      const cuComplex *const[], int, const cuComplex *, cuComplex *const[], int,
      int);
  static auto func_ptr = LoadSymbol<FuncPtr>("mcblasCgemm3mBatched");
  if (!func_ptr) return GetSymbolNotFoundError();
  return func_ptr(handle, transa, transb, m, n, k, alpha, Aarray, lda, Barray,
                  ldb, beta, Carray, ldc, batchCount);
}

cublasStatus_t CUBLASWINAPI
cublasZgemmBatched(cublasHandle_t handle, cublasOperation_t transa,
                   cublasOperation_t transb, int m, int n, int k,
                   const cuDoubleComplex *alpha, /* host or device pointer */
                   const cuDoubleComplex *const Aarray[], int lda,
                   const cuDoubleComplex *const Barray[], int ldb,
                   const cuDoubleComplex *beta, /* host or device pointer */
                   cuDoubleComplex *const Carray[], int ldc, int batchCount) {
  using FuncPtr = cublasStatus_t(CUBLASWINAPI *)(
      cublasHandle_t, cublasOperation_t, cublasOperation_t, int, int, int,
      const cuDoubleComplex *, const cuDoubleComplex *const[], int,
      const cuDoubleComplex *const[], int, const cuDoubleComplex *,
      cuDoubleComplex *const[], int, int);
  static auto func_ptr = LoadSymbol<FuncPtr>("mcblasZgemmBatched");
  if (!func_ptr) return GetSymbolNotFoundError();
  return func_ptr(handle, transa, transb, m, n, k, alpha, Aarray, lda, Barray,
                  ldb, beta, Carray, ldc, batchCount);
}

cublasStatus_t CUBLASWINAPI cublasGemmBatchedEx(
    cublasHandle_t handle, cublasOperation_t transa, cublasOperation_t transb,
    int m, int n, int k, const void *alpha, /* host or device pointer */
    const void *const Aarray[], cudaDataType Atype, int lda,
    const void *const Barray[], cudaDataType Btype, int ldb,
    const void *beta, /* host or device pointer */
    void *const Carray[], cudaDataType Ctype, int ldc, int batchCount,
    cublasComputeType_t computeType, cublasGemmAlgo_t algo) {
  using FuncPtr = cublasStatus_t(CUBLASWINAPI *)(
      cublasHandle_t, cublasOperation_t, cublasOperation_t, int, int, int,
      const void *, const void *const[], cudaDataType, int, const void *const[],
      cudaDataType, int, const void *, void *const[], cudaDataType, int, int,
      cublasComputeType_t, cublasGemmAlgo_t);
  static auto func_ptr = LoadSymbol<FuncPtr>("mcblasGemmBatchedEx");
  if (!func_ptr) return GetSymbolNotFoundError();
  return func_ptr(handle, transa, transb, m, n, k, alpha, Aarray, Atype, lda,
                  Barray, Btype, ldb, beta, Carray, Ctype, ldc, batchCount,
                  computeType, algo);
}

cublasStatus_t CUBLASWINAPI cublasGemmStridedBatchedEx(
    cublasHandle_t handle, cublasOperation_t transa, cublasOperation_t transb,
    int m, int n, int k, const void *alpha, /* host or device pointer */
    const void *A, cudaDataType Atype, int lda,
    long long int strideA, /* purposely signed */
    const void *B, cudaDataType Btype, int ldb, long long int strideB,
    const void *beta, /* host or device pointer */
    void *C, cudaDataType Ctype, int ldc, long long int strideC, int batchCount,
    cublasComputeType_t computeType, cublasGemmAlgo_t algo) {
  using FuncPtr = cublasStatus_t(CUBLASWINAPI *)(
      cublasHandle_t, cublasOperation_t, cublasOperation_t, int, int, int,
      const void *, const void *, cudaDataType, int, long long, const void *,
      cudaDataType, int, long long, const void *, void *, cudaDataType, int,
      long long, int, cublasComputeType_t, cublasGemmAlgo_t);
  static auto func_ptr = LoadSymbol<FuncPtr>("mcblasGemmStridedBatchedEx");
  if (!func_ptr) return GetSymbolNotFoundError();
  return func_ptr(handle, transa, transb, m, n, k, alpha, A, Atype, lda,
                  strideA, B, Btype, ldb, strideB, beta, C, Ctype, ldc, strideC,
                  batchCount, computeType, algo);
}

cublasStatus_t CUBLASWINAPI cublasSgemmStridedBatched(
    cublasHandle_t handle, cublasOperation_t transa, cublasOperation_t transb,
    int m, int n, int k, const float *alpha,        /* host or device pointer */
    const float *A, int lda, long long int strideA, /* purposely signed */
    const float *B, int ldb, long long int strideB,
    const float *beta, /* host or device pointer */
    float *C, int ldc, long long int strideC, int batchCount) {
  using FuncPtr = cublasStatus_t(CUBLASWINAPI *)(
      cublasHandle_t, cublasOperation_t, cublasOperation_t, int, int, int,
      const float *, const float *, int, long long, const float *, int,
      long long, const float *, float *, int, long long, int);
  static auto func_ptr = LoadSymbol<FuncPtr>("mcblasSgemmStridedBatched");
  if (!func_ptr) return GetSymbolNotFoundError();
  return func_ptr(handle, transa, transb, m, n, k, alpha, A, lda, strideA, B,
                  ldb, strideB, beta, C, ldc, strideC, batchCount);
}

cublasStatus_t CUBLASWINAPI cublasDgemmStridedBatched(
    cublasHandle_t handle, cublasOperation_t transa, cublasOperation_t transb,
    int m, int n, int k, const double *alpha, /* host or device pointer */
    const double *A, int lda, long long int strideA, /* purposely signed */
    const double *B, int ldb, long long int strideB,
    const double *beta, /* host or device pointer */
    double *C, int ldc, long long int strideC, int batchCount) {
  using FuncPtr = cublasStatus_t(CUBLASWINAPI *)(
      cublasHandle_t, cublasOperation_t, cublasOperation_t, int, int, int,
      const double *, const double *, int, long long, const double *, int,
      long long, const double *, double *, int, long long, int);
  static auto func_ptr = LoadSymbol<FuncPtr>("mcblasDgemmStridedBatched");
  if (!func_ptr) return GetSymbolNotFoundError();
  return func_ptr(handle, transa, transb, m, n, k, alpha, A, lda, strideA, B,
                  ldb, strideB, beta, C, ldc, strideC, batchCount);
}

cublasStatus_t CUBLASWINAPI cublasCgemmStridedBatched(
    cublasHandle_t handle, cublasOperation_t transa, cublasOperation_t transb,
    int m, int n, int k, const cuComplex *alpha, /* host or device pointer */
    const cuComplex *A, int lda, long long int strideA, /* purposely signed */
    const cuComplex *B, int ldb, long long int strideB,
    const cuComplex *beta, /* host or device pointer */
    cuComplex *C, int ldc, long long int strideC, int batchCount) {
  using FuncPtr = cublasStatus_t(CUBLASWINAPI *)(
      cublasHandle_t, cublasOperation_t, cublasOperation_t, int, int, int,
      const cuComplex *, const cuComplex *, int, long long, const cuComplex *,
      int, long long, const cuComplex *, cuComplex *, int, long long, int);
  static auto func_ptr = LoadSymbol<FuncPtr>("mcblasCgemmStridedBatched");
  if (!func_ptr) return GetSymbolNotFoundError();
  return func_ptr(handle, transa, transb, m, n, k, alpha, A, lda, strideA, B,
                  ldb, strideB, beta, C, ldc, strideC, batchCount);
}

cublasStatus_t CUBLASWINAPI cublasCgemm3mStridedBatched(
    cublasHandle_t handle, cublasOperation_t transa, cublasOperation_t transb,
    int m, int n, int k, const cuComplex *alpha, /* host or device pointer */
    const cuComplex *A, int lda, long long int strideA, /* purposely signed */
    const cuComplex *B, int ldb, long long int strideB,
    const cuComplex *beta, /* host or device pointer */
    cuComplex *C, int ldc, long long int strideC, int batchCount) {
  using FuncPtr = cublasStatus_t(CUBLASWINAPI *)(
      cublasHandle_t, cublasOperation_t, cublasOperation_t, int, int, int,
      const cuComplex *, const cuComplex *, int, long long, const cuComplex *,
      int, long long, const cuComplex *, cuComplex *, int, long long, int);
  static auto func_ptr = LoadSymbol<FuncPtr>("mcblasCgemm3mStridedBatched");
  if (!func_ptr) return GetSymbolNotFoundError();
  return func_ptr(handle, transa, transb, m, n, k, alpha, A, lda, strideA, B,
                  ldb, strideB, beta, C, ldc, strideC, batchCount);
}

cublasStatus_t CUBLASWINAPI cublasZgemmStridedBatched(
    cublasHandle_t handle, cublasOperation_t transa, cublasOperation_t transb,
    int m, int n, int k,
    const cuDoubleComplex *alpha, /* host or device pointer */
    const cuDoubleComplex *A, int lda,
    long long int strideA, /* purposely signed */
    const cuDoubleComplex *B, int ldb, long long int strideB,
    const cuDoubleComplex *beta, /* host or device poi */
    cuDoubleComplex *C, int ldc, long long int strideC, int batchCount) {
  using FuncPtr = cublasStatus_t(CUBLASWINAPI *)(
      cublasHandle_t, cublasOperation_t, cublasOperation_t, int, int, int,
      const cuDoubleComplex *, const cuDoubleComplex *, int, long long,
      const cuDoubleComplex *, int, long long, const cuDoubleComplex *,
      cuDoubleComplex *, int, long long, int);
  static auto func_ptr = LoadSymbol<FuncPtr>("mcblasZgemmStridedBatched");
  if (!func_ptr) return GetSymbolNotFoundError();
  return func_ptr(handle, transa, transb, m, n, k, alpha, A, lda, strideA, B,
                  ldb, strideB, beta, C, ldc, strideC, batchCount);
}

cublasStatus_t CUBLASWINAPI cublasSgeam(
    cublasHandle_t handle, cublasOperation_t transa, cublasOperation_t transb,
    int m, int n, const float *alpha,           /* host or device pointer */
    const float *A, int lda, const float *beta, /* host or device pointer */
    const float *B, int ldb, float *C, int ldc) {
  using FuncPtr = cublasStatus_t(CUBLASWINAPI *)(
      cublasHandle_t, cublasOperation_t, cublasOperation_t, int, int,
      const float *, const float *, int, const float *, const float *, int,
      float *, int);
  static auto func_ptr = LoadSymbol<FuncPtr>("mcblasSgeam");
  if (!func_ptr) return GetSymbolNotFoundError();
  return func_ptr(handle, transa, transb, m, n, alpha, A, lda, beta, B, ldb, C,
                  ldc);
}

cublasStatus_t CUBLASWINAPI cublasDgeam(
    cublasHandle_t handle, cublasOperation_t transa, cublasOperation_t transb,
    int m, int n, const double *alpha,            /* host or device pointer */
    const double *A, int lda, const double *beta, /* host or device pointer */
    const double *B, int ldb, double *C, int ldc) {
  using FuncPtr = cublasStatus_t(CUBLASWINAPI *)(
      cublasHandle_t, cublasOperation_t, cublasOperation_t, int, int,
      const double *, const double *, int, const double *, const double *, int,
      double *, int);
  static auto func_ptr = LoadSymbol<FuncPtr>("mcblasDgeam");
  if (!func_ptr) return GetSymbolNotFoundError();
  return func_ptr(handle, transa, transb, m, n, alpha, A, lda, beta, B, ldb, C,
                  ldc);
}

cublasStatus_t CUBLASWINAPI cublasCgeam(
    cublasHandle_t handle, cublasOperation_t transa, cublasOperation_t transb,
    int m, int n, const cuComplex *alpha, /* host or device pointer */
    const cuComplex *A, int lda,
    const cuComplex *beta, /* host or device pointer */
    const cuComplex *B, int ldb, cuComplex *C, int ldc) {
  using FuncPtr = cublasStatus_t(CUBLASWINAPI *)(
      cublasHandle_t, cublasOperation_t, cublasOperation_t, int, int,
      const cuComplex *, const cuComplex *, int, const cuComplex *,
      const cuComplex *, int, cuComplex *, int);
  static auto func_ptr = LoadSymbol<FuncPtr>("mcblasCgeam");
  if (!func_ptr) return GetSymbolNotFoundError();
  return func_ptr(handle, transa, transb, m, n, alpha, A, lda, beta, B, ldb, C,
                  ldc);
}

cublasStatus_t CUBLASWINAPI cublasZgeam(
    cublasHandle_t handle, cublasOperation_t transa, cublasOperation_t transb,
    int m, int n, const cuDoubleComplex *alpha, /* host or device pointer */
    const cuDoubleComplex *A, int lda,
    const cuDoubleComplex *beta, /* host or device pointer */
    const cuDoubleComplex *B, int ldb, cuDoubleComplex *C, int ldc) {
  using FuncPtr = cublasStatus_t(CUBLASWINAPI *)(
      cublasHandle_t, cublasOperation_t, cublasOperation_t, int, int,
      const cuDoubleComplex *, const cuDoubleComplex *, int,
      const cuDoubleComplex *, const cuDoubleComplex *, int, cuDoubleComplex *,
      int);
  static auto func_ptr = LoadSymbol<FuncPtr>("mcblasZgeam");
  if (!func_ptr) return GetSymbolNotFoundError();
  return func_ptr(handle, transa, transb, m, n, alpha, A, lda, beta, B, ldb, C,
                  ldc);
}

cublasStatus_t CUBLASWINAPI cublasSgetrfBatched(
    cublasHandle_t handle, int n, float *const A[], /*Device pointer*/
    int lda, int *P,                                /*Device Pointer*/
    int *info,                                      /*Device Pointer*/
    int batchSize) {
  using FuncPtr = cublasStatus_t(CUBLASWINAPI *)(
      cublasHandle_t, int, float *const[], int, int *, int *, int);
  static auto func_ptr = LoadSymbol<FuncPtr>("mcblasSgetrfBatched");
  if (!func_ptr) return GetSymbolNotFoundError();
  return func_ptr(handle, n, A, lda, P, info, batchSize);
}

cublasStatus_t CUBLASWINAPI cublasDgetrfBatched(
    cublasHandle_t handle, int n, double *const A[], /*Device pointer*/
    int lda, int *P,                                 /*Device Pointer*/
    int *info,                                       /*Device Pointer*/
    int batchSize) {
  using FuncPtr = cublasStatus_t(CUBLASWINAPI *)(
      cublasHandle_t, int, double *const[], int, int *, int *, int);
  static auto func_ptr = LoadSymbol<FuncPtr>("mcblasDgetrfBatched");
  if (!func_ptr) return GetSymbolNotFoundError();
  return func_ptr(handle, n, A, lda, P, info, batchSize);
}

cublasStatus_t CUBLASWINAPI cublasCgetrfBatched(
    cublasHandle_t handle, int n, cuComplex *const A[], /*Device pointer*/
    int lda, int *P,                                    /*Device Pointer*/
    int *info,                                          /*Device Pointer*/
    int batchSize) {
  using FuncPtr = cublasStatus_t(CUBLASWINAPI *)(
      cublasHandle_t, int, cuComplex *const[], int, int *, int *, int);
  static auto func_ptr = LoadSymbol<FuncPtr>("mcblasCgetrfBatched");
  if (!func_ptr) return GetSymbolNotFoundError();
  return func_ptr(handle, n, A, lda, P, info, batchSize);
}

cublasStatus_t CUBLASWINAPI cublasZgetrfBatched(
    cublasHandle_t handle, int n, cuDoubleComplex *const A[], /*Device pointer*/
    int lda, int *P,                                          /*Device Pointer*/
    int *info,                                                /*Device Pointer*/
    int batchSize) {
  using FuncPtr = cublasStatus_t(CUBLASWINAPI *)(
      cublasHandle_t, int, cuDoubleComplex *const[], int, int *, int *, int);
  static auto func_ptr = LoadSymbol<FuncPtr>("mcblasZgetrfBatched");
  if (!func_ptr) return GetSymbolNotFoundError();
  return func_ptr(handle, n, A, lda, P, info, batchSize);
}

cublasStatus_t CUBLASWINAPI cublasSgetriBatched(
    cublasHandle_t handle, int n, const float *const A[], /*Device pointer*/
    int lda, const int *P,                                /*Device pointer*/
    float *const C[],                                     /*Device pointer*/
    int ldc, int *info, int batchSize) {
  using FuncPtr = cublasStatus_t(CUBLASWINAPI *)(
      cublasHandle_t, int, const float *const[], int, const int *,
      float *const[], int, int *, int);
  static auto func_ptr = LoadSymbol<FuncPtr>("mcblasSgetriBatched");
  if (!func_ptr) return GetSymbolNotFoundError();
  return func_ptr(handle, n, A, lda, P, C, ldc, info, batchSize);
}

cublasStatus_t CUBLASWINAPI cublasDgetriBatched(
    cublasHandle_t handle, int n, const double *const A[], /*Device pointer*/
    int lda, const int *P,                                 /*Device pointer*/
    double *const C[],                                     /*Device pointer*/
    int ldc, int *info, int batchSize) {
  using FuncPtr = cublasStatus_t(CUBLASWINAPI *)(
      cublasHandle_t, int, const double *const[], int, const int *,
      double *const[], int, int *, int);
  static auto func_ptr = LoadSymbol<FuncPtr>("mcblasDgetriBatched");
  if (!func_ptr) return GetSymbolNotFoundError();
  return func_ptr(handle, n, A, lda, P, C, ldc, info, batchSize);
}

cublasStatus_t CUBLASWINAPI cublasCgetriBatched(
    cublasHandle_t handle, int n, const cuComplex *const A[], /*Device pointer*/
    int lda, const int *P,                                    /*Device pointer*/
    cuComplex *const C[],                                     /*Device pointer*/
    int ldc, int *info, int batchSize) {
  using FuncPtr = cublasStatus_t(CUBLASWINAPI *)(
      cublasHandle_t, int, const cuComplex *const[], int, const int *,
      cuComplex *const[], int, int *, int);
  static auto func_ptr = LoadSymbol<FuncPtr>("mcblasCgetriBatched");
  if (!func_ptr) return GetSymbolNotFoundError();
  return func_ptr(handle, n, A, lda, P, C, ldc, info, batchSize);
}

cublasStatus_t CUBLASWINAPI
cublasZgetriBatched(cublasHandle_t handle, int n,
                    const cuDoubleComplex *const A[], /*Device pointer*/
                    int lda, const int *P,            /*Device pointer*/
                    cuDoubleComplex *const C[],       /*Device pointer*/
                    int ldc, int *info, int batchSize) {
  using FuncPtr = cublasStatus_t(CUBLASWINAPI *)(
      cublasHandle_t, int, const cuDoubleComplex *const[], int, const int *,
      cuDoubleComplex *const[], int, int *, int);
  static auto func_ptr = LoadSymbol<FuncPtr>("mcblasZgetriBatched");
  if (!func_ptr) return GetSymbolNotFoundError();
  return func_ptr(handle, n, A, lda, P, C, ldc, info, batchSize);
}

cublasStatus_t CUBLASWINAPI cublasSgetrsBatched(
    cublasHandle_t handle, cublasOperation_t trans, int n, int nrhs,
    const float *const Aarray[], int lda, const int *devIpiv,
    float *const Barray[], int ldb, int *info, int batchSize) {
  using FuncPtr = cublasStatus_t(CUBLASWINAPI *)(
      cublasHandle_t, cublasOperation_t, int, int, const float *const[], int,
      const int *, float *const[], int, int *, int);
  static auto func_ptr = LoadSymbol<FuncPtr>("mcblasSgetrsBatched");
  if (!func_ptr) return GetSymbolNotFoundError();
  return func_ptr(handle, trans, n, nrhs, Aarray, lda, devIpiv, Barray, ldb,
                  info, batchSize);
}

cublasStatus_t CUBLASWINAPI cublasDgetrsBatched(
    cublasHandle_t handle, cublasOperation_t trans, int n, int nrhs,
    const double *const Aarray[], int lda, const int *devIpiv,
    double *const Barray[], int ldb, int *info, int batchSize) {
  using FuncPtr = cublasStatus_t(CUBLASWINAPI *)(
      cublasHandle_t, cublasOperation_t, int, int, const double *const[], int,
      const int *, double *const[], int, int *, int);
  static auto func_ptr = LoadSymbol<FuncPtr>("mcblasDgetrsBatched");
  if (!func_ptr) return GetSymbolNotFoundError();
  return func_ptr(handle, trans, n, nrhs, Aarray, lda, devIpiv, Barray, ldb,
                  info, batchSize);
}

cublasStatus_t CUBLASWINAPI cublasCgetrsBatched(
    cublasHandle_t handle, cublasOperation_t trans, int n, int nrhs,
    const cuComplex *const Aarray[], int lda, const int *devIpiv,
    cuComplex *const Barray[], int ldb, int *info, int batchSize) {
  using FuncPtr = cublasStatus_t(CUBLASWINAPI *)(
      cublasHandle_t, cublasOperation_t, int, int, const cuComplex *const[],
      int, const int *, cuComplex *const[], int, int *, int);
  static auto func_ptr = LoadSymbol<FuncPtr>("mcblasCgetrsBatched");
  if (!func_ptr) return GetSymbolNotFoundError();
  return func_ptr(handle, trans, n, nrhs, Aarray, lda, devIpiv, Barray, ldb,
                  info, batchSize);
}

cublasStatus_t CUBLASWINAPI cublasZgetrsBatched(
    cublasHandle_t handle, cublasOperation_t trans, int n, int nrhs,
    const cuDoubleComplex *const Aarray[], int lda, const int *devIpiv,
    cuDoubleComplex *const Barray[], int ldb, int *info, int batchSize) {
  using FuncPtr = cublasStatus_t(CUBLASWINAPI *)(
      cublasHandle_t, cublasOperation_t, int, int,
      const cuDoubleComplex *const[], int, const int *,
      cuDoubleComplex *const[], int, int *, int);
  static auto func_ptr = LoadSymbol<FuncPtr>("mcblasZgetrsBatched");
  if (!func_ptr) return GetSymbolNotFoundError();
  return func_ptr(handle, trans, n, nrhs, Aarray, lda, devIpiv, Barray, ldb,
                  info, batchSize);
}

cublasStatus_t CUBLASWINAPI cublasStrsmBatched(
    cublasHandle_t handle, cublasSideMode_t side, cublasFillMode_t uplo,
    cublasOperation_t trans, cublasDiagType_t diag, int m, int n,
    const float *alpha, /*Host or Device Pointer*/
    const float *const A[], int lda, float *const B[], int ldb,
    int batchCount) {
  using FuncPtr = cublasStatus_t(CUBLASWINAPI *)(
      cublasHandle_t, cublasSideMode_t, cublasFillMode_t, cublasOperation_t,
      cublasDiagType_t, int, int, const float *, const float *const[], int,
      float *const[], int, int);
  static auto func_ptr = LoadSymbol<FuncPtr>("mcblasStrsmBatched");
  if (!func_ptr) return GetSymbolNotFoundError();
  return func_ptr(handle, side, uplo, trans, diag, m, n, alpha, A, lda, B, ldb,
                  batchCount);
}

cublasStatus_t CUBLASWINAPI cublasDtrsmBatched(
    cublasHandle_t handle, cublasSideMode_t side, cublasFillMode_t uplo,
    cublasOperation_t trans, cublasDiagType_t diag, int m, int n,
    const double *alpha, /*Host or Device Pointer*/
    const double *const A[], int lda, double *const B[], int ldb,
    int batchCount) {
  using FuncPtr = cublasStatus_t(CUBLASWINAPI *)(
      cublasHandle_t, cublasSideMode_t, cublasFillMode_t, cublasOperation_t,
      cublasDiagType_t, int, int, const double *, const double *const[], int,
      double *const[], int, int);
  static auto func_ptr = LoadSymbol<FuncPtr>("mcblasDtrsmBatched");
  if (!func_ptr) return GetSymbolNotFoundError();
  return func_ptr(handle, side, uplo, trans, diag, m, n, alpha, A, lda, B, ldb,
                  batchCount);
}

cublasStatus_t CUBLASWINAPI cublasCtrsmBatched(
    cublasHandle_t handle, cublasSideMode_t side, cublasFillMode_t uplo,
    cublasOperation_t trans, cublasDiagType_t diag, int m, int n,
    const cuComplex *alpha, /*Host or Device Pointer*/
    const cuComplex *const A[], int lda, cuComplex *const B[], int ldb,
    int batchCount) {
  using FuncPtr = cublasStatus_t(CUBLASWINAPI *)(
      cublasHandle_t, cublasSideMode_t, cublasFillMode_t, cublasOperation_t,
      cublasDiagType_t, int, int, const cuComplex *, const cuComplex *const[],
      int, cuComplex *const[], int, int);
  static auto func_ptr = LoadSymbol<FuncPtr>("mcblasCtrsmBatched");
  if (!func_ptr) return GetSymbolNotFoundError();
  return func_ptr(handle, side, uplo, trans, diag, m, n, alpha, A, lda, B, ldb,
                  batchCount);
}

cublasStatus_t CUBLASWINAPI cublasZtrsmBatched(
    cublasHandle_t handle, cublasSideMode_t side, cublasFillMode_t uplo,
    cublasOperation_t trans, cublasDiagType_t diag, int m, int n,
    const cuDoubleComplex *alpha, /*Host or Device Pointer*/
    const cuDoubleComplex *const A[], int lda, cuDoubleComplex *const B[],
    int ldb, int batchCount) {
  using FuncPtr = cublasStatus_t(CUBLASWINAPI *)(
      cublasHandle_t, cublasSideMode_t, cublasFillMode_t, cublasOperation_t,
      cublasDiagType_t, int, int, const cuDoubleComplex *,
      const cuDoubleComplex *const[], int, cuDoubleComplex *const[], int, int);
  static auto func_ptr = LoadSymbol<FuncPtr>("mcblasZtrsmBatched");
  if (!func_ptr) return GetSymbolNotFoundError();
  return func_ptr(handle, side, uplo, trans, diag, m, n, alpha, A, lda, B, ldb,
                  batchCount);
}

cublasStatus_t CUBLASWINAPI cublasSmatinvBatched(
    cublasHandle_t handle, int n, const float *const A[], /*Device pointer*/
    int lda, float *const Ainv[],                         /*Device pointer*/
    int lda_inv, int *info,                               /*Device Pointer*/
    int batchSize) {
  using FuncPtr =
      cublasStatus_t(CUBLASWINAPI *)(cublasHandle_t, int, const float *const[],
                                     int, float *const[], int, int *, int);
  static auto func_ptr = LoadSymbol<FuncPtr>("mcblasSmatinvBatched");
  if (!func_ptr) return GetSymbolNotFoundError();
  return func_ptr(handle, n, A, lda, Ainv, lda_inv, info, batchSize);
}

cublasStatus_t CUBLASWINAPI cublasDmatinvBatched(
    cublasHandle_t handle, int n, const double *const A[], /*Device pointer*/
    int lda, double *const Ainv[],                         /*Device pointer*/
    int lda_inv, int *info,                                /*Device Pointer*/
    int batchSize) {
  using FuncPtr =
      cublasStatus_t(CUBLASWINAPI *)(cublasHandle_t, int, const double *const[],
                                     int, double *const[], int, int *, int);
  static auto func_ptr = LoadSymbol<FuncPtr>("mcblasDmatinvBatched");
  if (!func_ptr) return GetSymbolNotFoundError();
  return func_ptr(handle, n, A, lda, Ainv, lda_inv, info, batchSize);
}

cublasStatus_t CUBLASWINAPI cublasCmatinvBatched(
    cublasHandle_t handle, int n, const cuComplex *const A[], /*Device pointer*/
    int lda, cuComplex *const Ainv[],                         /*Device pointer*/
    int lda_inv, int *info,                                   /*Device Pointer*/
    int batchSize) {
  using FuncPtr = cublasStatus_t(CUBLASWINAPI *)(
      cublasHandle_t, int, const cuComplex *const[], int, cuComplex *const[],
      int, int *, int);
  static auto func_ptr = LoadSymbol<FuncPtr>("mcblasCmatinvBatched");
  if (!func_ptr) return GetSymbolNotFoundError();
  return func_ptr(handle, n, A, lda, Ainv, lda_inv, info, batchSize);
}

cublasStatus_t CUBLASWINAPI
cublasZmatinvBatched(cublasHandle_t handle, int n,
                     const cuDoubleComplex *const A[],       /*Device pointer*/
                     int lda, cuDoubleComplex *const Ainv[], /*Device pointer*/
                     int lda_inv, int *info,                 /*Device Pointer*/
                     int batchSize) {
  using FuncPtr = cublasStatus_t(CUBLASWINAPI *)(
      cublasHandle_t, int, const cuDoubleComplex *const[], int,
      cuDoubleComplex *const[], int, int *, int);
  static auto func_ptr = LoadSymbol<FuncPtr>("mcblasZmatinvBatched");
  if (!func_ptr) return GetSymbolNotFoundError();
  return func_ptr(handle, n, A, lda, Ainv, lda_inv, info, batchSize);
}

cublasStatus_t CUBLASWINAPI
cublasSgeqrfBatched(cublasHandle_t handle, int m, int n,
                    float *const Aarray[],            /*Device pointer*/
                    int lda, float *const TauArray[], /*Device pointer*/
                    int *info, int batchSize) {
  using FuncPtr =
      cublasStatus_t(CUBLASWINAPI *)(cublasHandle_t, int, int, float *const[],
                                     int, float *const[], int *, int);
  static auto func_ptr = LoadSymbol<FuncPtr>("mcblasSgeqrfBatched");
  if (!func_ptr) return GetSymbolNotFoundError();
  return func_ptr(handle, m, n, Aarray, lda, TauArray, info, batchSize);
}

cublasStatus_t CUBLASWINAPI
cublasDgeqrfBatched(cublasHandle_t handle, int m, int n,
                    double *const Aarray[],            /*Device pointer*/
                    int lda, double *const TauArray[], /*Device pointer*/
                    int *info, int batchSize) {
  using FuncPtr =
      cublasStatus_t(CUBLASWINAPI *)(cublasHandle_t, int, int, double *const[],
                                     int, double *const[], int *, int);
  static auto func_ptr = LoadSymbol<FuncPtr>("mcblasDgeqrfBatched");
  if (!func_ptr) return GetSymbolNotFoundError();
  return func_ptr(handle, m, n, Aarray, lda, TauArray, info, batchSize);
}

cublasStatus_t CUBLASWINAPI
cublasCgeqrfBatched(cublasHandle_t handle, int m, int n,
                    cuComplex *const Aarray[],            /*Device pointer*/
                    int lda, cuComplex *const TauArray[], /*Device pointer*/
                    int *info, int batchSize) {
  using FuncPtr = cublasStatus_t(CUBLASWINAPI *)(
      cublasHandle_t, int, int, cuComplex *const[], int, cuComplex *const[],
      int *, int);
  static auto func_ptr = LoadSymbol<FuncPtr>("mcblasCgeqrfBatched");
  if (!func_ptr) return GetSymbolNotFoundError();
  return func_ptr(handle, m, n, Aarray, lda, TauArray, info, batchSize);
}

cublasStatus_t CUBLASWINAPI cublasZgeqrfBatched(
    cublasHandle_t handle, int m, int n,
    cuDoubleComplex *const Aarray[],            /*Device pointer*/
    int lda, cuDoubleComplex *const TauArray[], /*Device pointer*/
    int *info, int batchSize) {
  using FuncPtr = cublasStatus_t(CUBLASWINAPI *)(
      cublasHandle_t, int, int, cuDoubleComplex *const[], int,
      cuDoubleComplex *const[], int *, int);
  static auto func_ptr = LoadSymbol<FuncPtr>("mcblasZgeqrfBatched");
  if (!func_ptr) return GetSymbolNotFoundError();
  return func_ptr(handle, m, n, Aarray, lda, TauArray, info, batchSize);
}

cublasStatus_t CUBLASWINAPI
cublasSgelsBatched(cublasHandle_t handle, cublasOperation_t trans, int m, int n,
                   int nrhs, float *const Aarray[],       /*Device pointer*/
                   int lda, float *const Carray[],        /*Device pointer*/
                   int ldc, int *info, int *devInfoArray, /*Device pointer*/
                   int batchSize) {
  using FuncPtr = cublasStatus_t(CUBLASWINAPI *)(
      cublasHandle_t, cublasOperation_t, int, int, int, float *const[], int,
      float *const[], int, int *, int *, int);
  static auto func_ptr = LoadSymbol<FuncPtr>("mcblasSgelsBatched");
  if (!func_ptr) return GetSymbolNotFoundError();
  return func_ptr(handle, trans, m, n, nrhs, Aarray, lda, Carray, ldc, info,
                  devInfoArray, batchSize);
}

cublasStatus_t CUBLASWINAPI
cublasDgelsBatched(cublasHandle_t handle, cublasOperation_t trans, int m, int n,
                   int nrhs, double *const Aarray[],      /*Device pointer*/
                   int lda, double *const Carray[],       /*Device pointer*/
                   int ldc, int *info, int *devInfoArray, /*Device pointer*/
                   int batchSize) {
  using FuncPtr = cublasStatus_t(CUBLASWINAPI *)(
      cublasHandle_t, cublasOperation_t, int, int, int, double *const[], int,
      double *const[], int, int *, int *, int);
  static auto func_ptr = LoadSymbol<FuncPtr>("mcblasDgelsBatched");
  if (!func_ptr) return GetSymbolNotFoundError();
  return func_ptr(handle, trans, m, n, nrhs, Aarray, lda, Carray, ldc, info,
                  devInfoArray, batchSize);
}

cublasStatus_t CUBLASWINAPI
cublasCgelsBatched(cublasHandle_t handle, cublasOperation_t trans, int m, int n,
                   int nrhs, cuComplex *const Aarray[], /*Device pointer*/
                   int lda, cuComplex *const Carray[],  /*Device pointer*/
                   int ldc, int *info, int *devInfoArray, int batchSize) {
  using FuncPtr = cublasStatus_t(CUBLASWINAPI *)(
      cublasHandle_t, cublasOperation_t, int, int, int, cuComplex *const[], int,
      cuComplex *const[], int, int *, int *, int);
  static auto func_ptr = LoadSymbol<FuncPtr>("mcblasCgelsBatched");
  if (!func_ptr) return GetSymbolNotFoundError();
  return func_ptr(handle, trans, m, n, nrhs, Aarray, lda, Carray, ldc, info,
                  devInfoArray, batchSize);
}

cublasStatus_t CUBLASWINAPI
cublasZgelsBatched(cublasHandle_t handle, cublasOperation_t trans, int m, int n,
                   int nrhs, cuDoubleComplex *const Aarray[], /*Device pointer*/
                   int lda, cuDoubleComplex *const Carray[],  /*Device pointer*/
                   int ldc, int *info, int *devInfoArray, int batchSize) {
  using FuncPtr = cublasStatus_t(CUBLASWINAPI *)(
      cublasHandle_t, cublasOperation_t, int, int, int,
      cuDoubleComplex *const[], int, cuDoubleComplex *const[], int, int *,
      int *, int);
  static auto func_ptr = LoadSymbol<FuncPtr>("mcblasZgelsBatched");
  if (!func_ptr) return GetSymbolNotFoundError();
  return func_ptr(handle, trans, m, n, nrhs, Aarray, lda, Carray, ldc, info,
                  devInfoArray, batchSize);
}

cublasStatus_t CUBLASWINAPI cublasSdgmm(cublasHandle_t handle,
                                        cublasSideMode_t mode, int m, int n,
                                        const float *A, int lda, const float *x,
                                        int incx, float *C, int ldc) {
  using FuncPtr = cublasStatus_t(CUBLASWINAPI *)(
      cublasHandle_t, cublasSideMode_t, int, int, const float *, int,
      const float *, int, float *, int);
  static auto func_ptr = LoadSymbol<FuncPtr>("mcblasSdgmm");
  if (!func_ptr) return GetSymbolNotFoundError();
  return func_ptr(handle, mode, m, n, A, lda, x, incx, C, ldc);
}

cublasStatus_t CUBLASWINAPI cublasDdgmm(cublasHandle_t handle,
                                        cublasSideMode_t mode, int m, int n,
                                        const double *A, int lda,
                                        const double *x, int incx, double *C,
                                        int ldc) {
  using FuncPtr = cublasStatus_t(CUBLASWINAPI *)(
      cublasHandle_t, cublasSideMode_t, int, int, const double *, int,
      const double *, int, double *, int);
  static auto func_ptr = LoadSymbol<FuncPtr>("mcblasDdgmm");
  if (!func_ptr) return GetSymbolNotFoundError();
  return func_ptr(handle, mode, m, n, A, lda, x, incx, C, ldc);
}

cublasStatus_t CUBLASWINAPI cublasCdgmm(cublasHandle_t handle,
                                        cublasSideMode_t mode, int m, int n,
                                        const cuComplex *A, int lda,
                                        const cuComplex *x, int incx,
                                        cuComplex *C, int ldc) {
  using FuncPtr = cublasStatus_t(CUBLASWINAPI *)(
      cublasHandle_t, cublasSideMode_t, int, int, const cuComplex *, int,
      const cuComplex *, int, cuComplex *, int);
  static auto func_ptr = LoadSymbol<FuncPtr>("mcblasCdgmm");
  if (!func_ptr) return GetSymbolNotFoundError();
  return func_ptr(handle, mode, m, n, A, lda, x, incx, C, ldc);
}

cublasStatus_t CUBLASWINAPI cublasZdgmm(cublasHandle_t handle,
                                        cublasSideMode_t mode, int m, int n,
                                        const cuDoubleComplex *A, int lda,
                                        const cuDoubleComplex *x, int incx,
                                        cuDoubleComplex *C, int ldc) {
  using FuncPtr = cublasStatus_t(CUBLASWINAPI *)(
      cublasHandle_t, cublasSideMode_t, int, int, const cuDoubleComplex *, int,
      const cuDoubleComplex *, int, cuDoubleComplex *, int);
  static auto func_ptr = LoadSymbol<FuncPtr>("mcblasZdgmm");
  if (!func_ptr) return GetSymbolNotFoundError();
  return func_ptr(handle, mode, m, n, A, lda, x, incx, C, ldc);
}

cublasStatus_t CUBLASWINAPI cublasStpttr(cublasHandle_t handle,
                                         cublasFillMode_t uplo, int n,
                                         const float *AP, float *A, int lda) {
  using FuncPtr = cublasStatus_t(CUBLASWINAPI *)(
      cublasHandle_t, cublasFillMode_t, int, const float *, float *, int);
  static auto func_ptr = LoadSymbol<FuncPtr>("mcblasStpttr");
  if (!func_ptr) return GetSymbolNotFoundError();
  return func_ptr(handle, uplo, n, AP, A, lda);
}

cublasStatus_t CUBLASWINAPI cublasDtpttr(cublasHandle_t handle,
                                         cublasFillMode_t uplo, int n,
                                         const double *AP, double *A, int lda) {
  using FuncPtr = cublasStatus_t(CUBLASWINAPI *)(
      cublasHandle_t, cublasFillMode_t, int, const double *, double *, int);
  static auto func_ptr = LoadSymbol<FuncPtr>("mcblasDtpttr");
  if (!func_ptr) return GetSymbolNotFoundError();
  return func_ptr(handle, uplo, n, AP, A, lda);
}

cublasStatus_t CUBLASWINAPI cublasCtpttr(cublasHandle_t handle,
                                         cublasFillMode_t uplo, int n,
                                         const cuComplex *AP, cuComplex *A,
                                         int lda) {
  using FuncPtr =
      cublasStatus_t(CUBLASWINAPI *)(cublasHandle_t, cublasFillMode_t, int,
                                     const cuComplex *, cuComplex *, int);
  static auto func_ptr = LoadSymbol<FuncPtr>("mcblasCtpttr");
  if (!func_ptr) return GetSymbolNotFoundError();
  return func_ptr(handle, uplo, n, AP, A, lda);
}

cublasStatus_t CUBLASWINAPI cublasZtpttr(cublasHandle_t handle,
                                         cublasFillMode_t uplo, int n,
                                         const cuDoubleComplex *AP,
                                         cuDoubleComplex *A, int lda) {
  using FuncPtr = cublasStatus_t(CUBLASWINAPI *)(
      cublasHandle_t, cublasFillMode_t, int, const cuDoubleComplex *,
      cuDoubleComplex *, int);
  static auto func_ptr = LoadSymbol<FuncPtr>("mcblasZtpttr");
  if (!func_ptr) return GetSymbolNotFoundError();
  return func_ptr(handle, uplo, n, AP, A, lda);
}

cublasStatus_t CUBLASWINAPI cublasStrttp(cublasHandle_t handle,
                                         cublasFillMode_t uplo, int n,
                                         const float *A, int lda, float *AP) {
  using FuncPtr = cublasStatus_t(CUBLASWINAPI *)(
      cublasHandle_t, cublasFillMode_t, int, const float *, int, float *);
  static auto func_ptr = LoadSymbol<FuncPtr>("mcblasStrttp");
  if (!func_ptr) return GetSymbolNotFoundError();
  return func_ptr(handle, uplo, n, A, lda, AP);
}

cublasStatus_t CUBLASWINAPI cublasDtrttp(cublasHandle_t handle,
                                         cublasFillMode_t uplo, int n,
                                         const double *A, int lda, double *AP) {
  using FuncPtr = cublasStatus_t(CUBLASWINAPI *)(
      cublasHandle_t, cublasFillMode_t, int, const double *, int, double *);
  static auto func_ptr = LoadSymbol<FuncPtr>("mcblasDtrttp");
  if (!func_ptr) return GetSymbolNotFoundError();
  return func_ptr(handle, uplo, n, A, lda, AP);
}

cublasStatus_t CUBLASWINAPI cublasCtrttp(cublasHandle_t handle,
                                         cublasFillMode_t uplo, int n,
                                         const cuComplex *A, int lda,
                                         cuComplex *AP) {
  using FuncPtr =
      cublasStatus_t(CUBLASWINAPI *)(cublasHandle_t, cublasFillMode_t, int,
                                     const cuComplex *, int, cuComplex *);
  static auto func_ptr = LoadSymbol<FuncPtr>("mcblasCtrttp");
  if (!func_ptr) return GetSymbolNotFoundError();
  return func_ptr(handle, uplo, n, A, lda, AP);
}

cublasStatus_t CUBLASWINAPI cublasZtrttp(cublasHandle_t handle,
                                         cublasFillMode_t uplo, int n,
                                         const cuDoubleComplex *A, int lda,
                                         cuDoubleComplex *AP) {
  using FuncPtr = cublasStatus_t(CUBLASWINAPI *)(
      cublasHandle_t, cublasFillMode_t, int, const cuDoubleComplex *, int,
      cuDoubleComplex *);
  static auto func_ptr = LoadSymbol<FuncPtr>("mcblasZtrttp");
  if (!func_ptr) return GetSymbolNotFoundError();
  return func_ptr(handle, uplo, n, A, lda, AP);
}
//redefine wrapper 
//cublasStatus CUBLASWINAPI cublasInit(void) {
//  using FuncPtr = cublasStatus_t(CUBLASWINAPI *)();
//  static auto func_ptr = LoadSymbol<FuncPtr>("mcblasInit");
//  if (!func_ptr) return GetSymbolNotFoundError();
//  return func_ptr();
//}
//
//cublasStatus CUBLASWINAPI cublasShutdown(void) {
//  using FuncPtr = cublasStatus_t(CUBLASWINAPI *)();
//  static auto func_ptr = LoadSymbol<FuncPtr>("mcblasShutdown");
//  if (!func_ptr) return GetSymbolNotFoundError();
//  return func_ptr();
//}
//
//cublasStatus CUBLASWINAPI cublasGetError(void) {
//  using FuncPtr = cublasStatus_t(CUBLASWINAPI *)();
//  static auto func_ptr = LoadSymbol<FuncPtr>("mcblasGetError");
//  if (!func_ptr) return GetSymbolNotFoundError();
//  return func_ptr();
//}
//
//cublasStatus CUBLASWINAPI cublasGetVersion(int *version) {
//  using FuncPtr = cublasStatus_t(CUBLASWINAPI *)(int *);
//  static auto func_ptr = LoadSymbol<FuncPtr>("mcblasGetVersion");
//  if (!func_ptr) return GetSymbolNotFoundError();
//  return func_ptr(version);
//}
//
//cublasStatus CUBLASWINAPI cublasAlloc(int n, int elemSize, void **devicePtr) {
//  using FuncPtr = cublasStatus_t(CUBLASWINAPI *)(int, int, void **);
//  static auto func_ptr = LoadSymbol<FuncPtr>("mcblasAlloc");
//  if (!func_ptr) return GetSymbolNotFoundError();
//  return func_ptr(n, elemSize, devicePtr);
//}
//
//cublasStatus CUBLASWINAPI cublasFree(void *devicePtr) {
//  using FuncPtr = cublasStatus_t(CUBLASWINAPI *)(void *);
//  static auto func_ptr = LoadSymbol<FuncPtr>("mcblasFree");
//  if (!func_ptr) return GetSymbolNotFoundError();
//  return func_ptr(devicePtr);
//}
//
//cublasStatus CUBLASWINAPI cublasSetKernelStream(cudaStream_t stream) {
//  using FuncPtr = cublasStatus_t(CUBLASWINAPI *)(cudaStream_t);
//  static auto func_ptr = LoadSymbol<FuncPtr>("mcblasSetKernelStream");
//  if (!func_ptr) return GetSymbolNotFoundError();
//  return func_ptr(stream);
//}

/*float CUBLASWINAPI cublasSnrm2(int n, const float *x, int incx) {
  using FuncPtr = float(CUBLASWINAPI *)(int, const float *, int);
  static auto func_ptr = LoadSymbol<FuncPtr>("mcblasSnrm2");
  if (!func_ptr) LogFatalSymbolNotFound("mcblasSnrm2");
  return func_ptr(n, x, incx);
}

double CUBLASWINAPI cublasDnrm2(int n, const double *x, int incx) {
  using FuncPtr = double(CUBLASWINAPI *)(int, const double *, int);
  static auto func_ptr = LoadSymbol<FuncPtr>("mcblasDnrm2");
  if (!func_ptr) LogFatalSymbolNotFound("mcblasDnrm2");
  return func_ptr(n, x, incx);
}

float CUBLASWINAPI cublasScnrm2(int n, const cuComplex *x, int incx) {
  using FuncPtr = float(CUBLASWINAPI *)(int, const cuComplex *, int);
  static auto func_ptr = LoadSymbol<FuncPtr>("mcblasScnrm2");
  if (!func_ptr) LogFatalSymbolNotFound("mcblasScnrm2");
  return func_ptr(n, x, incx);
}

double CUBLASWINAPI cublasDznrm2(int n, const cuDoubleComplex *x, int incx) {
  using FuncPtr = double(CUBLASWINAPI *)(int, const cuDoubleComplex *, int);
  static auto func_ptr = LoadSymbol<FuncPtr>("mcblasDznrm2");
  if (!func_ptr) LogFatalSymbolNotFound("mcblasDznrm2");
  return func_ptr(n, x, incx);
}

float CUBLASWINAPI cublasSdot(int n, const float *x, int incx, const float *y,
                              int incy) {
  using FuncPtr =
      float(CUBLASWINAPI *)(int, const float *, int, const float *, int);
  static auto func_ptr = LoadSymbol<FuncPtr>("mcblasSdot");
  if (!func_ptr) LogFatalSymbolNotFound("mcblasSdot");
  return func_ptr(n, x, incx, y, incy);
}

double CUBLASWINAPI cublasDdot(int n, const double *x, int incx,
                               const double *y, int incy) {
  using FuncPtr =
      double(CUBLASWINAPI *)(int, const double *, int, const double *, int);
  static auto func_ptr = LoadSymbol<FuncPtr>("mcblasDdot");
  if (!func_ptr) LogFatalSymbolNotFound("mcblasDdot");
  return func_ptr(n, x, incx, y, incy);
}

cuComplex CUBLASWINAPI cublasCdotu(int n, const cuComplex *x, int incx,
                                   const cuComplex *y, int incy) {
  using FuncPtr = cuComplex(CUBLASWINAPI *)(int, const cuComplex *, int,
                                            const cuComplex *, int);
  static auto func_ptr = LoadSymbol<FuncPtr>("mcblasCdotu");
  if (!func_ptr) LogFatalSymbolNotFound("mcblasCdotu");
  return func_ptr(n, x, incx, y, incy);
}

cuComplex CUBLASWINAPI cublasCdotc(int n, const cuComplex *x, int incx,
                                   const cuComplex *y, int incy) {
  using FuncPtr = cuComplex(CUBLASWINAPI *)(int, const cuComplex *, int,
                                            const cuComplex *, int);
  static auto func_ptr = LoadSymbol<FuncPtr>("mcblasCdotc");
  if (!func_ptr) LogFatalSymbolNotFound("mcblasCdotc");
  return func_ptr(n, x, incx, y, incy);
}

cuDoubleComplex CUBLASWINAPI cublasZdotu(int n, const cuDoubleComplex *x,
                                         int incx, const cuDoubleComplex *y,
                                         int incy) {
  using FuncPtr = cuDoubleComplex(CUBLASWINAPI *)(
      int, const cuDoubleComplex *, int, const cuDoubleComplex *, int);
  static auto func_ptr = LoadSymbol<FuncPtr>("mcblasZdotu");
  if (!func_ptr) LogFatalSymbolNotFound("mcblasZdotu");
  return func_ptr(n, x, incx, y, incy);
}

cuDoubleComplex CUBLASWINAPI cublasZdotc(int n, const cuDoubleComplex *x,
                                         int incx, const cuDoubleComplex *y,
                                         int incy) {
  using FuncPtr = cuDoubleComplex(CUBLASWINAPI *)(
      int, const cuDoubleComplex *, int, const cuDoubleComplex *, int);
  static auto func_ptr = LoadSymbol<FuncPtr>("mcblasZdotc");
  if (!func_ptr) LogFatalSymbolNotFound("mcblasZdotc");
  return func_ptr(n, x, incx, y, incy);
}

void CUBLASWINAPI cublasSscal(int n, float alpha, float *x, int incx) {
  using FuncPtr = void(CUBLASWINAPI *)(int, float, float *, int);
  static auto func_ptr = LoadSymbol<FuncPtr>("mcblasSscal");
  if (!func_ptr) LogFatalSymbolNotFound("mcblasSscal");
  return func_ptr(n, alpha, x, incx);
}

void CUBLASWINAPI cublasDscal(int n, double alpha, double *x, int incx) {
  using FuncPtr = void(CUBLASWINAPI *)(int, double, double *, int);
  static auto func_ptr = LoadSymbol<FuncPtr>("mcblasDscal");
  if (!func_ptr) LogFatalSymbolNotFound("mcblasDscal");
  return func_ptr(n, alpha, x, incx);
}

void CUBLASWINAPI cublasCscal(int n, cuComplex alpha, cuComplex *x, int incx) {
  using FuncPtr = void(CUBLASWINAPI *)(int, cuComplex, cuComplex *, int);
  static auto func_ptr = LoadSymbol<FuncPtr>("mcblasCscal");
  if (!func_ptr) LogFatalSymbolNotFound("mcblasCscal");
  return func_ptr(n, alpha, x, incx);
}

void CUBLASWINAPI cublasZscal(int n, cuDoubleComplex alpha, cuDoubleComplex *x,
                              int incx) {
  using FuncPtr =
      void(CUBLASWINAPI *)(int, cuDoubleComplex, cuDoubleComplex *, int);
  static auto func_ptr = LoadSymbol<FuncPtr>("mcblasZscal");
  if (!func_ptr) LogFatalSymbolNotFound("mcblasZscal");
  return func_ptr(n, alpha, x, incx);
}

void CUBLASWINAPI cublasCsscal(int n, float alpha, cuComplex *x, int incx) {
  using FuncPtr = void(CUBLASWINAPI *)(int, float, cuComplex *, int);
  static auto func_ptr = LoadSymbol<FuncPtr>("mcblasCsscal");
  if (!func_ptr) LogFatalSymbolNotFound("mcblasCsscal");
  return func_ptr(n, alpha, x, incx);
}

void CUBLASWINAPI cublasZdscal(int n, double alpha, cuDoubleComplex *x,
                               int incx) {
  using FuncPtr = void(CUBLASWINAPI *)(int, double, cuDoubleComplex *, int);
  static auto func_ptr = LoadSymbol<FuncPtr>("mcblasZdscal");
  if (!func_ptr) LogFatalSymbolNotFound("mcblasZdscal");
  return func_ptr(n, alpha, x, incx);
}

void CUBLASWINAPI cublasSaxpy(int n, float alpha, const float *x, int incx,
                              float *y, int incy) {
  using FuncPtr =
      void(CUBLASWINAPI *)(int, float, const float *, int, float *, int);
  static auto func_ptr = LoadSymbol<FuncPtr>("mcblasSaxpy");
  if (!func_ptr) LogFatalSymbolNotFound("mcblasSaxpy");
  return func_ptr(n, alpha, x, incx, y, incy);
}

void CUBLASWINAPI cublasDaxpy(int n, double alpha, const double *x, int incx,
                              double *y, int incy) {
  using FuncPtr =
      void(CUBLASWINAPI *)(int, double, const double *, int, double *, int);
  static auto func_ptr = LoadSymbol<FuncPtr>("mcblasDaxpy");
  if (!func_ptr) LogFatalSymbolNotFound("mcblasDaxpy");
  return func_ptr(n, alpha, x, incx, y, incy);
}

void CUBLASWINAPI cublasCaxpy(int n, cuComplex alpha, const cuComplex *x,
                              int incx, cuComplex *y, int incy) {
  using FuncPtr = void(CUBLASWINAPI *)(int, cuComplex, const cuComplex *, int,
                                       cuComplex *, int);
  static auto func_ptr = LoadSymbol<FuncPtr>("mcblasCaxpy");
  if (!func_ptr) LogFatalSymbolNotFound("mcblasCaxpy");
  return func_ptr(n, alpha, x, incx, y, incy);
}

void CUBLASWINAPI cublasZaxpy(int n, cuDoubleComplex alpha,
                              const cuDoubleComplex *x, int incx,
                              cuDoubleComplex *y, int incy) {
  using FuncPtr =
      void(CUBLASWINAPI *)(int, cuDoubleComplex, const cuDoubleComplex *, int,
                           cuDoubleComplex *, int);
  static auto func_ptr = LoadSymbol<FuncPtr>("mcblasZaxpy");
  if (!func_ptr) LogFatalSymbolNotFound("mcblasZaxpy");
  return func_ptr(n, alpha, x, incx, y, incy);
}

void CUBLASWINAPI cublasScopy(int n, const float *x, int incx, float *y,
                              int incy) {
  using FuncPtr = void(CUBLASWINAPI *)(int, const float *, int, float *, int);
  static auto func_ptr = LoadSymbol<FuncPtr>("mcblasScopy");
  if (!func_ptr) LogFatalSymbolNotFound("mcblasScopy");
  return func_ptr(n, x, incx, y, incy);
}

void CUBLASWINAPI cublasDcopy(int n, const double *x, int incx, double *y,
                              int incy) {
  using FuncPtr = void(CUBLASWINAPI *)(int, const double *, int, double *, int);
  static auto func_ptr = LoadSymbol<FuncPtr>("mcblasDcopy");
  if (!func_ptr) LogFatalSymbolNotFound("mcblasDcopy");
  return func_ptr(n, x, incx, y, incy);
}

void CUBLASWINAPI cublasCcopy(int n, const cuComplex *x, int incx, cuComplex *y,
                              int incy) {
  using FuncPtr =
      void(CUBLASWINAPI *)(int, const cuComplex *, int, cuComplex *, int);
  static auto func_ptr = LoadSymbol<FuncPtr>("mcblasCcopy");
  if (!func_ptr) LogFatalSymbolNotFound("mcblasCcopy");
  return func_ptr(n, x, incx, y, incy);
}

void CUBLASWINAPI cublasZcopy(int n, const cuDoubleComplex *x, int incx,
                              cuDoubleComplex *y, int incy) {
  using FuncPtr = void(CUBLASWINAPI *)(int, const cuDoubleComplex *, int,
                                       cuDoubleComplex *, int);
  static auto func_ptr = LoadSymbol<FuncPtr>("mcblasZcopy");
  if (!func_ptr) LogFatalSymbolNotFound("mcblasZcopy");
  return func_ptr(n, x, incx, y, incy);
}

void CUBLASWINAPI cublasSswap(int n, float *x, int incx, float *y, int incy) {
  using FuncPtr = void(CUBLASWINAPI *)(int, float *, int, float *, int);
  static auto func_ptr = LoadSymbol<FuncPtr>("mcblasSswap");
  if (!func_ptr) LogFatalSymbolNotFound("mcblasSswap");
  return func_ptr(n, x, incx, y, incy);
}

void CUBLASWINAPI cublasDswap(int n, double *x, int incx, double *y, int incy) {
  using FuncPtr = void(CUBLASWINAPI *)(int, double *, int, double *, int);
  static auto func_ptr = LoadSymbol<FuncPtr>("mcblasDswap");
  if (!func_ptr) LogFatalSymbolNotFound("mcblasDswap");
  return func_ptr(n, x, incx, y, incy);
}

void CUBLASWINAPI cublasCswap(int n, cuComplex *x, int incx, cuComplex *y,
                              int incy) {
  using FuncPtr = void(CUBLASWINAPI *)(int, cuComplex *, int, cuComplex *, int);
  static auto func_ptr = LoadSymbol<FuncPtr>("mcblasCswap");
  if (!func_ptr) LogFatalSymbolNotFound("mcblasCswap");
  return func_ptr(n, x, incx, y, incy);
}

void CUBLASWINAPI cublasZswap(int n, cuDoubleComplex *x, int incx,
                              cuDoubleComplex *y, int incy) {
  using FuncPtr =
      void(CUBLASWINAPI *)(int, cuDoubleComplex *, int, cuDoubleComplex *, int);
  static auto func_ptr = LoadSymbol<FuncPtr>("mcblasZswap");
  if (!func_ptr) LogFatalSymbolNotFound("mcblasZswap");
  return func_ptr(n, x, incx, y, incy);
}

int CUBLASWINAPI cublasIsamax(int n, const float *x, int incx) {
  using FuncPtr = int(CUBLASWINAPI *)(int, const float *, int);
  static auto func_ptr = LoadSymbol<FuncPtr>("mcblasIsamax");
  if (!func_ptr) LogFatalSymbolNotFound("mcblasIsamax");
  return func_ptr(n, x, incx);
}

int CUBLASWINAPI cublasIdamax(int n, const double *x, int incx) {
  using FuncPtr = int(CUBLASWINAPI *)(int, const double *, int);
  static auto func_ptr = LoadSymbol<FuncPtr>("mcblasIdamax");
  if (!func_ptr) LogFatalSymbolNotFound("mcblasIdamax");
  return func_ptr(n, x, incx);
}

int CUBLASWINAPI cublasIcamax(int n, const cuComplex *x, int incx) {
  using FuncPtr = int(CUBLASWINAPI *)(int, const cuComplex *, int);
  static auto func_ptr = LoadSymbol<FuncPtr>("mcblasIcamax");
  if (!func_ptr) LogFatalSymbolNotFound("mcblasIcamax");
  return func_ptr(n, x, incx);
}

int CUBLASWINAPI cublasIzamax(int n, const cuDoubleComplex *x, int incx) {
  using FuncPtr = int(CUBLASWINAPI *)(int, const cuDoubleComplex *, int);
  static auto func_ptr = LoadSymbol<FuncPtr>("mcblasIzamax");
  if (!func_ptr) LogFatalSymbolNotFound("mcblasIzamax");
  return func_ptr(n, x, incx);
}

int CUBLASWINAPI cublasIsamin(int n, const float *x, int incx) {
  using FuncPtr = int(CUBLASWINAPI *)(int, const float *, int);
  static auto func_ptr = LoadSymbol<FuncPtr>("mcblasIsamin");
  if (!func_ptr) LogFatalSymbolNotFound("mcblasIsamin");
  return func_ptr(n, x, incx);
}

int CUBLASWINAPI cublasIdamin(int n, const double *x, int incx) {
  using FuncPtr = int(CUBLASWINAPI *)(int, const double *, int);
  static auto func_ptr = LoadSymbol<FuncPtr>("mcblasIdamin");
  if (!func_ptr) LogFatalSymbolNotFound("mcblasIdamin");
  return func_ptr(n, x, incx);
}

int CUBLASWINAPI cublasIcamin(int n, const cuComplex *x, int incx) {
  using FuncPtr = int(CUBLASWINAPI *)(int, const cuComplex *, int);
  static auto func_ptr = LoadSymbol<FuncPtr>("mcblasIcamin");
  if (!func_ptr) LogFatalSymbolNotFound("mcblasIcamin");
  return func_ptr(n, x, incx);
}

int CUBLASWINAPI cublasIzamin(int n, const cuDoubleComplex *x, int incx) {
  using FuncPtr = int(CUBLASWINAPI *)(int, const cuDoubleComplex *, int);
  static auto func_ptr = LoadSymbol<FuncPtr>("mcblasIzamin");
  if (!func_ptr) LogFatalSymbolNotFound("mcblasIzamin");
  return func_ptr(n, x, incx);
}

float CUBLASWINAPI cublasSasum(int n, const float *x, int incx) {
  using FuncPtr = float(CUBLASWINAPI *)(int, const float *, int);
  static auto func_ptr = LoadSymbol<FuncPtr>("mcblasSasum");
  if (!func_ptr) LogFatalSymbolNotFound("mcblasSasum");
  return func_ptr(n, x, incx);
}

double CUBLASWINAPI cublasDasum(int n, const double *x, int incx) {
  using FuncPtr = double(CUBLASWINAPI *)(int, const double *, int);
  static auto func_ptr = LoadSymbol<FuncPtr>("mcblasDasum");
  if (!func_ptr) LogFatalSymbolNotFound("mcblasDasum");
  return func_ptr(n, x, incx);
}

float CUBLASWINAPI cublasScasum(int n, const cuComplex *x, int incx) {
  using FuncPtr = float(CUBLASWINAPI *)(int, const cuComplex *, int);
  static auto func_ptr = LoadSymbol<FuncPtr>("mcblasScasum");
  if (!func_ptr) LogFatalSymbolNotFound("mcblasScasum");
  return func_ptr(n, x, incx);
}

double CUBLASWINAPI cublasDzasum(int n, const cuDoubleComplex *x, int incx) {
  using FuncPtr = double(CUBLASWINAPI *)(int, const cuDoubleComplex *, int);
  static auto func_ptr = LoadSymbol<FuncPtr>("mcblasDzasum");
  if (!func_ptr) LogFatalSymbolNotFound("mcblasDzasum");
  return func_ptr(n, x, incx);
}

void CUBLASWINAPI cublasSrot(int n, float *x, int incx, float *y, int incy,
                             float sc, float ss) {
  using FuncPtr =
      void(CUBLASWINAPI *)(int, float *, int, float *, int, float, float);
  static auto func_ptr = LoadSymbol<FuncPtr>("mcblasSrot");
  if (!func_ptr) LogFatalSymbolNotFound("mcblasSrot");
  return func_ptr(n, x, incx, y, incy, sc, ss);
}

void CUBLASWINAPI cublasDrot(int n, double *x, int incx, double *y, int incy,
                             double sc, double ss) {
  using FuncPtr =
      void(CUBLASWINAPI *)(int, double *, int, double *, int, double, double);
  static auto func_ptr = LoadSymbol<FuncPtr>("mcblasDrot");
  if (!func_ptr) LogFatalSymbolNotFound("mcblasDrot");
  return func_ptr(n, x, incx, y, incy, sc, ss);
}

void CUBLASWINAPI cublasCrot(int n, cuComplex *x, int incx, cuComplex *y,
                             int incy, float c, cuComplex s) {
  using FuncPtr = void(CUBLASWINAPI *)(int, cuComplex *, int, cuComplex *, int,
                                       float, cuComplex);
  static auto func_ptr = LoadSymbol<FuncPtr>("mcblasCrot");
  if (!func_ptr) LogFatalSymbolNotFound("mcblasCrot");
  return func_ptr(n, x, incx, y, incy, c, s);
}

void CUBLASWINAPI cublasZrot(int n, cuDoubleComplex *x, int incx,
                             cuDoubleComplex *y, int incy, double sc,
                             cuDoubleComplex cs) {
  using FuncPtr =
      void(CUBLASWINAPI *)(int, cuDoubleComplex *, int, cuDoubleComplex *, int,
                           double, cuDoubleComplex);
  static auto func_ptr = LoadSymbol<FuncPtr>("mcblasZrot");
  if (!func_ptr) LogFatalSymbolNotFound("mcblasZrot");
  return func_ptr(n, x, incx, y, incy, sc, cs);
}

void CUBLASWINAPI cublasCsrot(int n, cuComplex *x, int incx, cuComplex *y,
                              int incy, float c, float s) {
  using FuncPtr = void(CUBLASWINAPI *)(int, cuComplex *, int, cuComplex *, int,
                                       float, float);
  static auto func_ptr = LoadSymbol<FuncPtr>("mcblasCsrot");
  if (!func_ptr) LogFatalSymbolNotFound("mcblasCsrot");
  return func_ptr(n, x, incx, y, incy, c, s);
}

void CUBLASWINAPI cublasZdrot(int n, cuDoubleComplex *x, int incx,
                              cuDoubleComplex *y, int incy, double c,
                              double s) {
  using FuncPtr = void(CUBLASWINAPI *)(int, cuDoubleComplex *, int,
                                       cuDoubleComplex *, int, double, double);
  static auto func_ptr = LoadSymbol<FuncPtr>("mcblasZdrot");
  if (!func_ptr) LogFatalSymbolNotFound("mcblasZdrot");
  return func_ptr(n, x, incx, y, incy, c, s);
}

void CUBLASWINAPI cublasSrotg(float *sa, float *sb, float *sc, float *ss) {
  using FuncPtr = void(CUBLASWINAPI *)(float *, float *, float *, float *);
  static auto func_ptr = LoadSymbol<FuncPtr>("mcblasSrotg");
  if (!func_ptr) LogFatalSymbolNotFound("mcblasSrotg");
  return func_ptr(sa, sb, sc, ss);
}

void CUBLASWINAPI cublasDrotg(double *sa, double *sb, double *sc, double *ss) {
  using FuncPtr = void(CUBLASWINAPI *)(double *, double *, double *, double *);
  static auto func_ptr = LoadSymbol<FuncPtr>("mcblasDrotg");
  if (!func_ptr) LogFatalSymbolNotFound("mcblasDrotg");
  return func_ptr(sa, sb, sc, ss);
}

void CUBLASWINAPI cublasCrotg(cuComplex *ca, cuComplex cb, float *sc,
                              cuComplex *cs) {
  using FuncPtr =
      void(CUBLASWINAPI *)(cuComplex *, cuComplex, float *, cuComplex *);
  static auto func_ptr = LoadSymbol<FuncPtr>("mcblasCrotg");
  if (!func_ptr) LogFatalSymbolNotFound("mcblasCrotg");
  return func_ptr(ca, cb, sc, cs);
}

void CUBLASWINAPI cublasZrotg(cuDoubleComplex *ca, cuDoubleComplex cb,
                              double *sc, cuDoubleComplex *cs) {
  using FuncPtr = void(CUBLASWINAPI *)(cuDoubleComplex *, cuDoubleComplex,
                                       double *, cuDoubleComplex *);
  static auto func_ptr = LoadSymbol<FuncPtr>("mcblasZrotg");
  if (!func_ptr) LogFatalSymbolNotFound("mcblasZrotg");
  return func_ptr(ca, cb, sc, cs);
}

void CUBLASWINAPI cublasSrotm(int n, float *x, int incx, float *y, int incy,
                              const float *sparam) {
  using FuncPtr =
      void(CUBLASWINAPI *)(int, float *, int, float *, int, const float *);
  static auto func_ptr = LoadSymbol<FuncPtr>("mcblasSrotm");
  if (!func_ptr) LogFatalSymbolNotFound("mcblasSrotm");
  return func_ptr(n, x, incx, y, incy, sparam);
}

void CUBLASWINAPI cublasDrotm(int n, double *x, int incx, double *y, int incy,
                              const double *sparam) {
  using FuncPtr =
      void(CUBLASWINAPI *)(int, double *, int, double *, int, const double *);
  static auto func_ptr = LoadSymbol<FuncPtr>("mcblasDrotm");
  if (!func_ptr) LogFatalSymbolNotFound("mcblasDrotm");
  return func_ptr(n, x, incx, y, incy, sparam);
}

void CUBLASWINAPI cublasSrotmg(float *sd1, float *sd2, float *sx1,
                               const float *sy1, float *sparam) {
  using FuncPtr =
      void(CUBLASWINAPI *)(float *, float *, float *, const float *, float *);
  static auto func_ptr = LoadSymbol<FuncPtr>("mcblasSrotmg");
  if (!func_ptr) LogFatalSymbolNotFound("mcblasSrotmg");
  return func_ptr(sd1, sd2, sx1, sy1, sparam);
}

void CUBLASWINAPI cublasDrotmg(double *sd1, double *sd2, double *sx1,
                               const double *sy1, double *sparam) {
  using FuncPtr = void(CUBLASWINAPI *)(double *, double *, double *,
                                       const double *, double *);
  static auto func_ptr = LoadSymbol<FuncPtr>("mcblasDrotmg");
  if (!func_ptr) LogFatalSymbolNotFound("mcblasDrotmg");
  return func_ptr(sd1, sd2, sx1, sy1, sparam);
}

void CUBLASWINAPI cublasSgemv(char trans, int m, int n, float alpha,
                              const float *A, int lda, const float *x, int incx,
                              float beta, float *y, int incy) {
  using FuncPtr =
      void(CUBLASWINAPI *)(char, int, int, float, const float *, int,
                           const float *, int, float, float *, int);
  static auto func_ptr = LoadSymbol<FuncPtr>("mcblasSgemv");
  if (!func_ptr) LogFatalSymbolNotFound("mcblasSgemv");
  return func_ptr(trans, m, n, alpha, A, lda, x, incx, beta, y, incy);
}

void CUBLASWINAPI cublasDgemv(char trans, int m, int n, double alpha,
                              const double *A, int lda, const double *x,
                              int incx, double beta, double *y, int incy) {
  using FuncPtr =
      void(CUBLASWINAPI *)(char, int, int, double, const double *, int,
                           const double *, int, double, double *, int);
  static auto func_ptr = LoadSymbol<FuncPtr>("mcblasDgemv");
  if (!func_ptr) LogFatalSymbolNotFound("mcblasDgemv");
  return func_ptr(trans, m, n, alpha, A, lda, x, incx, beta, y, incy);
}

void CUBLASWINAPI cublasCgemv(char trans, int m, int n, cuComplex alpha,
                              const cuComplex *A, int lda, const cuComplex *x,
                              int incx, cuComplex beta, cuComplex *y,
                              int incy) {
  using FuncPtr =
      void(CUBLASWINAPI *)(char, int, int, cuComplex, const cuComplex *, int,
                           const cuComplex *, int, cuComplex, cuComplex *, int);
  static auto func_ptr = LoadSymbol<FuncPtr>("mcblasCgemv");
  if (!func_ptr) LogFatalSymbolNotFound("mcblasCgemv");
  return func_ptr(trans, m, n, alpha, A, lda, x, incx, beta, y, incy);
}

void CUBLASWINAPI cublasZgemv(char trans, int m, int n, cuDoubleComplex alpha,
                              const cuDoubleComplex *A, int lda,
                              const cuDoubleComplex *x, int incx,
                              cuDoubleComplex beta, cuDoubleComplex *y,
                              int incy) {
  using FuncPtr = void(CUBLASWINAPI *)(
      char, int, int, cuDoubleComplex, const cuDoubleComplex *, int,
      const cuDoubleComplex *, int, cuDoubleComplex, cuDoubleComplex *, int);
  static auto func_ptr = LoadSymbol<FuncPtr>("mcblasZgemv");
  if (!func_ptr) LogFatalSymbolNotFound("mcblasZgemv");
  return func_ptr(trans, m, n, alpha, A, lda, x, incx, beta, y, incy);
}

void CUBLASWINAPI cublasSgbmv(char trans, int m, int n, int kl, int ku,
                              float alpha, const float *A, int lda,
                              const float *x, int incx, float beta, float *y,
                              int incy) {
  using FuncPtr =
      void(CUBLASWINAPI *)(char, int, int, int, int, float, const float *, int,
                           const float *, int, float, float *, int);
  static auto func_ptr = LoadSymbol<FuncPtr>("mcblasSgbmv");
  if (!func_ptr) LogFatalSymbolNotFound("mcblasSgbmv");
  return func_ptr(trans, m, n, kl, ku, alpha, A, lda, x, incx, beta, y, incy);
}

void CUBLASWINAPI cublasDgbmv(char trans, int m, int n, int kl, int ku,
                              double alpha, const double *A, int lda,
                              const double *x, int incx, double beta, double *y,
                              int incy) {
  using FuncPtr =
      void(CUBLASWINAPI *)(char, int, int, int, int, double, const double *,
                           int, const double *, int, double, double *, int);
  static auto func_ptr = LoadSymbol<FuncPtr>("mcblasDgbmv");
  if (!func_ptr) LogFatalSymbolNotFound("mcblasDgbmv");
  return func_ptr(trans, m, n, kl, ku, alpha, A, lda, x, incx, beta, y, incy);
}

void CUBLASWINAPI cublasCgbmv(char trans, int m, int n, int kl, int ku,
                              cuComplex alpha, const cuComplex *A, int lda,
                              const cuComplex *x, int incx, cuComplex beta,
                              cuComplex *y, int incy) {
  using FuncPtr = void(CUBLASWINAPI *)(
      char, int, int, int, int, cuComplex, const cuComplex *, int,
      const cuComplex *, int, cuComplex, cuComplex *, int);
  static auto func_ptr = LoadSymbol<FuncPtr>("mcblasCgbmv");
  if (!func_ptr) LogFatalSymbolNotFound("mcblasCgbmv");
  return func_ptr(trans, m, n, kl, ku, alpha, A, lda, x, incx, beta, y, incy);
}

void CUBLASWINAPI cublasZgbmv(char trans, int m, int n, int kl, int ku,
                              cuDoubleComplex alpha, const cuDoubleComplex *A,
                              int lda, const cuDoubleComplex *x, int incx,
                              cuDoubleComplex beta, cuDoubleComplex *y,
                              int incy) {
  using FuncPtr = void(CUBLASWINAPI *)(
      char, int, int, int, int, cuDoubleComplex, const cuDoubleComplex *, int,
      const cuDoubleComplex *, int, cuDoubleComplex, cuDoubleComplex *, int);
  static auto func_ptr = LoadSymbol<FuncPtr>("mcblasZgbmv");
  if (!func_ptr) LogFatalSymbolNotFound("mcblasZgbmv");
  return func_ptr(trans, m, n, kl, ku, alpha, A, lda, x, incx, beta, y, incy);
}

void CUBLASWINAPI cublasStrmv(char uplo, char trans, char diag, int n,
                              const float *A, int lda, float *x, int incx) {
  using FuncPtr = void(CUBLASWINAPI *)(char, char, char, int, const float *,
                                       int, float *, int);
  static auto func_ptr = LoadSymbol<FuncPtr>("mcblasStrmv");
  if (!func_ptr) LogFatalSymbolNotFound("mcblasStrmv");
  return func_ptr(uplo, trans, diag, n, A, lda, x, incx);
}

void CUBLASWINAPI cublasDtrmv(char uplo, char trans, char diag, int n,
                              const double *A, int lda, double *x, int incx) {
  using FuncPtr = void(CUBLASWINAPI *)(char, char, char, int, const double *,
                                       int, double *, int);
  static auto func_ptr = LoadSymbol<FuncPtr>("mcblasDtrmv");
  if (!func_ptr) LogFatalSymbolNotFound("mcblasDtrmv");
  return func_ptr(uplo, trans, diag, n, A, lda, x, incx);
}

void CUBLASWINAPI cublasCtrmv(char uplo, char trans, char diag, int n,
                              const cuComplex *A, int lda, cuComplex *x,
                              int incx) {
  using FuncPtr = void(CUBLASWINAPI *)(char, char, char, int, const cuComplex *,
                                       int, cuComplex *, int);
  static auto func_ptr = LoadSymbol<FuncPtr>("mcblasCtrmv");
  if (!func_ptr) LogFatalSymbolNotFound("mcblasCtrmv");
  return func_ptr(uplo, trans, diag, n, A, lda, x, incx);
}

void CUBLASWINAPI cublasZtrmv(char uplo, char trans, char diag, int n,
                              const cuDoubleComplex *A, int lda,
                              cuDoubleComplex *x, int incx) {
  using FuncPtr =
      void(CUBLASWINAPI *)(char, char, char, int, const cuDoubleComplex *, int,
                           cuDoubleComplex *, int);
  static auto func_ptr = LoadSymbol<FuncPtr>("mcblasZtrmv");
  if (!func_ptr) LogFatalSymbolNotFound("mcblasZtrmv");
  return func_ptr(uplo, trans, diag, n, A, lda, x, incx);
}

void CUBLASWINAPI cublasStbmv(char uplo, char trans, char diag, int n, int k,
                              const float *A, int lda, float *x, int incx) {
  using FuncPtr = void(CUBLASWINAPI *)(char, char, char, int, int,
                                       const float *, int, float *, int);
  static auto func_ptr = LoadSymbol<FuncPtr>("mcblasStbmv");
  if (!func_ptr) LogFatalSymbolNotFound("mcblasStbmv");
  return func_ptr(uplo, trans, diag, n, k, A, lda, x, incx);
}

void CUBLASWINAPI cublasDtbmv(char uplo, char trans, char diag, int n, int k,
                              const double *A, int lda, double *x, int incx) {
  using FuncPtr = void(CUBLASWINAPI *)(char, char, char, int, int,
                                       const double *, int, double *, int);
  static auto func_ptr = LoadSymbol<FuncPtr>("mcblasDtbmv");
  if (!func_ptr) LogFatalSymbolNotFound("mcblasDtbmv");
  return func_ptr(uplo, trans, diag, n, k, A, lda, x, incx);
}

void CUBLASWINAPI cublasCtbmv(char uplo, char trans, char diag, int n, int k,
                              const cuComplex *A, int lda, cuComplex *x,
                              int incx) {
  using FuncPtr = void(CUBLASWINAPI *)(
      char, char, char, int, int, const cuComplex *, int, cuComplex *, int);
  static auto func_ptr = LoadSymbol<FuncPtr>("mcblasCtbmv");
  if (!func_ptr) LogFatalSymbolNotFound("mcblasCtbmv");
  return func_ptr(uplo, trans, diag, n, k, A, lda, x, incx);
}

void CUBLASWINAPI cublasZtbmv(char uplo, char trans, char diag, int n, int k,
                              const cuDoubleComplex *A, int lda,
                              cuDoubleComplex *x, int incx) {
  using FuncPtr =
      void(CUBLASWINAPI *)(char, char, char, int, int, const cuDoubleComplex *,
                           int, cuDoubleComplex *, int);
  static auto func_ptr = LoadSymbol<FuncPtr>("mcblasZtbmv");
  if (!func_ptr) LogFatalSymbolNotFound("mcblasZtbmv");
  return func_ptr(uplo, trans, diag, n, k, A, lda, x, incx);
}

void CUBLASWINAPI cublasStpmv(char uplo, char trans, char diag, int n,
                              const float *AP, float *x, int incx) {
  using FuncPtr =
      void(CUBLASWINAPI *)(char, char, char, int, const float *, float *, int);
  static auto func_ptr = LoadSymbol<FuncPtr>("mcblasStpmv");
  if (!func_ptr) LogFatalSymbolNotFound("mcblasStpmv");
  return func_ptr(uplo, trans, diag, n, AP, x, incx);
}

void CUBLASWINAPI cublasDtpmv(char uplo, char trans, char diag, int n,
                              const double *AP, double *x, int incx) {
  using FuncPtr = void(CUBLASWINAPI *)(char, char, char, int, const double *,
                                       double *, int);
  static auto func_ptr = LoadSymbol<FuncPtr>("mcblasDtpmv");
  if (!func_ptr) LogFatalSymbolNotFound("mcblasDtpmv");
  return func_ptr(uplo, trans, diag, n, AP, x, incx);
}

void CUBLASWINAPI cublasCtpmv(char uplo, char trans, char diag, int n,
                              const cuComplex *AP, cuComplex *x, int incx) {
  using FuncPtr = void(CUBLASWINAPI *)(char, char, char, int, const cuComplex *,
                                       cuComplex *, int);
  static auto func_ptr = LoadSymbol<FuncPtr>("mcblasCtpmv");
  if (!func_ptr) LogFatalSymbolNotFound("mcblasCtpmv");
  return func_ptr(uplo, trans, diag, n, AP, x, incx);
}

void CUBLASWINAPI cublasZtpmv(char uplo, char trans, char diag, int n,
                              const cuDoubleComplex *AP, cuDoubleComplex *x,
                              int incx) {
  using FuncPtr = void(CUBLASWINAPI *)(
      char, char, char, int, const cuDoubleComplex *, cuDoubleComplex *, int);
  static auto func_ptr = LoadSymbol<FuncPtr>("mcblasZtpmv");
  if (!func_ptr) LogFatalSymbolNotFound("mcblasZtpmv");
  return func_ptr(uplo, trans, diag, n, AP, x, incx);
}

void CUBLASWINAPI cublasStrsv(char uplo, char trans, char diag, int n,
                              const float *A, int lda, float *x, int incx) {
  using FuncPtr = void(CUBLASWINAPI *)(char, char, char, int, const float *,
                                       int, float *, int);
  static auto func_ptr = LoadSymbol<FuncPtr>("mcblasStrsv");
  if (!func_ptr) LogFatalSymbolNotFound("mcblasStrsv");
  return func_ptr(uplo, trans, diag, n, A, lda, x, incx);
}

void CUBLASWINAPI cublasDtrsv(char uplo, char trans, char diag, int n,
                              const double *A, int lda, double *x, int incx) {
  using FuncPtr = void(CUBLASWINAPI *)(char, char, char, int, const double *,
                                       int, double *, int);
  static auto func_ptr = LoadSymbol<FuncPtr>("mcblasDtrsv");
  if (!func_ptr) LogFatalSymbolNotFound("mcblasDtrsv");
  return func_ptr(uplo, trans, diag, n, A, lda, x, incx);
}

void CUBLASWINAPI cublasCtrsv(char uplo, char trans, char diag, int n,
                              const cuComplex *A, int lda, cuComplex *x,
                              int incx) {
  using FuncPtr = void(CUBLASWINAPI *)(char, char, char, int, const cuComplex *,
                                       int, cuComplex *, int);
  static auto func_ptr = LoadSymbol<FuncPtr>("mcblasCtrsv");
  if (!func_ptr) LogFatalSymbolNotFound("mcblasCtrsv");
  return func_ptr(uplo, trans, diag, n, A, lda, x, incx);
}

void CUBLASWINAPI cublasZtrsv(char uplo, char trans, char diag, int n,
                              const cuDoubleComplex *A, int lda,
                              cuDoubleComplex *x, int incx) {
  using FuncPtr =
      void(CUBLASWINAPI *)(char, char, char, int, const cuDoubleComplex *, int,
                           cuDoubleComplex *, int);
  static auto func_ptr = LoadSymbol<FuncPtr>("mcblasZtrsv");
  if (!func_ptr) LogFatalSymbolNotFound("mcblasZtrsv");
  return func_ptr(uplo, trans, diag, n, A, lda, x, incx);
}

void CUBLASWINAPI cublasStpsv(char uplo, char trans, char diag, int n,
                              const float *AP, float *x, int incx) {
  using FuncPtr =
      void(CUBLASWINAPI *)(char, char, char, int, const float *, float *, int);
  static auto func_ptr = LoadSymbol<FuncPtr>("mcblasStpsv");
  if (!func_ptr) LogFatalSymbolNotFound("mcblasStpsv");
  return func_ptr(uplo, trans, diag, n, AP, x, incx);
}

void CUBLASWINAPI cublasDtpsv(char uplo, char trans, char diag, int n,
                              const double *AP, double *x, int incx) {
  using FuncPtr = void(CUBLASWINAPI *)(char, char, char, int, const double *,
                                       double *, int);
  static auto func_ptr = LoadSymbol<FuncPtr>("mcblasDtpsv");
  if (!func_ptr) LogFatalSymbolNotFound("mcblasDtpsv");
  return func_ptr(uplo, trans, diag, n, AP, x, incx);
}

void CUBLASWINAPI cublasCtpsv(char uplo, char trans, char diag, int n,
                              const cuComplex *AP, cuComplex *x, int incx) {
  using FuncPtr = void(CUBLASWINAPI *)(char, char, char, int, const cuComplex *,
                                       cuComplex *, int);
  static auto func_ptr = LoadSymbol<FuncPtr>("mcblasCtpsv");
  if (!func_ptr) LogFatalSymbolNotFound("mcblasCtpsv");
  return func_ptr(uplo, trans, diag, n, AP, x, incx);
}

void CUBLASWINAPI cublasZtpsv(char uplo, char trans, char diag, int n,
                              const cuDoubleComplex *AP, cuDoubleComplex *x,
                              int incx) {
  using FuncPtr = void(CUBLASWINAPI *)(
      char, char, char, int, const cuDoubleComplex *, cuDoubleComplex *, int);
  static auto func_ptr = LoadSymbol<FuncPtr>("mcblasZtpsv");
  if (!func_ptr) LogFatalSymbolNotFound("mcblasZtpsv");
  return func_ptr(uplo, trans, diag, n, AP, x, incx);
}

void CUBLASWINAPI cublasStbsv(char uplo, char trans, char diag, int n, int k,
                              const float *A, int lda, float *x, int incx) {
  using FuncPtr = void(CUBLASWINAPI *)(char, char, char, int, int,
                                       const float *, int, float *, int);
  static auto func_ptr = LoadSymbol<FuncPtr>("mcblasStbsv");
  if (!func_ptr) LogFatalSymbolNotFound("mcblasStbsv");
  return func_ptr(uplo, trans, diag, n, k, A, lda, x, incx);
}

void CUBLASWINAPI cublasDtbsv(char uplo, char trans, char diag, int n, int k,
                              const double *A, int lda, double *x, int incx) {
  using FuncPtr = void(CUBLASWINAPI *)(char, char, char, int, int,
                                       const double *, int, double *, int);
  static auto func_ptr = LoadSymbol<FuncPtr>("mcblasDtbsv");
  if (!func_ptr) LogFatalSymbolNotFound("mcblasDtbsv");
  return func_ptr(uplo, trans, diag, n, k, A, lda, x, incx);
}

void CUBLASWINAPI cublasCtbsv(char uplo, char trans, char diag, int n, int k,
                              const cuComplex *A, int lda, cuComplex *x,
                              int incx) {
  using FuncPtr = void(CUBLASWINAPI *)(
      char, char, char, int, int, const cuComplex *, int, cuComplex *, int);
  static auto func_ptr = LoadSymbol<FuncPtr>("mcblasCtbsv");
  if (!func_ptr) LogFatalSymbolNotFound("mcblasCtbsv");
  return func_ptr(uplo, trans, diag, n, k, A, lda, x, incx);
}

void CUBLASWINAPI cublasZtbsv(char uplo, char trans, char diag, int n, int k,
                              const cuDoubleComplex *A, int lda,
                              cuDoubleComplex *x, int incx) {
  using FuncPtr =
      void(CUBLASWINAPI *)(char, char, char, int, int, const cuDoubleComplex *,
                           int, cuDoubleComplex *, int);
  static auto func_ptr = LoadSymbol<FuncPtr>("mcblasZtbsv");
  if (!func_ptr) LogFatalSymbolNotFound("mcblasZtbsv");
  return func_ptr(uplo, trans, diag, n, k, A, lda, x, incx);
}

void CUBLASWINAPI cublasSsymv(char uplo, int n, float alpha, const float *A,
                              int lda, const float *x, int incx, float beta,
                              float *y, int incy) {
  using FuncPtr = void(CUBLASWINAPI *)(char, int, float, const float *, int,
                                       const float *, int, float, float *, int);
  static auto func_ptr = LoadSymbol<FuncPtr>("mcblasSsymv");
  if (!func_ptr) LogFatalSymbolNotFound("mcblasSsymv");
  return func_ptr(uplo, n, alpha, A, lda, x, incx, beta, y, incy);
}

void CUBLASWINAPI cublasDsymv(char uplo, int n, double alpha, const double *A,
                              int lda, const double *x, int incx, double beta,
                              double *y, int incy) {
  using FuncPtr =
      void(CUBLASWINAPI *)(char, int, double, const double *, int,
                           const double *, int, double, double *, int);
  static auto func_ptr = LoadSymbol<FuncPtr>("mcblasDsymv");
  if (!func_ptr) LogFatalSymbolNotFound("mcblasDsymv");
  return func_ptr(uplo, n, alpha, A, lda, x, incx, beta, y, incy);
}

void CUBLASWINAPI cublasChemv(char uplo, int n, cuComplex alpha,
                              const cuComplex *A, int lda, const cuComplex *x,
                              int incx, cuComplex beta, cuComplex *y,
                              int incy) {
  using FuncPtr =
      void(CUBLASWINAPI *)(char, int, cuComplex, const cuComplex *, int,
                           const cuComplex *, int, cuComplex, cuComplex *, int);
  static auto func_ptr = LoadSymbol<FuncPtr>("mcblasChemv");
  if (!func_ptr) LogFatalSymbolNotFound("mcblasChemv");
  return func_ptr(uplo, n, alpha, A, lda, x, incx, beta, y, incy);
}

void CUBLASWINAPI cublasZhemv(char uplo, int n, cuDoubleComplex alpha,
                              const cuDoubleComplex *A, int lda,
                              const cuDoubleComplex *x, int incx,
                              cuDoubleComplex beta, cuDoubleComplex *y,
                              int incy) {
  using FuncPtr = void(CUBLASWINAPI *)(
      char, int, cuDoubleComplex, const cuDoubleComplex *, int,
      const cuDoubleComplex *, int, cuDoubleComplex, cuDoubleComplex *, int);
  static auto func_ptr = LoadSymbol<FuncPtr>("mcblasZhemv");
  if (!func_ptr) LogFatalSymbolNotFound("mcblasZhemv");
  return func_ptr(uplo, n, alpha, A, lda, x, incx, beta, y, incy);
}

void CUBLASWINAPI cublasSsbmv(char uplo, int n, int k, float alpha,
                              const float *A, int lda, const float *x, int incx,
                              float beta, float *y, int incy) {
  using FuncPtr =
      void(CUBLASWINAPI *)(char, int, int, float, const float *, int,
                           const float *, int, float, float *, int);
  static auto func_ptr = LoadSymbol<FuncPtr>("mcblasSsbmv");
  if (!func_ptr) LogFatalSymbolNotFound("mcblasSsbmv");
  return func_ptr(uplo, n, k, alpha, A, lda, x, incx, beta, y, incy);
}

void CUBLASWINAPI cublasDsbmv(char uplo, int n, int k, double alpha,
                              const double *A, int lda, const double *x,
                              int incx, double beta, double *y, int incy) {
  using FuncPtr =
      void(CUBLASWINAPI *)(char, int, int, double, const double *, int,
                           const double *, int, double, double *, int);
  static auto func_ptr = LoadSymbol<FuncPtr>("mcblasDsbmv");
  if (!func_ptr) LogFatalSymbolNotFound("mcblasDsbmv");
  return func_ptr(uplo, n, k, alpha, A, lda, x, incx, beta, y, incy);
}

void CUBLASWINAPI cublasChbmv(char uplo, int n, int k, cuComplex alpha,
                              const cuComplex *A, int lda, const cuComplex *x,
                              int incx, cuComplex beta, cuComplex *y,
                              int incy) {
  using FuncPtr =
      void(CUBLASWINAPI *)(char, int, int, cuComplex, const cuComplex *, int,
                           const cuComplex *, int, cuComplex, cuComplex *, int);
  static auto func_ptr = LoadSymbol<FuncPtr>("mcblasChbmv");
  if (!func_ptr) LogFatalSymbolNotFound("mcblasChbmv");
  return func_ptr(uplo, n, k, alpha, A, lda, x, incx, beta, y, incy);
}

void CUBLASWINAPI cublasZhbmv(char uplo, int n, int k, cuDoubleComplex alpha,
                              const cuDoubleComplex *A, int lda,
                              const cuDoubleComplex *x, int incx,
                              cuDoubleComplex beta, cuDoubleComplex *y,
                              int incy) {
  using FuncPtr = void(CUBLASWINAPI *)(
      char, int, int, cuDoubleComplex, const cuDoubleComplex *, int,
      const cuDoubleComplex *, int, cuDoubleComplex, cuDoubleComplex *, int);
  static auto func_ptr = LoadSymbol<FuncPtr>("mcblasZhbmv");
  if (!func_ptr) LogFatalSymbolNotFound("mcblasZhbmv");
  return func_ptr(uplo, n, k, alpha, A, lda, x, incx, beta, y, incy);
}

void CUBLASWINAPI cublasSspmv(char uplo, int n, float alpha, const float *AP,
                              const float *x, int incx, float beta, float *y,
                              int incy) {
  using FuncPtr = void(CUBLASWINAPI *)(char, int, float, const float *,
                                       const float *, int, float, float *, int);
  static auto func_ptr = LoadSymbol<FuncPtr>("mcblasSspmv");
  if (!func_ptr) LogFatalSymbolNotFound("mcblasSspmv");
  return func_ptr(uplo, n, alpha, AP, x, incx, beta, y, incy);
}

void CUBLASWINAPI cublasDspmv(char uplo, int n, double alpha, const double *AP,
                              const double *x, int incx, double beta, double *y,
                              int incy) {
  using FuncPtr =
      void(CUBLASWINAPI *)(char, int, double, const double *, const double *,
                           int, double, double *, int);
  static auto func_ptr = LoadSymbol<FuncPtr>("mcblasDspmv");
  if (!func_ptr) LogFatalSymbolNotFound("mcblasDspmv");
  return func_ptr(uplo, n, alpha, AP, x, incx, beta, y, incy);
}

void CUBLASWINAPI cublasChpmv(char uplo, int n, cuComplex alpha,
                              const cuComplex *AP, const cuComplex *x, int incx,
                              cuComplex beta, cuComplex *y, int incy) {
  using FuncPtr =
      void(CUBLASWINAPI *)(char, int, cuComplex, const cuComplex *,
                           const cuComplex *, int, cuComplex, cuComplex *, int);
  static auto func_ptr = LoadSymbol<FuncPtr>("mcblasChpmv");
  if (!func_ptr) LogFatalSymbolNotFound("mcblasChpmv");
  return func_ptr(uplo, n, alpha, AP, x, incx, beta, y, incy);
}

void CUBLASWINAPI cublasZhpmv(char uplo, int n, cuDoubleComplex alpha,
                              const cuDoubleComplex *AP,
                              const cuDoubleComplex *x, int incx,
                              cuDoubleComplex beta, cuDoubleComplex *y,
                              int incy) {
  using FuncPtr = void(CUBLASWINAPI *)(
      char, int, cuDoubleComplex, const cuDoubleComplex *,
      const cuDoubleComplex *, int, cuDoubleComplex, cuDoubleComplex *, int);
  static auto func_ptr = LoadSymbol<FuncPtr>("mcblasZhpmv");
  if (!func_ptr) LogFatalSymbolNotFound("mcblasZhpmv");
  return func_ptr(uplo, n, alpha, AP, x, incx, beta, y, incy);
}

void CUBLASWINAPI cublasSger(int m, int n, float alpha, const float *x,
                             int incx, const float *y, int incy, float *A,
                             int lda) {
  using FuncPtr = void(CUBLASWINAPI *)(int, int, float, const float *, int,
                                       const float *, int, float *, int);
  static auto func_ptr = LoadSymbol<FuncPtr>("mcblasSger");
  if (!func_ptr) LogFatalSymbolNotFound("mcblasSger");
  return func_ptr(m, n, alpha, x, incx, y, incy, A, lda);
}

void CUBLASWINAPI cublasDger(int m, int n, double alpha, const double *x,
                             int incx, const double *y, int incy, double *A,
                             int lda) {
  using FuncPtr = void(CUBLASWINAPI *)(int, int, double, const double *, int,
                                       const double *, int, double *, int);
  static auto func_ptr = LoadSymbol<FuncPtr>("mcblasDger");
  if (!func_ptr) LogFatalSymbolNotFound("mcblasDger");
  return func_ptr(m, n, alpha, x, incx, y, incy, A, lda);
}

void CUBLASWINAPI cublasCgeru(int m, int n, cuComplex alpha, const cuComplex *x,
                              int incx, const cuComplex *y, int incy,
                              cuComplex *A, int lda) {
  using FuncPtr =
      void(CUBLASWINAPI *)(int, int, cuComplex, const cuComplex *, int,
                           const cuComplex *, int, cuComplex *, int);
  static auto func_ptr = LoadSymbol<FuncPtr>("mcblasCgeru");
  if (!func_ptr) LogFatalSymbolNotFound("mcblasCgeru");
  return func_ptr(m, n, alpha, x, incx, y, incy, A, lda);
}

void CUBLASWINAPI cublasCgerc(int m, int n, cuComplex alpha, const cuComplex *x,
                              int incx, const cuComplex *y, int incy,
                              cuComplex *A, int lda) {
  using FuncPtr =
      void(CUBLASWINAPI *)(int, int, cuComplex, const cuComplex *, int,
                           const cuComplex *, int, cuComplex *, int);
  static auto func_ptr = LoadSymbol<FuncPtr>("mcblasCgerc");
  if (!func_ptr) LogFatalSymbolNotFound("mcblasCgerc");
  return func_ptr(m, n, alpha, x, incx, y, incy, A, lda);
}

void CUBLASWINAPI cublasZgeru(int m, int n, cuDoubleComplex alpha,
                              const cuDoubleComplex *x, int incx,
                              const cuDoubleComplex *y, int incy,
                              cuDoubleComplex *A, int lda) {
  using FuncPtr = void(CUBLASWINAPI *)(
      int, int, cuDoubleComplex, const cuDoubleComplex *, int,
      const cuDoubleComplex *, int, cuDoubleComplex *, int);
  static auto func_ptr = LoadSymbol<FuncPtr>("mcblasZgeru");
  if (!func_ptr) LogFatalSymbolNotFound("mcblasZgeru");
  return func_ptr(m, n, alpha, x, incx, y, incy, A, lda);
}

void CUBLASWINAPI cublasZgerc(int m, int n, cuDoubleComplex alpha,
                              const cuDoubleComplex *x, int incx,
                              const cuDoubleComplex *y, int incy,
                              cuDoubleComplex *A, int lda) {
  using FuncPtr = void(CUBLASWINAPI *)(
      int, int, cuDoubleComplex, const cuDoubleComplex *, int,
      const cuDoubleComplex *, int, cuDoubleComplex *, int);
  static auto func_ptr = LoadSymbol<FuncPtr>("mcblasZgerc");
  if (!func_ptr) LogFatalSymbolNotFound("mcblasZgerc");
  return func_ptr(m, n, alpha, x, incx, y, incy, A, lda);
}

void CUBLASWINAPI cublasSsyr(char uplo, int n, float alpha, const float *x,
                             int incx, float *A, int lda) {
  using FuncPtr =
      void(CUBLASWINAPI *)(char, int, float, const float *, int, float *, int);
  static auto func_ptr = LoadSymbol<FuncPtr>("mcblasSsyr");
  if (!func_ptr) LogFatalSymbolNotFound("mcblasSsyr");
  return func_ptr(uplo, n, alpha, x, incx, A, lda);
}

void CUBLASWINAPI cublasDsyr(char uplo, int n, double alpha, const double *x,
                             int incx, double *A, int lda) {
  using FuncPtr = void(CUBLASWINAPI *)(char, int, double, const double *, int,
                                       double *, int);
  static auto func_ptr = LoadSymbol<FuncPtr>("mcblasDsyr");
  if (!func_ptr) LogFatalSymbolNotFound("mcblasDsyr");
  return func_ptr(uplo, n, alpha, x, incx, A, lda);
}

void CUBLASWINAPI cublasCher(char uplo, int n, float alpha, const cuComplex *x,
                             int incx, cuComplex *A, int lda) {
  using FuncPtr = void(CUBLASWINAPI *)(char, int, float, const cuComplex *, int,
                                       cuComplex *, int);
  static auto func_ptr = LoadSymbol<FuncPtr>("mcblasCher");
  if (!func_ptr) LogFatalSymbolNotFound("mcblasCher");
  return func_ptr(uplo, n, alpha, x, incx, A, lda);
}

void CUBLASWINAPI cublasZher(char uplo, int n, double alpha,
                             const cuDoubleComplex *x, int incx,
                             cuDoubleComplex *A, int lda) {
  using FuncPtr = void(CUBLASWINAPI *)(
      char, int, double, const cuDoubleComplex *, int, cuDoubleComplex *, int);
  static auto func_ptr = LoadSymbol<FuncPtr>("mcblasZher");
  if (!func_ptr) LogFatalSymbolNotFound("mcblasZher");
  return func_ptr(uplo, n, alpha, x, incx, A, lda);
}

void CUBLASWINAPI cublasSspr(char uplo, int n, float alpha, const float *x,
                             int incx, float *AP) {
  using FuncPtr =
      void(CUBLASWINAPI *)(char, int, float, const float *, int, float *);
  static auto func_ptr = LoadSymbol<FuncPtr>("mcblasSspr");
  if (!func_ptr) LogFatalSymbolNotFound("mcblasSspr");
  return func_ptr(uplo, n, alpha, x, incx, AP);
}

void CUBLASWINAPI cublasDspr(char uplo, int n, double alpha, const double *x,
                             int incx, double *AP) {
  using FuncPtr =
      void(CUBLASWINAPI *)(char, int, double, const double *, int, double *);
  static auto func_ptr = LoadSymbol<FuncPtr>("mcblasDspr");
  if (!func_ptr) LogFatalSymbolNotFound("mcblasDspr");
  return func_ptr(uplo, n, alpha, x, incx, AP);
}

void CUBLASWINAPI cublasChpr(char uplo, int n, float alpha, const cuComplex *x,
                             int incx, cuComplex *AP) {
  using FuncPtr = void(CUBLASWINAPI *)(char, int, float, const cuComplex *, int,
                                       cuComplex *);
  static auto func_ptr = LoadSymbol<FuncPtr>("mcblasChpr");
  if (!func_ptr) LogFatalSymbolNotFound("mcblasChpr");
  return func_ptr(uplo, n, alpha, x, incx, AP);
}

void CUBLASWINAPI cublasZhpr(char uplo, int n, double alpha,
                             const cuDoubleComplex *x, int incx,
                             cuDoubleComplex *AP) {
  using FuncPtr = void(CUBLASWINAPI *)(
      char, int, double, const cuDoubleComplex *, int, cuDoubleComplex *);
  static auto func_ptr = LoadSymbol<FuncPtr>("mcblasZhpr");
  if (!func_ptr) LogFatalSymbolNotFound("mcblasZhpr");
  return func_ptr(uplo, n, alpha, x, incx, AP);
}

void CUBLASWINAPI cublasSsyr2(char uplo, int n, float alpha, const float *x,
                              int incx, const float *y, int incy, float *A,
                              int lda) {
  using FuncPtr = void(CUBLASWINAPI *)(char, int, float, const float *, int,
                                       const float *, int, float *, int);
  static auto func_ptr = LoadSymbol<FuncPtr>("mcblasSsyr2");
  if (!func_ptr) LogFatalSymbolNotFound("mcblasSsyr2");
  return func_ptr(uplo, n, alpha, x, incx, y, incy, A, lda);
}

void CUBLASWINAPI cublasDsyr2(char uplo, int n, double alpha, const double *x,
                              int incx, const double *y, int incy, double *A,
                              int lda) {
  using FuncPtr = void(CUBLASWINAPI *)(char, int, double, const double *, int,
                                       const double *, int, double *, int);
  static auto func_ptr = LoadSymbol<FuncPtr>("mcblasDsyr2");
  if (!func_ptr) LogFatalSymbolNotFound("mcblasDsyr2");
  return func_ptr(uplo, n, alpha, x, incx, y, incy, A, lda);
}

void CUBLASWINAPI cublasCher2(char uplo, int n, cuComplex alpha,
                              const cuComplex *x, int incx, const cuComplex *y,
                              int incy, cuComplex *A, int lda) {
  using FuncPtr =
      void(CUBLASWINAPI *)(char, int, cuComplex, const cuComplex *, int,
                           const cuComplex *, int, cuComplex *, int);
  static auto func_ptr = LoadSymbol<FuncPtr>("mcblasCher2");
  if (!func_ptr) LogFatalSymbolNotFound("mcblasCher2");
  return func_ptr(uplo, n, alpha, x, incx, y, incy, A, lda);
}

void CUBLASWINAPI cublasZher2(char uplo, int n, cuDoubleComplex alpha,
                              const cuDoubleComplex *x, int incx,
                              const cuDoubleComplex *y, int incy,
                              cuDoubleComplex *A, int lda) {
  using FuncPtr = void(CUBLASWINAPI *)(
      char, int, cuDoubleComplex, const cuDoubleComplex *, int,
      const cuDoubleComplex *, int, cuDoubleComplex *, int);
  static auto func_ptr = LoadSymbol<FuncPtr>("mcblasZher2");
  if (!func_ptr) LogFatalSymbolNotFound("mcblasZher2");
  return func_ptr(uplo, n, alpha, x, incx, y, incy, A, lda);
}

void CUBLASWINAPI cublasSspr2(char uplo, int n, float alpha, const float *x,
                              int incx, const float *y, int incy, float *AP) {
  using FuncPtr = void(CUBLASWINAPI *)(char, int, float, const float *, int,
                                       const float *, int, float *);
  static auto func_ptr = LoadSymbol<FuncPtr>("mcblasSspr2");
  if (!func_ptr) LogFatalSymbolNotFound("mcblasSspr2");
  return func_ptr(uplo, n, alpha, x, incx, y, incy, AP);
}

void CUBLASWINAPI cublasDspr2(char uplo, int n, double alpha, const double *x,
                              int incx, const double *y, int incy, double *AP) {
  using FuncPtr = void(CUBLASWINAPI *)(char, int, double, const double *, int,
                                       const double *, int, double *);
  static auto func_ptr = LoadSymbol<FuncPtr>("mcblasDspr2");
  if (!func_ptr) LogFatalSymbolNotFound("mcblasDspr2");
  return func_ptr(uplo, n, alpha, x, incx, y, incy, AP);
}

void CUBLASWINAPI cublasChpr2(char uplo, int n, cuComplex alpha,
                              const cuComplex *x, int incx, const cuComplex *y,
                              int incy, cuComplex *AP) {
  using FuncPtr =
      void(CUBLASWINAPI *)(char, int, cuComplex, const cuComplex *, int,
                           const cuComplex *, int, cuComplex *);
  static auto func_ptr = LoadSymbol<FuncPtr>("mcblasChpr2");
  if (!func_ptr) LogFatalSymbolNotFound("mcblasChpr2");
  return func_ptr(uplo, n, alpha, x, incx, y, incy, AP);
}

void CUBLASWINAPI cublasZhpr2(char uplo, int n, cuDoubleComplex alpha,
                              const cuDoubleComplex *x, int incx,
                              const cuDoubleComplex *y, int incy,
                              cuDoubleComplex *AP) {
  using FuncPtr = void(CUBLASWINAPI *)(
      char, int, cuDoubleComplex, const cuDoubleComplex *, int,
      const cuDoubleComplex *, int, cuDoubleComplex *);
  static auto func_ptr = LoadSymbol<FuncPtr>("mcblasZhpr2");
  if (!func_ptr) LogFatalSymbolNotFound("mcblasZhpr2");
  return func_ptr(uplo, n, alpha, x, incx, y, incy, AP);
}

void CUBLASWINAPI cublasSgemm(char transa, char transb, int m, int n, int k,
                              float alpha, const float *A, int lda,
                              const float *B, int ldb, float beta, float *C,
                              int ldc) {
  using FuncPtr =
      void(CUBLASWINAPI *)(char, char, int, int, int, float, const float *, int,
                           const float *, int, float, float *, int);
  static auto func_ptr = LoadSymbol<FuncPtr>("mcblasSgemm");
  if (!func_ptr) LogFatalSymbolNotFound("mcblasSgemm");
  return func_ptr(transa, transb, m, n, k, alpha, A, lda, B, ldb, beta, C, ldc);
}

void CUBLASWINAPI cublasDgemm(char transa, char transb, int m, int n, int k,
                              double alpha, const double *A, int lda,
                              const double *B, int ldb, double beta, double *C,
                              int ldc) {
  using FuncPtr =
      void(CUBLASWINAPI *)(char, char, int, int, int, double, const double *,
                           int, const double *, int, double, double *, int);
  static auto func_ptr = LoadSymbol<FuncPtr>("mcblasDgemm");
  if (!func_ptr) LogFatalSymbolNotFound("mcblasDgemm");
  return func_ptr(transa, transb, m, n, k, alpha, A, lda, B, ldb, beta, C, ldc);
}

void CUBLASWINAPI cublasCgemm(char transa, char transb, int m, int n, int k,
                              cuComplex alpha, const cuComplex *A, int lda,
                              const cuComplex *B, int ldb, cuComplex beta,
                              cuComplex *C, int ldc) {
  using FuncPtr = void(CUBLASWINAPI *)(
      char, char, int, int, int, cuComplex, const cuComplex *, int,
      const cuComplex *, int, cuComplex, cuComplex *, int);
  static auto func_ptr = LoadSymbol<FuncPtr>("mcblasCgemm");
  if (!func_ptr) LogFatalSymbolNotFound("mcblasCgemm");
  return func_ptr(transa, transb, m, n, k, alpha, A, lda, B, ldb, beta, C, ldc);
}

void CUBLASWINAPI cublasZgemm(char transa, char transb, int m, int n, int k,
                              cuDoubleComplex alpha, const cuDoubleComplex *A,
                              int lda, const cuDoubleComplex *B, int ldb,
                              cuDoubleComplex beta, cuDoubleComplex *C,
                              int ldc) {
  using FuncPtr = void(CUBLASWINAPI *)(
      char, char, int, int, int, cuDoubleComplex, const cuDoubleComplex *, int,
      const cuDoubleComplex *, int, cuDoubleComplex, cuDoubleComplex *, int);
  static auto func_ptr = LoadSymbol<FuncPtr>("mcblasZgemm");
  if (!func_ptr) LogFatalSymbolNotFound("mcblasZgemm");
  return func_ptr(transa, transb, m, n, k, alpha, A, lda, B, ldb, beta, C, ldc);
}

void CUBLASWINAPI cublasSsyrk(char uplo, char trans, int n, int k, float alpha,
                              const float *A, int lda, float beta, float *C,
                              int ldc) {
  using FuncPtr = void(CUBLASWINAPI *)(char, char, int, int, float,
                                       const float *, int, float, float *, int);
  static auto func_ptr = LoadSymbol<FuncPtr>("mcblasSsyrk");
  if (!func_ptr) LogFatalSymbolNotFound("mcblasSsyrk");
  return func_ptr(uplo, trans, n, k, alpha, A, lda, beta, C, ldc);
}

void CUBLASWINAPI cublasDsyrk(char uplo, char trans, int n, int k, double alpha,
                              const double *A, int lda, double beta, double *C,
                              int ldc) {
  using FuncPtr = void(CUBLASWINAPI *)(
      char, char, int, int, double, const double *, int, double, double *, int);
  static auto func_ptr = LoadSymbol<FuncPtr>("mcblasDsyrk");
  if (!func_ptr) LogFatalSymbolNotFound("mcblasDsyrk");
  return func_ptr(uplo, trans, n, k, alpha, A, lda, beta, C, ldc);
}

void CUBLASWINAPI cublasCsyrk(char uplo, char trans, int n, int k,
                              cuComplex alpha, const cuComplex *A, int lda,
                              cuComplex beta, cuComplex *C, int ldc) {
  using FuncPtr =
      void(CUBLASWINAPI *)(char, char, int, int, cuComplex, const cuComplex *,
                           int, cuComplex, cuComplex *, int);
  static auto func_ptr = LoadSymbol<FuncPtr>("mcblasCsyrk");
  if (!func_ptr) LogFatalSymbolNotFound("mcblasCsyrk");
  return func_ptr(uplo, trans, n, k, alpha, A, lda, beta, C, ldc);
}

void CUBLASWINAPI cublasZsyrk(char uplo, char trans, int n, int k,
                              cuDoubleComplex alpha, const cuDoubleComplex *A,
                              int lda, cuDoubleComplex beta, cuDoubleComplex *C,
                              int ldc) {
  using FuncPtr = void(CUBLASWINAPI *)(char, char, int, int, cuDoubleComplex,
                                       const cuDoubleComplex *, int,
                                       cuDoubleComplex, cuDoubleComplex *, int);
  static auto func_ptr = LoadSymbol<FuncPtr>("mcblasZsyrk");
  if (!func_ptr) LogFatalSymbolNotFound("mcblasZsyrk");
  return func_ptr(uplo, trans, n, k, alpha, A, lda, beta, C, ldc);
}

void CUBLASWINAPI cublasCherk(char uplo, char trans, int n, int k, float alpha,
                              const cuComplex *A, int lda, float beta,
                              cuComplex *C, int ldc) {
  using FuncPtr =
      void(CUBLASWINAPI *)(char, char, int, int, float, const cuComplex *, int,
                           float, cuComplex *, int);
  static auto func_ptr = LoadSymbol<FuncPtr>("mcblasCherk");
  if (!func_ptr) LogFatalSymbolNotFound("mcblasCherk");
  return func_ptr(uplo, trans, n, k, alpha, A, lda, beta, C, ldc);
}

void CUBLASWINAPI cublasZherk(char uplo, char trans, int n, int k, double alpha,
                              const cuDoubleComplex *A, int lda, double beta,
                              cuDoubleComplex *C, int ldc) {
  using FuncPtr = void(CUBLASWINAPI *)(char, char, int, int, double,
                                       const cuDoubleComplex *, int, double,
                                       cuDoubleComplex *, int);
  static auto func_ptr = LoadSymbol<FuncPtr>("mcblasZherk");
  if (!func_ptr) LogFatalSymbolNotFound("mcblasZherk");
  return func_ptr(uplo, trans, n, k, alpha, A, lda, beta, C, ldc);
}

void CUBLASWINAPI cublasSsyr2k(char uplo, char trans, int n, int k, float alpha,
                               const float *A, int lda, const float *B, int ldb,
                               float beta, float *C, int ldc) {
  using FuncPtr =
      void(CUBLASWINAPI *)(char, char, int, int, float, const float *, int,
                           const float *, int, float, float *, int);
  static auto func_ptr = LoadSymbol<FuncPtr>("mcblasSsyr2k");
  if (!func_ptr) LogFatalSymbolNotFound("mcblasSsyr2k");
  return func_ptr(uplo, trans, n, k, alpha, A, lda, B, ldb, beta, C, ldc);
}

void CUBLASWINAPI cublasDsyr2k(char uplo, char trans, int n, int k,
                               double alpha, const double *A, int lda,
                               const double *B, int ldb, double beta, double *C,
                               int ldc) {
  using FuncPtr =
      void(CUBLASWINAPI *)(char, char, int, int, double, const double *, int,
                           const double *, int, double, double *, int);
  static auto func_ptr = LoadSymbol<FuncPtr>("mcblasDsyr2k");
  if (!func_ptr) LogFatalSymbolNotFound("mcblasDsyr2k");
  return func_ptr(uplo, trans, n, k, alpha, A, lda, B, ldb, beta, C, ldc);
}

void CUBLASWINAPI cublasCsyr2k(char uplo, char trans, int n, int k,
                               cuComplex alpha, const cuComplex *A, int lda,
                               const cuComplex *B, int ldb, cuComplex beta,
                               cuComplex *C, int ldc) {
  using FuncPtr = void(CUBLASWINAPI *)(
      char, char, int, int, cuComplex, const cuComplex *, int,
      const cuComplex *, int, cuComplex, cuComplex *, int);
  static auto func_ptr = LoadSymbol<FuncPtr>("mcblasCsyr2k");
  if (!func_ptr) LogFatalSymbolNotFound("mcblasCsyr2k");
  return func_ptr(uplo, trans, n, k, alpha, A, lda, B, ldb, beta, C, ldc);
}

void CUBLASWINAPI cublasZsyr2k(char uplo, char trans, int n, int k,
                               cuDoubleComplex alpha, const cuDoubleComplex *A,
                               int lda, const cuDoubleComplex *B, int ldb,
                               cuDoubleComplex beta, cuDoubleComplex *C,
                               int ldc) {
  using FuncPtr = void(CUBLASWINAPI *)(
      char, char, int, int, cuDoubleComplex, const cuDoubleComplex *, int,
      const cuDoubleComplex *, int, cuDoubleComplex, cuDoubleComplex *, int);
  static auto func_ptr = LoadSymbol<FuncPtr>("mcblasZsyr2k");
  if (!func_ptr) LogFatalSymbolNotFound("mcblasZsyr2k");
  return func_ptr(uplo, trans, n, k, alpha, A, lda, B, ldb, beta, C, ldc);
}

void CUBLASWINAPI cublasCher2k(char uplo, char trans, int n, int k,
                               cuComplex alpha, const cuComplex *A, int lda,
                               const cuComplex *B, int ldb, float beta,
                               cuComplex *C, int ldc) {
  using FuncPtr = void(CUBLASWINAPI *)(
      char, char, int, int, cuComplex, const cuComplex *, int,
      const cuComplex *, int, float, cuComplex *, int);
  static auto func_ptr = LoadSymbol<FuncPtr>("mcblasCher2k");
  if (!func_ptr) LogFatalSymbolNotFound("mcblasCher2k");
  return func_ptr(uplo, trans, n, k, alpha, A, lda, B, ldb, beta, C, ldc);
}

void CUBLASWINAPI cublasZher2k(char uplo, char trans, int n, int k,
                               cuDoubleComplex alpha, const cuDoubleComplex *A,
                               int lda, const cuDoubleComplex *B, int ldb,
                               double beta, cuDoubleComplex *C, int ldc) {
  using FuncPtr = void(CUBLASWINAPI *)(
      char, char, int, int, cuDoubleComplex, const cuDoubleComplex *, int,
      const cuDoubleComplex *, int, double, cuDoubleComplex *, int);
  static auto func_ptr = LoadSymbol<FuncPtr>("mcblasZher2k");
  if (!func_ptr) LogFatalSymbolNotFound("mcblasZher2k");
  return func_ptr(uplo, trans, n, k, alpha, A, lda, B, ldb, beta, C, ldc);
}

void CUBLASWINAPI cublasSsymm(char side, char uplo, int m, int n, float alpha,
                              const float *A, int lda, const float *B, int ldb,
                              float beta, float *C, int ldc) {
  using FuncPtr =
      void(CUBLASWINAPI *)(char, char, int, int, float, const float *, int,
                           const float *, int, float, float *, int);
  static auto func_ptr = LoadSymbol<FuncPtr>("mcblasSsymm");
  if (!func_ptr) LogFatalSymbolNotFound("mcblasSsymm");
  return func_ptr(side, uplo, m, n, alpha, A, lda, B, ldb, beta, C, ldc);
}

void CUBLASWINAPI cublasDsymm(char side, char uplo, int m, int n, double alpha,
                              const double *A, int lda, const double *B,
                              int ldb, double beta, double *C, int ldc) {
  using FuncPtr =
      void(CUBLASWINAPI *)(char, char, int, int, double, const double *, int,
                           const double *, int, double, double *, int);
  static auto func_ptr = LoadSymbol<FuncPtr>("mcblasDsymm");
  if (!func_ptr) LogFatalSymbolNotFound("mcblasDsymm");
  return func_ptr(side, uplo, m, n, alpha, A, lda, B, ldb, beta, C, ldc);
}

void CUBLASWINAPI cublasCsymm(char side, char uplo, int m, int n,
                              cuComplex alpha, const cuComplex *A, int lda,
                              const cuComplex *B, int ldb, cuComplex beta,
                              cuComplex *C, int ldc) {
  using FuncPtr = void(CUBLASWINAPI *)(
      char, char, int, int, cuComplex, const cuComplex *, int,
      const cuComplex *, int, cuComplex, cuComplex *, int);
  static auto func_ptr = LoadSymbol<FuncPtr>("mcblasCsymm");
  if (!func_ptr) LogFatalSymbolNotFound("mcblasCsymm");
  return func_ptr(side, uplo, m, n, alpha, A, lda, B, ldb, beta, C, ldc);
}

void CUBLASWINAPI cublasZsymm(char side, char uplo, int m, int n,
                              cuDoubleComplex alpha, const cuDoubleComplex *A,
                              int lda, const cuDoubleComplex *B, int ldb,
                              cuDoubleComplex beta, cuDoubleComplex *C,
                              int ldc) {
  using FuncPtr = void(CUBLASWINAPI *)(
      char, char, int, int, cuDoubleComplex, const cuDoubleComplex *, int,
      const cuDoubleComplex *, int, cuDoubleComplex, cuDoubleComplex *, int);
  static auto func_ptr = LoadSymbol<FuncPtr>("mcblasZsymm");
  if (!func_ptr) LogFatalSymbolNotFound("mcblasZsymm");
  return func_ptr(side, uplo, m, n, alpha, A, lda, B, ldb, beta, C, ldc);
}

void CUBLASWINAPI cublasChemm(char side, char uplo, int m, int n,
                              cuComplex alpha, const cuComplex *A, int lda,
                              const cuComplex *B, int ldb, cuComplex beta,
                              cuComplex *C, int ldc) {
  using FuncPtr = void(CUBLASWINAPI *)(
      char, char, int, int, cuComplex, const cuComplex *, int,
      const cuComplex *, int, cuComplex, cuComplex *, int);
  static auto func_ptr = LoadSymbol<FuncPtr>("mcblasChemm");
  if (!func_ptr) LogFatalSymbolNotFound("mcblasChemm");
  return func_ptr(side, uplo, m, n, alpha, A, lda, B, ldb, beta, C, ldc);
}

void CUBLASWINAPI cublasZhemm(char side, char uplo, int m, int n,
                              cuDoubleComplex alpha, const cuDoubleComplex *A,
                              int lda, const cuDoubleComplex *B, int ldb,
                              cuDoubleComplex beta, cuDoubleComplex *C,
                              int ldc) {
  using FuncPtr = void(CUBLASWINAPI *)(
      char, char, int, int, cuDoubleComplex, const cuDoubleComplex *, int,
      const cuDoubleComplex *, int, cuDoubleComplex, cuDoubleComplex *, int);
  static auto func_ptr = LoadSymbol<FuncPtr>("mcblasZhemm");
  if (!func_ptr) LogFatalSymbolNotFound("mcblasZhemm");
  return func_ptr(side, uplo, m, n, alpha, A, lda, B, ldb, beta, C, ldc);
}

void CUBLASWINAPI cublasStrsm(char side, char uplo, char transa, char diag,
                              int m, int n, float alpha, const float *A,
                              int lda, float *B, int ldb) {
  using FuncPtr = void(CUBLASWINAPI *)(char, char, char, char, int, int, float,
                                       const float *, int, float *, int);
  static auto func_ptr = LoadSymbol<FuncPtr>("mcblasStrsm");
  if (!func_ptr) LogFatalSymbolNotFound("mcblasStrsm");
  return func_ptr(side, uplo, transa, diag, m, n, alpha, A, lda, B, ldb);
}

void CUBLASWINAPI cublasDtrsm(char side, char uplo, char transa, char diag,
                              int m, int n, double alpha, const double *A,
                              int lda, double *B, int ldb) {
  using FuncPtr = void(CUBLASWINAPI *)(char, char, char, char, int, int, double,
                                       const double *, int, double *, int);
  static auto func_ptr = LoadSymbol<FuncPtr>("mcblasDtrsm");
  if (!func_ptr) LogFatalSymbolNotFound("mcblasDtrsm");
  return func_ptr(side, uplo, transa, diag, m, n, alpha, A, lda, B, ldb);
}

void CUBLASWINAPI cublasCtrsm(char side, char uplo, char transa, char diag,
                              int m, int n, cuComplex alpha, const cuComplex *A,
                              int lda, cuComplex *B, int ldb) {
  using FuncPtr =
      void(CUBLASWINAPI *)(char, char, char, char, int, int, cuComplex,
                           const cuComplex *, int, cuComplex *, int);
  static auto func_ptr = LoadSymbol<FuncPtr>("mcblasCtrsm");
  if (!func_ptr) LogFatalSymbolNotFound("mcblasCtrsm");
  return func_ptr(side, uplo, transa, diag, m, n, alpha, A, lda, B, ldb);
}

void CUBLASWINAPI cublasZtrsm(char side, char uplo, char transa, char diag,
                              int m, int n, cuDoubleComplex alpha,
                              const cuDoubleComplex *A, int lda,
                              cuDoubleComplex *B, int ldb) {
  using FuncPtr = void(CUBLASWINAPI *)(char, char, char, char, int, int,
                                       cuDoubleComplex, const cuDoubleComplex *,
                                       int, cuDoubleComplex *, int);
  static auto func_ptr = LoadSymbol<FuncPtr>("mcblasZtrsm");
  if (!func_ptr) LogFatalSymbolNotFound("mcblasZtrsm");
  return func_ptr(side, uplo, transa, diag, m, n, alpha, A, lda, B, ldb);
}

void CUBLASWINAPI cublasStrmm(char side, char uplo, char transa, char diag,
                              int m, int n, float alpha, const float *A,
                              int lda, float *B, int ldb) {
  using FuncPtr = void(CUBLASWINAPI *)(char, char, char, char, int, int, float,
                                       const float *, int, float *, int);
  static auto func_ptr = LoadSymbol<FuncPtr>("mcblasStrmm");
  if (!func_ptr) LogFatalSymbolNotFound("mcblasStrmm");
  return func_ptr(side, uplo, transa, diag, m, n, alpha, A, lda, B, ldb);
}

void CUBLASWINAPI cublasDtrmm(char side, char uplo, char transa, char diag,
                              int m, int n, double alpha, const double *A,
                              int lda, double *B, int ldb) {
  using FuncPtr = void(CUBLASWINAPI *)(char, char, char, char, int, int, double,
                                       const double *, int, double *, int);
  static auto func_ptr = LoadSymbol<FuncPtr>("mcblasDtrmm");
  if (!func_ptr) LogFatalSymbolNotFound("mcblasDtrmm");
  return func_ptr(side, uplo, transa, diag, m, n, alpha, A, lda, B, ldb);
}

void CUBLASWINAPI cublasCtrmm(char side, char uplo, char transa, char diag,
                              int m, int n, cuComplex alpha, const cuComplex *A,
                              int lda, cuComplex *B, int ldb) {
  using FuncPtr =
      void(CUBLASWINAPI *)(char, char, char, char, int, int, cuComplex,
                           const cuComplex *, int, cuComplex *, int);
  static auto func_ptr = LoadSymbol<FuncPtr>("mcblasCtrmm");
  if (!func_ptr) LogFatalSymbolNotFound("mcblasCtrmm");
  return func_ptr(side, uplo, transa, diag, m, n, alpha, A, lda, B, ldb);
}

void CUBLASWINAPI cublasZtrmm(char side, char uplo, char transa, char diag,
                              int m, int n, cuDoubleComplex alpha,
                              const cuDoubleComplex *A, int lda,
                              cuDoubleComplex *B, int ldb) {
  using FuncPtr = void(CUBLASWINAPI *)(char, char, char, char, int, int,
                                       cuDoubleComplex, const cuDoubleComplex *,
                                       int, cuDoubleComplex *, int);
  static auto func_ptr = LoadSymbol<FuncPtr>("mcblasZtrmm");
  if (!func_ptr) LogFatalSymbolNotFound("mcblasZtrmm");
  return func_ptr(side, uplo, transa, diag, m, n, alpha, A, lda, B, ldb);
}*/

}  // extern "C"
