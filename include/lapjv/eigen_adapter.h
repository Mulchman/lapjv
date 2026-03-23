#pragma once

#include <type_traits>
#include <vector>

#include "Eigen/Dense"  // IWYU pragma: keep
#include "lapjv/lap.h"

namespace lapjv {

struct EigenAssignmentResult {
  Eigen::VectorXi row_ind;
  Eigen::VectorXi col_ind;
  double cost = 0.0;
};

template <bool Verbose, typename Scalar, int Dimension>
requires(Dimension > 0)
inline EigenAssignmentResult solve_eigen(
    const Eigen::Matrix<Scalar, Dimension, Dimension, Eigen::RowMajor>& cost_matrix) {

  static_assert(
      Dimension != Eigen::Dynamic,
      "solve_eigen requires a compile-time fixed matrix dimension (Eigen::Dynamic is not supported).");
  static_assert(
      std::is_same_v<Scalar, float> || std::is_same_v<Scalar, double>,
      "solve_eigen only supports float and double row-major matrices.");

  constexpr int dim = Dimension;
  EigenAssignmentResult result;
  result.row_ind.resize(dim);
  result.col_ind.resize(dim);

  std::vector<Scalar> u(static_cast<size_t>(dim));
  std::vector<Scalar> v(static_cast<size_t>(dim));

  result.cost = static_cast<double>(dispatch<Verbose, int, Scalar>(
      dim, cost_matrix.data(), result.row_ind.data(), result.col_ind.data(), u.data(), v.data()));

  return result;
}

template <bool Verbose, int Dimension>
requires(Dimension > 0)
inline EigenAssignmentResult solve_eigen(
    const Eigen::Matrix<float, Dimension, Dimension, Eigen::RowMajor>& cost_matrix) {
  return solve_eigen<Verbose, float, Dimension>(cost_matrix);
}

template <bool Verbose, int Dimension>
requires(Dimension > 0)
inline EigenAssignmentResult solve_eigen(
    const Eigen::Matrix<double, Dimension, Dimension, Eigen::RowMajor>& cost_matrix) {
  return solve_eigen<Verbose, double, Dimension>(cost_matrix);
}

}  // namespace lapjv
