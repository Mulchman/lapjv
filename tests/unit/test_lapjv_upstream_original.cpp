#include <array>
#include <cmath>
#include <cstddef>
#include <cstdint>
#include <memory>
#include <random>
#include <set>
#include <vector>

#include "gtest/gtest.h"
#include "lapjv/lap.h"

namespace lapjv::tests {

namespace {

template <typename Scalar, int Size>
std::unique_ptr<Scalar[]> build_cost_matrix() {
  // Keep deterministic test inputs for stable result comparison.
  // NOLINTNEXTLINE
  std::mt19937 rng(777);
  auto next_numpy_random = [&rng]() -> double {
    // Match NumPy RandomState(MT19937).random_sample() generation:
    // combines 27 high bits and 26 high bits from consecutive uint32 draws.
    const uint32_t a = rng() >> 5U;
    const uint32_t b = rng() >> 6U;
    return (static_cast<double>(a) * 67108864.0 + static_cast<double>(b)) / 9007199254740992.0;
  };

  auto dots = std::make_unique<Scalar[]>(static_cast<size_t>(Size) * 2U);
  for (int i = 0; i < Size; ++i) {
    dots[static_cast<size_t>(i) * 2U] = static_cast<Scalar>(next_numpy_random());
    dots[static_cast<size_t>(i) * 2U + 1U] = static_cast<Scalar>(next_numpy_random());
  }

  const int side = static_cast<int>(std::sqrt(static_cast<double>(Size)));
  auto cost = std::make_unique<Scalar[]>(static_cast<size_t>(Size) * static_cast<size_t>(Size));
  auto max_coeff = static_cast<Scalar>(0.0);
  for (int i = 0; i < Size; ++i) {
    for (int j = 0; j < Size; ++j) {
      const int x = j % side;
      const int y = j / side;
      const Scalar grid_x = static_cast<Scalar>(x) / static_cast<Scalar>(side - 1);
      const Scalar grid_y = static_cast<Scalar>(y) / static_cast<Scalar>(side - 1);
      const Scalar dx = dots[static_cast<size_t>(i) * 2U] - grid_x;
      const Scalar dy = dots[static_cast<size_t>(i) * 2U + 1U] - grid_y;
      const Scalar value = dx * dx + dy * dy;
      cost[static_cast<size_t>(i) * static_cast<size_t>(Size) + static_cast<size_t>(j)] = value;
      if (value > max_coeff) {
        max_coeff = value;
      }
    }
  }

  const Scalar scale = static_cast<Scalar>(100000.0) / max_coeff;
  const size_t total = static_cast<size_t>(Size) * static_cast<size_t>(Size);
  for (size_t idx = 0; idx < total; ++idx) {
    cost[idx] *= scale;
  }
  return cost;
}

template <typename Scalar, int Dimension>
std::pair<std::vector<int>, std::vector<int>> solve_raw(const Scalar* cost) {
  constexpr int dim = Dimension;
  std::vector<int> row_ind(static_cast<size_t>(dim));
  std::vector<int> col_ind(static_cast<size_t>(dim));
  std::vector<Scalar> u(static_cast<size_t>(dim));
  std::vector<Scalar> v(static_cast<size_t>(dim));

  std::ignore =
      lapjv::dispatch<false, int, Scalar>(dim, cost, row_ind.data(), col_ind.data(), u.data(), v.data());
  return {row_ind, col_ind};
}

template <typename To, typename From, int Size>
std::unique_ptr<To[]> cast_cost_matrix(const From* src) {
  auto dst = std::make_unique<To[]>(static_cast<size_t>(Size) * static_cast<size_t>(Size));
  const size_t total = static_cast<size_t>(Size) * static_cast<size_t>(Size);
  for (size_t idx = 0; idx < total; ++idx) {
    dst[idx] = static_cast<To>(src[idx]);
  }
  return dst;
}

void expect_valid_permutation(const std::vector<int>& row_ind, const std::vector<int>& col_ind, int dim) {
  ASSERT_EQ(static_cast<int>(row_ind.size()), dim);
  ASSERT_EQ(static_cast<int>(col_ind.size()), dim);

  std::set<int> row_vals(row_ind.begin(), row_ind.end());
  std::set<int> col_vals(col_ind.begin(), col_ind.end());
  EXPECT_EQ(static_cast<int>(row_vals.size()), dim);
  EXPECT_EQ(static_cast<int>(col_vals.size()), dim);
}

void expect_matches_upstream_random_100(const std::vector<int>& row_ind, const std::vector<int>& col_ind) {
  constexpr std::array<int, 100> kExpectedRow{
      32, 51, 99, 77, 62, 1, 35, 69, 57, 42, 13, 24, 96, 26, 82, 52, 65, 6, 95, 7, 63, 47, 28, 45, 74,
      61, 34, 14, 94, 31, 25, 3, 71, 49, 58, 83, 91, 93, 23, 98, 36, 40, 4, 97, 21, 92, 89, 90, 29, 46,
      79, 2, 76, 84, 72, 64, 33, 37, 41, 15, 59, 85, 70, 78, 81, 20, 18, 30, 8, 66, 38, 87, 44, 67, 68,
      39, 86, 54, 11, 50, 16, 17, 56, 0, 5, 80, 10, 48, 60, 73, 53, 75, 55, 19, 22, 12, 9, 88, 43, 27,
  };
  constexpr std::array<int, 100> kExpectedCol{
      83, 5, 51, 31, 42, 84, 17, 19, 68, 96, 86, 78, 95, 10, 27, 59, 80, 81, 66, 93, 65, 44, 94, 38, 11,
      30, 13, 99, 22, 48, 67, 29, 0, 56, 26, 6, 40, 57, 70, 75, 41, 58, 9, 98, 72, 23, 49, 21, 87, 33,
      79, 1, 15, 90, 77, 92, 82, 8, 34, 60, 88, 25, 4, 20, 55, 16, 69, 73, 74, 7, 62, 32, 54, 89, 24,
      91, 52, 3, 63, 50, 85, 64, 14, 35, 53, 61, 76, 71, 97, 46, 47, 36, 45, 37, 28, 18, 12, 43, 39, 2,
  };

  ASSERT_EQ(row_ind.size(), kExpectedRow.size());
  ASSERT_EQ(col_ind.size(), kExpectedCol.size());
  for (size_t i = 0; i < kExpectedRow.size(); ++i) {
    EXPECT_EQ(row_ind[i], kExpectedRow[i]);
    EXPECT_EQ(col_ind[i], kExpectedCol[i]);
  }
}

}  // namespace

TEST(LapjvTests, Random100Float64MatchesUpstreamOriginal) {
  const auto cost64 = build_cost_matrix<double, 100>();
  const auto [row64, col64] = solve_raw<double, 100>(cost64.get());

  expect_valid_permutation(row64, col64, 100);
  expect_matches_upstream_random_100(row64, col64);
}

TEST(LapjvTests, Random100Float32MatchesUpstreamOriginal) {
  const auto cost64 = build_cost_matrix<double, 100>();
  const auto cost32 = cast_cost_matrix<float, double, 100>(cost64.get());
  const auto [row32, col32] = solve_raw<float, 100>(cost32.get());

  expect_valid_permutation(row32, col32, 100);
  expect_matches_upstream_random_100(row32, col32);
}

TEST(LapjvTests, Random1024DoubleAndFloatAgree) {
  const auto cost64 = build_cost_matrix<double, 1024>();
  const auto cost32 = cast_cost_matrix<float, double, 1024>(cost64.get());

  const auto [row64, col64] = solve_raw<double, 1024>(cost64.get());
  const auto [row32, col32] = solve_raw<float, 1024>(cost32.get());

  expect_valid_permutation(row64, col64, 1024);
  expect_valid_permutation(row32, col32, 1024);
  EXPECT_EQ(row64, row32);
  EXPECT_EQ(col64, col32);
}

}  // namespace lapjv::tests
