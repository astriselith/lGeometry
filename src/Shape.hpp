#pragma once

#include "Hit.hpp"
#include "Mesh.hpp"
#include "Ray.hpp"
#include "macro.h"

#include <type_traits>

template <typename T> class Shape {
  static_assert(std::is_arithmetic_v<T>,
                "Shape<T> requires an arithmetic type");

public:
  virtual ~Shape() = default;

  virtual void _intersect(const Ray<T> &r, T &t, bool &out) const = 0;
  virtual void _trace(const Ray<T> &r, Hit<T> &out) const = 0;
  virtual void _mesh(Mesh<T> &out) const = 0;

  static bool intersect(const Ray<T> &r, const Shape<T> &s, T &t);
  static Hit<T> trace(const Ray<T> &r, const Shape<T> &s);
  static Mesh<T> mesh(const Shape<T> &s);

  bool intersect(const Ray<T> &r, T &t) const {
    inlining return Shape<T>::intersect(r, *this, t);
  }
  Hit<T> trace(const Ray<T> &r) const {
    inlining return Shape<T>::trace(r, *this);
  }
  Mesh<T> mesh() const { inlining return Shape<T>::mesh(*this); }
};

using ShapeF = Shape<float>;
using ShapeD = Shape<double>;

#include "Shape.tpp"
