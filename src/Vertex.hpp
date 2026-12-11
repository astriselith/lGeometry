#pragma once

#include "Vector2.hpp"
#include "Vector3.hpp"
#include "macro.h"

#include <type_traits>

template <typename T> class Vertex {
  static_assert(std::is_arithmetic_v<T>,
                "Vertex<T> requires an arithmetic type");

public:
  Vector3<T> position;
  Vector3<T> normal;
  Vector2<T> uv;
  Vector3<T> color;

  Vertex() = default;
  Vertex(const Vector3<T> &position_, const Vector3<T> &normal_,
         const Vector2<T> &uv_, const Vector3<T> &color_);

  static void _sum(const Vertex<T> &a, const Vertex<T> &b, Vertex<T> &out);
  static void _sub(const Vertex<T> &a, const Vertex<T> &b, Vertex<T> &out);
  static void _mul(const Vertex<T> &a, T s, Vertex<T> &out);
  static void _div(const Vertex<T> &a, T s, Vertex<T> &out);
  static void _neg(const Vertex<T> &a, Vertex<T> &out);
  static void _lerp(const Vertex<T> &a, const Vertex<T> &b, T t,
                    Vertex<T> &out);
  static void _min(const Vertex<T> &a, const Vertex<T> &b, Vertex<T> &out);
  static void _max(const Vertex<T> &a, const Vertex<T> &b, Vertex<T> &out);

  static void _dot(const Vertex<T> &a, const Vertex<T> &b, T &out);
  static void _lengthSquared(const Vertex<T> &v, T &out);
  static void _length(const Vertex<T> &v, T &out);
  static void _distanceSquared(const Vertex<T> &a, const Vertex<T> &b, T &out);
  static void _distance(const Vertex<T> &a, const Vertex<T> &b, T &out);

  static Vertex<T> sum(const Vertex<T> &a, const Vertex<T> &b);
  static Vertex<T> sub(const Vertex<T> &a, const Vertex<T> &b);
  static Vertex<T> mul(const Vertex<T> &a, T s);
  static Vertex<T> div(const Vertex<T> &a, T s);
  static Vertex<T> neg(const Vertex<T> &a);
  static Vertex<T> lerp(const Vertex<T> &a, const Vertex<T> &b, T t);
  static Vertex<T> min(const Vertex<T> &a, const Vertex<T> &b);
  static Vertex<T> max(const Vertex<T> &a, const Vertex<T> &b);

  static T dot(const Vertex<T> &a, const Vertex<T> &b);
  static T lengthSquared(const Vertex<T> &v);
  static T length(const Vertex<T> &v);
  static T distanceSquared(const Vertex<T> &a, const Vertex<T> &b);
  static T distance(const Vertex<T> &a, const Vertex<T> &b);

  static Vertex<T> zero();
  static Vertex<T> one();

  Vertex<T> sum(const Vertex<T> &o) const {
    inlining return Vertex<T>::sum(*this, o);
  }
  Vertex<T> sub(const Vertex<T> &o) const {
    inlining return Vertex<T>::sub(*this, o);
  }
  Vertex<T> mul(T s) const { inlining return Vertex<T>::mul(*this, s); }
  Vertex<T> div(T s) const { inlining return Vertex<T>::div(*this, s); }
  Vertex<T> neg() const { inlining return Vertex<T>::neg(*this); }
  Vertex<T> lerp(const Vertex<T> &o, T t) const {
    inlining return Vertex<T>::lerp(*this, o, t);
  }
  Vertex<T> min(const Vertex<T> &o) const {
    inlining return Vertex<T>::min(*this, o);
  }
  Vertex<T> max(const Vertex<T> &o) const {
    inlining return Vertex<T>::max(*this, o);
  }

  T dot(const Vertex<T> &o) const { inlining return Vertex<T>::dot(*this, o); }
  T lengthSquared() const { inlining return Vertex<T>::lengthSquared(*this); }
  T length() const { inlining return Vertex<T>::length(*this); }
  T distanceSquared(const Vertex<T> &o) const {
    inlining return Vertex<T>::distanceSquared(*this, o);
  }
  T distance(const Vertex<T> &o) const {
    inlining return Vertex<T>::distance(*this, o);
  }

  Vertex<T> operator+(const Vertex<T> &o) const {
    inlining return Vertex<T>::sum(*this, o);
  }
  Vertex<T> operator-(const Vertex<T> &o) const {
    inlining return Vertex<T>::sub(*this, o);
  }
  Vertex<T> operator*(T s) const { inlining return Vertex<T>::mul(*this, s); }
  Vertex<T> operator/(T s) const { inlining return Vertex<T>::div(*this, s); }
  Vertex<T> operator-() const { inlining return Vertex<T>::neg(*this); }

  Vertex<T> &operator+=(const Vertex<T> &o) {
    inlining Vertex<T>::_sum(*this, o, *this);
    return *this;
  }
  Vertex<T> &operator-=(const Vertex<T> &o) {
    inlining Vertex<T>::_sub(*this, o, *this);
    return *this;
  }
  Vertex<T> &operator*=(T s) {
    inlining Vertex<T>::_mul(*this, s, *this);
    return *this;
  }
  Vertex<T> &operator/=(T s) {
    inlining Vertex<T>::_div(*this, s, *this);
    return *this;
  }

  bool operator==(const Vertex<T> &o) const;
  bool operator!=(const Vertex<T> &o) const;
};

using VertexF = Vertex<float>;
using VertexD = Vertex<double>;

#include "Vertex.tpp"
