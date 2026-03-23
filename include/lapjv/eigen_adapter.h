#pragma once

#include <stdexcept>
#include <type_traits>
#include <vector>

#include <Eigen/Core>

#include "lapjv/lap.h"

namespace lapjv {

using EigenMatrixXfRowMajor = Eigen::Matrix<float, Eigen::Dynamic, Eigen::Dynamic, Eigen::RowMajor>;
using EigenMatrixXdRowMajor = Eigen::Matrix<double, Eigen::Dynamic, Eigen::Dynamic, Eigen::RowMajor>;

struct EigenAssignmentResult {
  Eigen::VectorXi row_ind;
  Eigen::VectorXi col_ind;
  double cost = 0.0;
};

template <typename Scalar>
inline EigenAssignmentResult solve_eigen(
    const Eigen::Matrix<Scalar, Eigen::Dynamic, Eigen::Dynamic, Eigen::RowMajor>& cost_matrix,
    bool verbose = false,
    bool disable_avx2 = false) {
  static_assert(std::is_same_v<Scalar, float> || std::is_same_v<Scalar, double>,
                "solve_eigen only supports float and double row-major matrices.");

  if (cost_matrix.rows() != cost_matrix.cols()) {
    throw std::invalid_argument("cost_matrix must be square.");
  }

  const int dim = static_cast<int>(cost_matrix.rows());
  EigenAssignmentResult result;
  result.row_ind.resize(dim);
  result.col_ind.resize(dim);

  std::vector<Scalar> u(static_cast<size_t>(dim));
  std::vector<Scalar> v(static_cast<size_t>(dim));

  result.cost = static_cast<double>(dispatch<int, Scalar>(
      dim, cost_matrix.data(), verbose, result.row_ind.data(), result.col_ind.data(),
      u.data(), v.data(), disable_avx2));
  return result;
}

inline EigenAssignmentResult solve_eigen(const EigenMatrixXfRowMajor& cost_matrix,
                                         bool verbose = false,
                                         bool disable_avx2 = false) {
  return solve_eigen<float>(cost_matrix, verbose, disable_avx2);
}

inline EigenAssignmentResult solve_eigen(const EigenMatrixXdRowMajor& cost_matrix,
                                         bool verbose = false,
                                         bool disable_avx2 = false) {
  return solve_eigen<double>(cost_matrix, verbose, disable_avx2);
}

}  // namespace lapjv
