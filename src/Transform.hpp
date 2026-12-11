#pragma once

#include "Matrix3.hpp"
#include "Matrix4.hpp"
#include "Quaternion.hpp"
#include "Vector3.hpp"
#include "macro.h"

#include <type_traits>

template <typename T> class Transform {
  static_assert(std::is_arithmetic_v<T>,
                "Transform<T> requires an arithmetic type");

public:
  Vector3<T> position;
  Quaternion<T> rotation;
  Vector3<T> scale;

  Transform() = default;
  Transform(const Vector3<T> &position_, const Quaternion<T> &rotation_,
            const Vector3<T> &scale_);

  static void _toMatrix4(const Transform<T> &t, Matrix4<T> &out);
  static void _toMatrix3(const Transform<T> &t, Matrix3<T> &out);
  static void _inverse(const Transform<T> &t, Transform<T> &out);
  static void _compose(const Transform<T> &parent, const Transform<T> &child,
                       Transform<T> &out);
  static void _blend(const Transform<T> &a, const Transform<T> &b, T t,
                     Transform<T> &out);
  static void _transformPoint(const Transform<T> &t, const Vector3<T> &p,
                              Vector3<T> &out);
  static void _transformDirection(const Transform<T> &t, const Vector3<T> &v,
                                  Vector3<T> &out);
  static void _transformNormal(const Transform<T> &t, const Vector3<T> &n,
                               Vector3<T> &out);
  static void _lookAt(const Vector3<T> &eye, const Vector3<T> &target,
                      const Vector3<T> &up, Transform<T> &out);
  static void _fromMatrix4(const Matrix4<T> &m, Transform<T> &out);

  static Matrix4<T> toMatrix4(const Transform<T> &t);
  static Matrix3<T> toMatrix3(const Transform<T> &t);
  static Transform<T> inverse(const Transform<T> &t);
  static Transform<T> compose(const Transform<T> &parent,
                              const Transform<T> &child);
  static Transform<T> blend(const Transform<T> &a, const Transform<T> &b, T t);
  static Vector3<T> transformPoint(const Transform<T> &t, const Vector3<T> &p);
  static Vector3<T> transformDirection(const Transform<T> &t,
                                       const Vector3<T> &v);
  static Vector3<T> transformNormal(const Transform<T> &t, const Vector3<T> &n);
  static Transform<T> lookAt(const Vector3<T> &eye, const Vector3<T> &target,
                             const Vector3<T> &up);
  static Transform<T> fromMatrix4(const Matrix4<T> &m);

  static Transform<T> identity();

  Matrix4<T> toMatrix4() const {
    inlining return Transform<T>::toMatrix4(*this);
  }
  Matrix3<T> toMatrix3() const {
    inlining return Transform<T>::toMatrix3(*this);
  }
  Transform<T> inverse() const { inlining return Transform<T>::inverse(*this); }
  Transform<T> blend(const Transform<T> &other, T t) const {
    inlining return Transform<T>::blend(*this, other, t);
  }
  Transform<T> composedWith(const Transform<T> &child) const {
    inlining return Transform<T>::compose(*this, child);
  }
  Transform<T> composedInto(const Transform<T> &parent) const {
    inlining return Transform<T>::compose(parent, *this);
  }
  Vector3<T> transformPoint(const Vector3<T> &p) const {
    inlining return Transform<T>::transformPoint(*this, p);
  }
  Vector3<T> transformDirection(const Vector3<T> &v) const {
    inlining return Transform<T>::transformDirection(*this, v);
  }
  Vector3<T> transformNormal(const Vector3<T> &n) const {
    inlining return Transform<T>::transformNormal(*this, n);
  }

  Transform<T> &translate(const Vector3<T> &v);
  Transform<T> &rotate(const Quaternion<T> &q);
  Transform<T> &scaleBy(const Vector3<T> &s);

  bool operator==(const Transform<T> &o) const;
  bool operator!=(const Transform<T> &o) const;
};

using TransformF = Transform<float>;
using TransformD = Transform<double>;

#include "Transform.tpp"
