#pragma once

#include "Shape.hpp"
#include "Vector3.hpp"
#include <type_traits>

template <typename T> class Plane : public Shape<T> {
  static_assert(std::is_arithmetic_v<T>,
                "Plane<T> requires an arithmetic type");

public:
  Vector3<T> normal;
  T d;

  Plane() = default;
  Plane(const Vector3<T> &normal_, T d_);

  static Plane<T> fromPointNormal(const Vector3<T> &point,
                                  const Vector3<T> &normal);
  static Plane<T> fromPoints(const Vector3<T> &a, const Vector3<T> &b,
                             const Vector3<T> &c);

  Plane<T> normalized() const;
  Plane<T> flipped() const;
  Vector3<T> pointOnPlane() const;
  T distance(const Vector3<T> &p) const;
  int side(const Vector3<T> &p) const;
  Vector3<T> project(const Vector3<T> &p) const;
  bool contains(const Vector3<T> &p) const;

  void _intersect(const Ray<T> &r, T &t, bool &out) const override;
  void _trace(const Ray<T> &r, Hit<T> &out) const override;
  void _mesh(Mesh<T> &out) const override;

  void _mesh(T size, int segments, Mesh<T> &out) const;
  Mesh<T> mesh(T size, int segments) const;

  bool operator==(const Plane<T> &o) const;
  bool operator!=(const Plane<T> &o) const;
};

using PlaneF = Plane<float>;
using PlaneD = Plane<double>;

#include "Plane.tpp"
