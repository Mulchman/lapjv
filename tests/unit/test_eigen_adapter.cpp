#include <cmath>
#include <concepts>
#include <random>
#include <set>
#include <vector>

#include "Eigen/Dense"  // IWYU pragma: keep
#include "gtest/gtest.h"
#include "lapjv/eigen_adapter.h"

namespace lapjv::tests {

namespace {

template <typename MatrixT>
concept SolveEigenAccepted = requires(const MatrixT& matrix) {
  { lapjv::solve_eigen<false>(matrix) } -> std::same_as<lapjv::EigenAssignmentResult>;
  { lapjv::solve_eigen<true>(matrix) } -> std::same_as<lapjv::EigenAssignmentResult>;
};

static_assert(
    !SolveEigenAccepted<Eigen::Matrix<float, Eigen::Dynamic, Eigen::Dynamic, Eigen::RowMajor>>);
static_assert(
    !SolveEigenAccepted<Eigen::Matrix<double, Eigen::Dynamic, Eigen::Dynamic, Eigen::RowMajor>>);

template <typename Scalar, int Size>
Eigen::Matrix<Scalar, Size, Size, Eigen::RowMajor> build_cost_matrix() {
  // Keep deterministic test inputs for stable result comparison.
  // NOLINTNEXTLINE
  std::mt19937 rng(777);
  std::uniform_real_distribution<Scalar> dist(static_cast<Scalar>(0.0), static_cast<Scalar>(1.0));

  Eigen::Matrix<Scalar, Size, 2, Eigen::RowMajor> dots;
  for (int i = 0; i < Size; ++i) {
    dots(i, 0) = dist(rng);
    dots(i, 1) = dist(rng);
  }

  const int side = static_cast<int>(std::sqrt(static_cast<double>(Size)));
  Eigen::Matrix<Scalar, Size, 2, Eigen::RowMajor> grid;
  int idx = 0;
  for (int y = 0; y < side; ++y) {
    for (int x = 0; x < side; ++x) {
      grid(idx, 0) = static_cast<Scalar>(x) / static_cast<Scalar>(side - 1);
      grid(idx, 1) = static_cast<Scalar>(y) / static_cast<Scalar>(side - 1);
      ++idx;
    }
  }

  Eigen::Matrix<Scalar, Size, Size, Eigen::RowMajor> cost;
  for (int i = 0; i < Size; ++i) {
    for (int j = 0; j < Size; ++j) {
      const Scalar dx = dots(i, 0) - grid(j, 0);
      const Scalar dy = dots(i, 1) - grid(j, 1);
      cost(i, j) = dx * dx + dy * dy;
    }
  }

  const Scalar scale = static_cast<Scalar>(100000.0) / cost.maxCoeff();
  cost *= scale;
  return cost;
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

TEST(EigenAdapterTests, SolveEigenNonVerboseSmokeTest) {
  const auto cost32 = build_cost_matrix<float, 100>();
  const auto cost64 = build_cost_matrix<double, 100>();

  const auto result32 = lapjv::solve_eigen<false>(cost32);
  const auto result64 = lapjv::solve_eigen<false>(cost64);

  expect_valid_permutation(
      std::vector<int>(result32.row_ind.data(), result32.row_ind.data() + result32.row_ind.size()),
      std::vector<int>(result32.col_ind.data(), result32.col_ind.data() + result32.col_ind.size()),
      100);
  expect_valid_permutation(
      std::vector<int>(result64.row_ind.data(), result64.row_ind.data() + result64.row_ind.size()),
      std::vector<int>(result64.col_ind.data(), result64.col_ind.data() + result64.col_ind.size()),
      100);
}

TEST(EigenAdapterTests, SolveEigenVerboseSmokeTest) {
  const auto cost32 = build_cost_matrix<float, 100>();
  const auto cost64 = build_cost_matrix<double, 100>();

  const auto result32 = lapjv::solve_eigen<true>(cost32);
  const auto result64 = lapjv::solve_eigen<true>(cost64);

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
