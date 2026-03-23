# lapjv (C++ modernization port)

This repository is a C++-first modernization fork of [src-d/lapjv](https://github.com/src-d/lapjv),
focused on clean CMake integration (`find_package` and `FetchContent`) and a reusable header-only
core library target.

It implements the Jonker-Volgenant algorithm for the linear assignment problem (LAP), which solves
minimum-cost bipartite matching on square cost matrices.

## What is provided

- `lapjv::lapjv`: header-only core target (`#include <lapjv/lap.h>`)
- `lapjv::lapjv_eigen`: optional Eigen adapter target (`#include <lapjv/eigen_adapter.h>`)
- Runtime dispatch helper `lapjv::dispatch()` for AVX2-capable builds
- CMake package export for downstream consumers

## Build requirements

- CMake `3.28+`
- C++23 preferred (C++20 fallback available via project option)
- vcpkg (for Eigen, GTest, Benchmark in this repo's development workflow)

## Configure and build

```bash
./scripts/configure.sh
./scripts/build.sh
ctest --test-dir build --output-on-failure
./build/benchmarks/lapjv_benchmarks --benchmark_min_time=1ms
```

## Consume with `find_package`

```cmake
find_package(lapjv CONFIG REQUIRED)
target_link_libraries(my_target PRIVATE lapjv::lapjv)
```

For Eigen helpers:

```cmake
target_link_libraries(my_target PRIVATE lapjv::lapjv_eigen)
```

## Consume with `FetchContent`

```cmake
include(FetchContent)

FetchContent_Declare(
  lapjv
  GIT_REPOSITORY https://github.com/<your-org>/mulchman-lapjv.git
  GIT_TAG feat/cmake-additions
)
FetchContent_MakeAvailable(lapjv)

target_link_libraries(my_target PRIVATE lapjv::lapjv)
```

## Core API example

```cpp
#include <vector>
#include "lapjv/lap.h"

int main() {
  const int dim = 4;
  std::vector<float> cost = {
      4, 1, 3, 2,
      2, 0, 5, 3,
      3, 2, 2, 3,
      4, 3, 1, 2};
  std::vector<int> row(dim), col(dim);
  std::vector<float> u(dim), v(dim);

  const float total = lapjv::dispatch<int, float>(
      dim, cost.data(), false, row.data(), col.data(), u.data(), v.data());
  (void)total;
}
```

## Notes

- LAP assumes square matrices.
- NaN values in the cost matrix lead to undefined assignment behavior.
- AVX2 acceleration is enabled only when both toolchain flags and runtime CPU support are present.

## Attribution and license

This project preserves the upstream MIT license from `src-d/lapjv`.  
See [LICENSE](LICENSE) for full terms.
