#include <benchmark/benchmark.h>

static void BM_Smoke(benchmark::State& state) {
  for (auto _ : state) {
    (void)_;
    benchmark::DoNotOptimize(1 + 1);
  }
}
BENCHMARK(BM_Smoke);
