#pragma once

#include "Vector3.hpp"
#include "macro.h"
#include <cstddef>

#include <type_traits>

template <typename T> class AABB {
  static_assert(std::is_arithmetic_v<T>, "AABB<T> requires an arithmetic type");

public:
  Vector3<T> min;
  Vector3<T> max;

  AABB() = default;
  AABB(const Vector3<T> &min_, const Vector3<T> &max_);

  static void _empty(AABB<T> &out);
  static void _infinite(AABB<T> &out);
  static void _fromCenterExtents(const Vector3<T> &c, const Vector3<T> &e,
                                 AABB<T> &out);
  static void _fromPoints(const Vector3<T> *pts, size_t count, AABB<T> &out);

  static void _center(const AABB<T> &b, Vector3<T> &out);
  static void _extents(const AABB<T> &b, Vector3<T> &out);
  static void _size(const AABB<T> &b, Vector3<T> &out);
  static void _volume(const AABB<T> &b, T &out);

  static void _expand(const AABB<T> &b, const Vector3<T> &p, AABB<T> &out);
  static void _expand(const AABB<T> &b, const AABB<T> &o, AABB<T> &out);
  static void _merge(const AABB<T> &a, const AABB<T> &b, AABB<T> &out);

  static void _contains(const AABB<T> &b, const Vector3<T> &p, bool &out);
  static void _contains(const AABB<T> &b, const AABB<T> &o, bool &out);
  static void _intersects(const AABB<T> &a, const AABB<T> &b, bool &out);

  static void _closestPoint(const AABB<T> &b, const Vector3<T> &p,
                            Vector3<T> &out);
  static void _distanceSquared(const AABB<T> &b, const Vector3<T> &p, T &out);
  static void _distance(const AABB<T> &b, const Vector3<T> &p, T &out);

  static void _corner(const AABB<T> &b, int i, Vector3<T> &out);

  static AABB<T> empty();
  static AABB<T> infinite();
  static AABB<T> fromCenterExtents(const Vector3<T> &c, const Vector3<T> &e);
  static AABB<T> fromPoints(const Vector3<T> *pts, size_t count);

  static Vector3<T> center(const AABB<T> &b);
  static Vector3<T> extents(const AABB<T> &b);
  static Vector3<T> size(const AABB<T> &b);
  static T volume(const AABB<T> &b);

  static AABB<T> expanded(const AABB<T> &b, const Vector3<T> &p);
  static AABB<T> expanded(const AABB<T> &b, const AABB<T> &o);
  static AABB<T> merged(const AABB<T> &a, const AABB<T> &b);

  static bool contains(const AABB<T> &b, const Vector3<T> &p);
  static bool contains(const AABB<T> &b, const AABB<T> &o);
  static bool intersects(const AABB<T> &a, const AABB<T> &b);

  static Vector3<T> closestPoint(const AABB<T> &b, const Vector3<T> &p);
  static T distanceSquared(const AABB<T> &b, const Vector3<T> &p);
  static T distance(const AABB<T> &b, const Vector3<T> &p);

  static Vector3<T> corner(const AABB<T> &b, int i);

  Vector3<T> center() const { inlining return AABB<T>::center(*this); }
  Vector3<T> extents() const { inlining return AABB<T>::extents(*this); }
  Vector3<T> size() const { inlining return AABB<T>::size(*this); }
  T volume() const { inlining return AABB<T>::volume(*this); }

  AABB<T> expanded(const Vector3<T> &p) const {
    inlining return AABB<T>::expanded(*this, p);
  }
  AABB<T> expanded(const AABB<T> &o) const {
    inlining return AABB<T>::expanded(*this, o);
  }
  AABB<T> merged(const AABB<T> &o) const {
    inlining return AABB<T>::merged(*this, o);
  }

  bool contains(const Vector3<T> &p) const {
    inlining return AABB<T>::contains(*this, p);
  }
  bool contains(const AABB<T> &o) const {
    inlining return AABB<T>::contains(*this, o);
  }
  bool intersects(const AABB<T> &o) const {
    inlining return AABB<T>::intersects(*this, o);
  }

  Vector3<T> closestPoint(const Vector3<T> &p) const {
    inlining return AABB<T>::closestPoint(*this, p);
  }
  T distanceSquared(const Vector3<T> &p) const {
    inlining return AABB<T>::distanceSquared(*this, p);
  }
  T distance(const Vector3<T> &p) const {
    inlining return AABB<T>::distance(*this, p);
  }

  Vector3<T> corner(int i) const { inlining return AABB<T>::corner(*this, i); }

  bool operator==(const AABB<T> &o) const;
  bool operator!=(const AABB<T> &o) const;
};

using AABBF = AABB<float>;
using AABBD = AABB<double>;

#include "AABB.tpp"
