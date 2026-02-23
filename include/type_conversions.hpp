// Copyright 2022 HX. All Rights Reserved.
// Author:  Zilong Zhao (zilong.zhao@rhino.auto)

// Eigen default Eigen::RowMajor
#pragma once
#include <Eigen/Core>
#include <Eigen/Dense>
#include <Eigen/StdVector>
namespace hx_slam {
namespace kinematics {

template <typename T, int D1, int D2>
void matTo1dArray(const Eigen::Matrix<T, D1, D2>& mat, T* array) {
  const int rows = mat.rows();
  const int cols = mat.cols();
  int offset = 0;
  for (int i = 0; i < rows; ++i) {
    for (int j = 0; j < cols; ++j) {
      array[offset + j] = mat(i, j);
    }
    offset += cols;
  }
}

template <typename T, int D1, int D2>
void arrayToMat(const T* array, Eigen::Matrix<T, D1, D2>& mat) {
  const int rows = mat.rows();
  const int cols = mat.cols();
  int offset = 0;
  for (int i = 0; i < rows; ++i) {
    for (int j = 0; j < cols; ++j) {
      mat(i, j) = array[offset + j];
    }
    offset += cols;
  }
}

}  // namespace kinematics
}  // namespace hx_slam