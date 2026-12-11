#pragma once

#include "macro.h"
#include <cstddef>
#include <cstdint>
#include <vector>

#include "AABB.hpp"
#include "Matrix3.hpp"
#include "Matrix4.hpp"
#include "Transform.hpp"
#include "Vector3.hpp"
#include "Vertex.hpp"
#include "VertexGroup.hpp"

#include <type_traits>

template <typename T> class Mesh {
  static_assert(std::is_arithmetic_v<T>, "Mesh<T> requires an arithmetic type");

public:
  std::vector<Vertex<T>> vertices;
  std::vector<uint32_t> indices;
  std::vector<VertexGroup<T>> vertexGroups;

  Mesh() = default;

  size_t vertexCount() const;
  size_t indexCount() const;
  size_t triangleCount() const;
  bool empty() const;

  Vertex<T> &vertex(size_t i);
  const Vertex<T> &vertex(size_t i) const;

  static void _bounds(const Mesh<T> &m, AABB<T> &out);
  static void _centroid(const Mesh<T> &m, Vector3<T> &out);
  static void _transform(const Mesh<T> &m, const Matrix4<T> &t, Mesh<T> &out);
  static void _transform(const Mesh<T> &m, const Matrix4<T> &t,
                         const Matrix3<T> &normalMat, Mesh<T> &out);
  static void _transform(const Mesh<T> &m, const Transform<T> &t, Mesh<T> &out);
  static void _merge(const Mesh<T> &a, const Mesh<T> &b, Mesh<T> &out);
  static void _computeNormals(Mesh<T> &m);
  static void _computeSmoothNormals(Mesh<T> &m);
  static void _flipWinding(Mesh<T> &m);
  static void _reverse(Mesh<T> &m);

  static AABB<T> bounds(const Mesh<T> &m);
  static Vector3<T> centroid(const Mesh<T> &m);
  static Mesh<T> transform(const Mesh<T> &m, const Matrix4<T> &t);
  static Mesh<T> transform(const Mesh<T> &m, const Matrix4<T> &t,
                           const Matrix3<T> &normalMat);
  static Mesh<T> transform(const Mesh<T> &m, const Transform<T> &t);
  static Mesh<T> merge(const Mesh<T> &a, const Mesh<T> &b);
  static Mesh<T> reversed(const Mesh<T> &m);

  AABB<T> bounds() const { inlining return Mesh<T>::bounds(*this); }
  Vector3<T> centroid() const { inlining return Mesh<T>::centroid(*this); }
  Mesh<T> transformed(const Matrix4<T> &t) const {
    inlining return Mesh<T>::transform(*this, t);
  }
  Mesh<T> transformed(const Matrix4<T> &t, const Matrix3<T> &normalMat) const {
    inlining return Mesh<T>::transform(*this, t, normalMat);
  }
  Mesh<T> transformed(const Transform<T> &t) const {
    inlining return Mesh<T>::transform(*this, t);
  }
  Mesh<T> merged(const Mesh<T> &o) const {
    inlining return Mesh<T>::merge(*this, o);
  }
  Mesh<T> reversed() const { inlining return Mesh<T>::reversed(*this); }

  void computeNormals() { inlining Mesh<T>::_computeNormals(*this); }
  void computeSmoothNormals() {
    inlining Mesh<T>::_computeSmoothNormals(*this);
  }
  void flipWinding() { inlining Mesh<T>::_flipWinding(*this); }
  void reverse() { inlining Mesh<T>::_reverse(*this); }
};

using MeshF = Mesh<float>;
using MeshD = Mesh<double>;

#include "Mesh.tpp"
