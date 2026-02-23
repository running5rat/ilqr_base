// Copyright 2022 HX. All Rights Reserved.
// Author:  Zilong Zhao (zilong.zhao@rhino.auto)

#pragma once

#include <Eigen/Core>
#include <Eigen/Dense>
#include <Eigen/StdVector>

namespace slt_plan {
namespace kinematics {

template <typename T, int D>
using Vector = Eigen::Matrix<T, D, 1>;
template <typename T, int D>
using Matrix = Eigen::Matrix<T, D, D>;

template <typename T>
using Vector1 = Vector<T, 1>;
template <typename T>
using Vector2 = Vector<T, 2>;
template <typename T>
using Vector3 = Vector<T, 3>;
template <typename T>
using Vector4 = Vector<T, 4>;
template <typename T>
using Vector5 = Vector<T, 5>;
template <typename T>
using Vector6 = Vector<T, 6>;

template <typename T>
using Matrix2 = Matrix<T, 2>;
template <typename T>
using Matrix3 = Matrix<T, 3>;
template <typename T>
using Matrix4 = Matrix<T, 4>;
template <typename T>
using Matrix5 = Matrix<T, 5>;
template <typename T>
using Matrix6 = Matrix<T, 6>;

// Types for vectors.
using Vector1f = Vector1<float>;
using Vector2f = Vector2<float>;
using Vector3f = Vector3<float>;
using Vector4f = Vector4<float>;
using Vector5f = Vector5<float>;
using Vector6f = Vector6<float>;
using Vector1d = Vector1<double>;
using Vector2d = Vector2<double>;
using Vector3d = Vector3<double>;
using Vector4d = Vector4<double>;
using Vector5d = Vector5<double>;
using Vector6d = Vector6<double>;

// Types for matrices.
using Matrix2f = Matrix2<float>;
using Matrix3f = Matrix3<float>;
using Matrix4f = Matrix4<float>;
using Matrix5f = Matrix5<float>;
using Matrix6f = Matrix6<float>;
using Matrix2d = Matrix2<double>;
using Matrix3d = Matrix3<double>;
using Matrix4d = Matrix4<double>;
using Matrix5d = Matrix5<double>;
using Matrix6d = Matrix6<double>;

// Conversion function
template <typename T, int D1, int D2>
void matTo1dArray(const Eigen::Matrix<T, D1, D2>& mat, T* array);

template <typename T, int D1, int D2>
void arrayToMat(const T* array, Eigen::Matrix<T, D1, D2>& mat);
}  // namespace kinematics
}  // namespace slt_plan

#include "include/type_conversions.hpp"