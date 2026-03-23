#include <random>
#include <vector>

#include <benchmark/benchmark.h>

#include "lapjv/lap.h"

namespace {

static void BM_lapjv_dispatch_float(benchmark::State& state) {
  const int dim = static_cast<int>(state.range(0));

  std::mt19937 rng(777);
  std::uniform_real_distribution<float> dist(0.0f, 1000.0f);
  std::vector<float> cost(static_cast<size_t>(dim * dim));
  for (float& value : cost) {
    value = dist(rng);
  }

  std::vector<int> row_ind(static_cast<size_t>(dim));
  std::vector<int> col_ind(static_cast<size_t>(dim));
  std::vector<float> u(static_cast<size_t>(dim));
  std::vector<float> v(static_cast<size_t>(dim));

  for (auto _ : state) {
    benchmark::DoNotOptimize(lapjv::dispatch<int, float>(
        dim, cost.data(), false, row_ind.data(), col_ind.data(), u.data(), v.data(), false));
    benchmark::ClobberMemory();
  }
}

static void BM_lapjv_dispatch_double(benchmark::State& state) {
  const int dim = static_cast<int>(state.range(0));

  std::mt19937 rng(777);
  std::uniform_real_distribution<double> dist(0.0, 1000.0);
  std::vector<double> cost(static_cast<size_t>(dim * dim));
  for (double& value : cost) {
    value = dist(rng);
  }

  std::vector<int> row_ind(static_cast<size_t>(dim));
  std::vector<int> col_ind(static_cast<size_t>(dim));
  std::vector<double> u(static_cast<size_t>(dim));
  std::vector<double> v(static_cast<size_t>(dim));

  for (auto _ : state) {
    benchmark::DoNotOptimize(lapjv::dispatch<int, double>(
        dim, cost.data(), false, row_ind.data(), col_ind.data(), u.data(), v.data(), false));
    benchmark::ClobberMemory();
  }
}

}  // namespace

BENCHMARK(BM_lapjv_dispatch_float)->Arg(64)->Arg(128)->Arg(256);
BENCHMARK(BM_lapjv_dispatch_double)->Arg(64)->Arg(128)->Arg(256);
BENCHMARK_MAIN();
