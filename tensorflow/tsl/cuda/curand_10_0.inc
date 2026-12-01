// 2026 - Modified by MetaX Integrated Circuits (Shanghai) Co., Ltd. All Rights Reserved.

// Auto-generated, do not edit.

extern "C" {

curandStatus_t CURANDAPI curandCreateGenerator(curandGenerator_t *generator,
                                               curandRngType_t rng_type) {
  using FuncPtr =
      curandStatus_t(CURANDAPI *)(curandGenerator_t *, curandRngType_t);
  static auto func_ptr = LoadSymbol<FuncPtr>("mcrandCreateGenerator");
  if (!func_ptr) return GetSymbolNotFoundError();
  return func_ptr(generator, rng_type);
}

curandStatus_t CURANDAPI curandCreateGeneratorHost(curandGenerator_t *generator,
                                                   curandRngType_t rng_type) {
  using FuncPtr =
      curandStatus_t(CURANDAPI *)(curandGenerator_t *, curandRngType_t);
  static auto func_ptr = LoadSymbol<FuncPtr>("mcrandCreateGeneratorHost");
  if (!func_ptr) return GetSymbolNotFoundError();
  return func_ptr(generator, rng_type);
}

curandStatus_t CURANDAPI curandDestroyGenerator(curandGenerator_t generator) {
  using FuncPtr = curandStatus_t(CURANDAPI *)(curandGenerator_t);
  static auto func_ptr = LoadSymbol<FuncPtr>("mcrandDestroyGenerator");
  if (!func_ptr) return GetSymbolNotFoundError();
  return func_ptr(generator);
}

curandStatus_t CURANDAPI curandGetVersion(int *version) {
  using FuncPtr = curandStatus_t(CURANDAPI *)(int *);
  static auto func_ptr = LoadSymbol<FuncPtr>("mcrandGetVersion");
  if (!func_ptr) return GetSymbolNotFoundError();
  return func_ptr(version);
}

curandStatus_t CURANDAPI curandGetProperty(libraryPropertyType type,
                                           int *value) {
  using FuncPtr = curandStatus_t(CURANDAPI *)(libraryPropertyType, int *);
  static auto func_ptr = LoadSymbol<FuncPtr>("mcrandGetProperty");
  if (!func_ptr) return GetSymbolNotFoundError();
  return func_ptr(type, value);
}

curandStatus_t CURANDAPI curandSetStream(curandGenerator_t generator,
                                         cudaStream_t stream) {
  using FuncPtr = curandStatus_t(CURANDAPI *)(curandGenerator_t, cudaStream_t);
  static auto func_ptr = LoadSymbol<FuncPtr>("mcrandSetStream");
  if (!func_ptr) return GetSymbolNotFoundError();
  return func_ptr(generator, stream);
}

curandStatus_t CURANDAPI curandSetPseudoRandomGeneratorSeed(
    curandGenerator_t generator, unsigned long long seed) {
  using FuncPtr =
      curandStatus_t(CURANDAPI *)(curandGenerator_t, unsigned long long);
  static auto func_ptr =
      LoadSymbol<FuncPtr>("mcrandSetPseudoRandomGeneratorSeed");
  if (!func_ptr) return GetSymbolNotFoundError();
  return func_ptr(generator, seed);
}

curandStatus_t CURANDAPI curandSetGeneratorOffset(curandGenerator_t generator,
                                                  unsigned long long offset) {
  using FuncPtr =
      curandStatus_t(CURANDAPI *)(curandGenerator_t, unsigned long long);
  static auto func_ptr = LoadSymbol<FuncPtr>("mcrandSetGeneratorOffset");
  if (!func_ptr) return GetSymbolNotFoundError();
  return func_ptr(generator, offset);
}

curandStatus_t CURANDAPI curandSetGeneratorOrdering(curandGenerator_t generator,
                                                    curandOrdering_t order) {
  using FuncPtr =
      curandStatus_t(CURANDAPI *)(curandGenerator_t, curandOrdering_t);
  static auto func_ptr = LoadSymbol<FuncPtr>("mcrandSetGeneratorOrdering");
  if (!func_ptr) return GetSymbolNotFoundError();
  return func_ptr(generator, order);
}

curandStatus_t CURANDAPI curandSetQuasiRandomGeneratorDimensions(
    curandGenerator_t generator, unsigned int num_dimensions) {
  using FuncPtr = curandStatus_t(CURANDAPI *)(curandGenerator_t, unsigned int);
  static auto func_ptr =
      LoadSymbol<FuncPtr>("mcrandSetQuasiRandomGeneratorDimensions");
  if (!func_ptr) return GetSymbolNotFoundError();
  return func_ptr(generator, num_dimensions);
}

curandStatus_t CURANDAPI curandGenerate(curandGenerator_t generator,
                                        unsigned int *outputPtr, size_t num) {
  using FuncPtr =
      curandStatus_t(CURANDAPI *)(curandGenerator_t, unsigned int *, size_t);
  static auto func_ptr = LoadSymbol<FuncPtr>("mcrandGenerate");
  if (!func_ptr) return GetSymbolNotFoundError();
  return func_ptr(generator, outputPtr, num);
}

curandStatus_t CURANDAPI curandGenerateLongLong(curandGenerator_t generator,
                                                unsigned long long *outputPtr,
                                                size_t num) {
  using FuncPtr = curandStatus_t(CURANDAPI *)(curandGenerator_t,
                                              unsigned long long *, size_t);
  static auto func_ptr = LoadSymbol<FuncPtr>("mcrandGenerateLongLong");
  if (!func_ptr) return GetSymbolNotFoundError();
  return func_ptr(generator, outputPtr, num);
}

curandStatus_t CURANDAPI curandGenerateUniform(curandGenerator_t generator,
                                               float *outputPtr, size_t num) {
  using FuncPtr =
      curandStatus_t(CURANDAPI *)(curandGenerator_t, float *, size_t);
  static auto func_ptr = LoadSymbol<FuncPtr>("mcrandGenerateUniform");
  if (!func_ptr) return GetSymbolNotFoundError();
  return func_ptr(generator, outputPtr, num);
}

curandStatus_t CURANDAPI curandGenerateUniformDouble(
    curandGenerator_t generator, double *outputPtr, size_t num) {
  using FuncPtr =
      curandStatus_t(CURANDAPI *)(curandGenerator_t, double *, size_t);
  static auto func_ptr = LoadSymbol<FuncPtr>("mcrandGenerateUniformDouble");
  if (!func_ptr) return GetSymbolNotFoundError();
  return func_ptr(generator, outputPtr, num);
}

curandStatus_t CURANDAPI curandGenerateNormal(curandGenerator_t generator,
                                              float *outputPtr, size_t n,
                                              float mean, float stddev) {
  using FuncPtr = curandStatus_t(CURANDAPI *)(curandGenerator_t, float *,
                                              size_t, float, float);
  static auto func_ptr = LoadSymbol<FuncPtr>("mcrandGenerateNormal");
  if (!func_ptr) return GetSymbolNotFoundError();
  return func_ptr(generator, outputPtr, n, mean, stddev);
}

curandStatus_t CURANDAPI curandGenerateNormalDouble(curandGenerator_t generator,
                                                    double *outputPtr, size_t n,
                                                    double mean,
                                                    double stddev) {
  using FuncPtr = curandStatus_t(CURANDAPI *)(curandGenerator_t, double *,
                                              size_t, double, double);
  static auto func_ptr = LoadSymbol<FuncPtr>("mcrandGenerateNormalDouble");
  if (!func_ptr) return GetSymbolNotFoundError();
  return func_ptr(generator, outputPtr, n, mean, stddev);
}

curandStatus_t CURANDAPI curandGenerateLogNormal(curandGenerator_t generator,
                                                 float *outputPtr, size_t n,
                                                 float mean, float stddev) {
  using FuncPtr = curandStatus_t(CURANDAPI *)(curandGenerator_t, float *,
                                              size_t, float, float);
  static auto func_ptr = LoadSymbol<FuncPtr>("mcrandGenerateLogNormal");
  if (!func_ptr) return GetSymbolNotFoundError();
  return func_ptr(generator, outputPtr, n, mean, stddev);
}

curandStatus_t CURANDAPI
curandGenerateLogNormalDouble(curandGenerator_t generator, double *outputPtr,
                              size_t n, double mean, double stddev) {
  using FuncPtr = curandStatus_t(CURANDAPI *)(curandGenerator_t, double *,
                                              size_t, double, double);
  static auto func_ptr = LoadSymbol<FuncPtr>("mcrandGenerateLogNormalDouble");
  if (!func_ptr) return GetSymbolNotFoundError();
  return func_ptr(generator, outputPtr, n, mean, stddev);
}

curandStatus_t CURANDAPI curandCreatePoissonDistribution(
    double lambda, curandDiscreteDistribution_t *discrete_distribution) {
  using FuncPtr =
      curandStatus_t(CURANDAPI *)(double, curandDiscreteDistribution_t *);
  static auto func_ptr = LoadSymbol<FuncPtr>("mcrandCreatePoissonDistribution");
  if (!func_ptr) return GetSymbolNotFoundError();
  return func_ptr(lambda, discrete_distribution);
}

curandStatus_t CURANDAPI
curandDestroyDistribution(curandDiscreteDistribution_t discrete_distribution) {
  using FuncPtr = curandStatus_t(CURANDAPI *)(curandDiscreteDistribution_t);
  static auto func_ptr = LoadSymbol<FuncPtr>("mcrandDestroyDistribution");
  if (!func_ptr) return GetSymbolNotFoundError();
  return func_ptr(discrete_distribution);
}

curandStatus_t CURANDAPI curandGeneratePoisson(curandGenerator_t generator,
                                               unsigned int *outputPtr,
                                               size_t n, double lambda) {
  using FuncPtr = curandStatus_t(CURANDAPI *)(curandGenerator_t, unsigned int *,
                                              size_t, double);
  static auto func_ptr = LoadSymbol<FuncPtr>("mcrandGeneratePoisson");
  if (!func_ptr) return GetSymbolNotFoundError();
  return func_ptr(generator, outputPtr, n, lambda);
}

curandStatus_t CURANDAPI curandGeneratePoissonMethod(
    curandGenerator_t generator, unsigned int *outputPtr, size_t n,
    double lambda, curandMethod_t method) {
  using FuncPtr = curandStatus_t(CURANDAPI *)(curandGenerator_t, unsigned int *,
                                              size_t, double, curandMethod_t);
  static auto func_ptr = LoadSymbol<FuncPtr>("mcrandGeneratePoissonMethod");
  if (!func_ptr) return GetSymbolNotFoundError();
  return func_ptr(generator, outputPtr, n, lambda, method);
}

curandStatus_t CURANDAPI curandGenerateBinomial(curandGenerator_t generator,
                                                unsigned int *outputPtr,
                                                size_t num, unsigned int n,
                                                double p) {
  using FuncPtr = curandStatus_t(CURANDAPI *)(curandGenerator_t, unsigned int *,
                                              size_t, unsigned int, double);
  static auto func_ptr = LoadSymbol<FuncPtr>("mcrandGenerateBinomial");
  if (!func_ptr) return GetSymbolNotFoundError();
  return func_ptr(generator, outputPtr, num, n, p);
}

curandStatus_t CURANDAPI curandGenerateBinomialMethod(
    curandGenerator_t generator, unsigned int *outputPtr, size_t num,
    unsigned int n, double p, curandMethod_t method) {
  using FuncPtr =
      curandStatus_t(CURANDAPI *)(curandGenerator_t, unsigned int *, size_t,
                                  unsigned int, double, curandMethod_t);
  static auto func_ptr = LoadSymbol<FuncPtr>("mcrandGenerateBinomialMethod");
  if (!func_ptr) return GetSymbolNotFoundError();
  return func_ptr(generator, outputPtr, num, n, p, method);
}

curandStatus_t CURANDAPI curandGenerateSeeds(curandGenerator_t generator) {
  using FuncPtr = curandStatus_t(CURANDAPI *)(curandGenerator_t);
  static auto func_ptr = LoadSymbol<FuncPtr>("mcrandGenerateSeeds");
  if (!func_ptr) return GetSymbolNotFoundError();
  return func_ptr(generator);
}

curandStatus_t CURANDAPI curandGetDirectionVectors32(
    curandDirectionVectors32_t *vectors[], curandDirectionVectorSet_t set) {
  using FuncPtr = curandStatus_t(CURANDAPI *)(curandDirectionVectors32_t *[],
                                              curandDirectionVectorSet_t);
  static auto func_ptr = LoadSymbol<FuncPtr>("mcrandGetDirectionVectors32");
  if (!func_ptr) return GetSymbolNotFoundError();
  return func_ptr(vectors, set);
}

curandStatus_t CURANDAPI
curandGetScrambleConstants32(unsigned int **constants) {
  using FuncPtr = curandStatus_t(CURANDAPI *)(unsigned int **);
  static auto func_ptr = LoadSymbol<FuncPtr>("mcrandGetScrambleConstants32");
  if (!func_ptr) return GetSymbolNotFoundError();
  return func_ptr(constants);
}

curandStatus_t CURANDAPI curandGetDirectionVectors64(
    curandDirectionVectors64_t *vectors[], curandDirectionVectorSet_t set) {
  using FuncPtr = curandStatus_t(CURANDAPI *)(curandDirectionVectors64_t *[],
                                              curandDirectionVectorSet_t);
  static auto func_ptr = LoadSymbol<FuncPtr>("mcrandGetDirectionVectors64");
  if (!func_ptr) return GetSymbolNotFoundError();
  return func_ptr(vectors, set);
}

curandStatus_t CURANDAPI
curandGetScrambleConstants64(unsigned long long **constants) {
  using FuncPtr = curandStatus_t(CURANDAPI *)(unsigned long long **);
  static auto func_ptr = LoadSymbol<FuncPtr>("mcrandGetScrambleConstants64");
  if (!func_ptr) return GetSymbolNotFoundError();
  return func_ptr(constants);
}

}  // extern "C"
