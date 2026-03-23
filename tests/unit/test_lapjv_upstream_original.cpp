#include <cmath>
#include <cstddef>
#include <random>
#include <set>
#include <vector>

#include "Eigen/Dense"  // NOLINT
#include "gtest/gtest.h"
#include "lapjv/eigen_adapter.h"
#include "lapjv/lap.h"

namespace lapjv::tests {

namespace {

template <typename Scalar>
Eigen::Matrix<Scalar, Eigen::Dynamic, Eigen::Dynamic, Eigen::RowMajor> build_cost_matrix(int size) {
  // Keep deterministic test inputs for stable result comparison.
  // NOLINTNEXTLINE
  std::mt19937 rng(777);
  std::uniform_real_distribution<Scalar> dist(static_cast<Scalar>(0.0), static_cast<Scalar>(1.0));

  Eigen::Matrix<Scalar, Eigen::Dynamic, 2, Eigen::RowMajor> dots(size, 2);
  for (int i = 0; i < size; ++i) {
    dots(i, 0) = dist(rng);
    dots(i, 1) = dist(rng);
  }

  const int side = static_cast<int>(std::sqrt(static_cast<double>(size)));
  Eigen::Matrix<Scalar, Eigen::Dynamic, 2, Eigen::RowMajor> grid(size, 2);
  int idx = 0;
  for (int y = 0; y < side; ++y) {
    for (int x = 0; x < side; ++x) {
      grid(idx, 0) = static_cast<Scalar>(x) / static_cast<Scalar>(side - 1);
      grid(idx, 1) = static_cast<Scalar>(y) / static_cast<Scalar>(side - 1);
      ++idx;
    }
  }

  Eigen::Matrix<Scalar, Eigen::Dynamic, Eigen::Dynamic, Eigen::RowMajor> cost(size, size);
  for (int i = 0; i < size; ++i) {
    for (int j = 0; j < size; ++j) {
      const Scalar dx = dots(i, 0) - grid(j, 0);
      const Scalar dy = dots(i, 1) - grid(j, 1);
      cost(i, j) = dx * dx + dy * dy;
    }
  }

  const Scalar scale = static_cast<Scalar>(100000.0) / cost.maxCoeff();
  cost *= scale;
  return cost;
}

template <typename Scalar>
std::pair<std::vector<int>, std::vector<int>> solve_raw(
    const Eigen::Matrix<Scalar, Eigen::Dynamic, Eigen::Dynamic, Eigen::RowMajor>& cost,
    bool disable_avx2 = false) {
  const int dim = static_cast<int>(cost.rows());
  std::vector<int> row_ind(static_cast<size_t>(dim));
  std::vector<int> col_ind(static_cast<size_t>(dim));
  std::vector<Scalar> u(static_cast<size_t>(dim));
  std::vector<Scalar> v(static_cast<size_t>(dim));

  (void)lapjv::dispatch<int, Scalar>(
      dim, cost.data(), false, row_ind.data(), col_ind.data(), u.data(), v.data(), disable_avx2);
  return {row_ind, col_ind};
}

void expect_valid_permutation(const std::vector<int>& row_ind, const std::vector<int>& col_ind, int dim) {
  ASSERT_EQ(static_cast<int>(row_ind.size()), dim);
  ASSERT_EQ(static_cast<int>(col_ind.size()), dim);

  std::set<int> row_vals(row_ind.begin(), row_ind.end());
  std::set<int> col_vals(col_ind.begin(), col_ind.end());
  EXPECT_EQ(static_cast<int>(row_vals.size()), dim);
  EXPECT_EQ(static_cast<int>(col_vals.size()), dim);
}

}  // namespace

TEST(LapjvTests, Random100Float64AndFloat32Agree) {
  const auto cost64 = build_cost_matrix<double>(100);
  const auto cost32 = cost64.cast<float>();

  const auto [row64, col64] = solve_raw<double>(cost64);
  const auto [row32, col32] = solve_raw<float>(cost32);

  expect_valid_permutation(row64, col64, 100);
  expect_valid_permutation(row32, col32, 100);
  EXPECT_EQ(row64, row32);
  EXPECT_EQ(col64, col32);
}

TEST(LapjvTests, Random1024DoubleAndFloatAgree) {
  const auto cost64 = build_cost_matrix<double>(1024);
  const auto cost32 = cost64.cast<float>();

  const auto [row64, col64] = solve_raw<double>(cost64);
  const auto [row32, col32] = solve_raw<float>(cost32);

  expect_valid_permutation(row64, col64, 1024);
  expect_valid_permutation(row32, col32, 1024);
  EXPECT_EQ(row64, row32);
  EXPECT_EQ(col64, col32);
}

TEST(LapjvTests, EigenAdapterSmokeTest) {
  const auto cost32 = build_cost_matrix<float>(100);
  const auto cost64 = build_cost_matrix<double>(100);

  const auto result32 = lapjv::solve_eigen(cost32);
  const auto result64 = lapjv::solve_eigen(cost64);

  expect_valid_permutation(
      std::vector<int>(result32.row_ind.data(), result32.row_ind.data() + result32.row_ind.size()),
      std::vector<int>(result32.col_ind.data(), result32.col_ind.data() + result32.col_ind.size()),
      100);
  expect_valid_permutation(
      std::vector<int>(result64.row_ind.data(), result64.row_ind.data() + result64.row_ind.size()),
      std::vector<int>(result64.col_ind.data(), result64.col_ind.data() + result64.col_ind.size()),
      100);
}

}  // namespace lapjv::tests
