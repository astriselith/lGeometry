#pragma once

#include <vector>
#include <cstdint>
#include <cstddef>

#include "Vertex.hpp"
#include "AABB.hpp"
#include "Transform.hpp"
#include "Vector3.hpp"
#include "Matrix3.hpp"
#include "Matrix4.hpp"

#include <type_traits>

template <typename T>
class Mesh
{
    static_assert(std::is_arithmetic_v<T>, "Mesh<T> requires an arithmetic type");
public:
    std::vector<Vertex<T>> vertices;
    std::vector<uint32_t> indices;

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
    static void _transform(const Mesh<T> &m, const Matrix4<T> &t, const Matrix3<T> &normalMat, Mesh<T> &out);
    static void _transform(const Mesh<T> &m, const Transform<T> &t, Mesh<T> &out);
    static void _merge(const Mesh<T> &a, const Mesh<T> &b, Mesh<T> &out);
    static void _computeNormals(Mesh<T> &m);
    static void _computeSmoothNormals(Mesh<T> &m);
    static void _flipWinding(Mesh<T> &m);
    static void _reverse(Mesh<T> &m);

    static AABB<T> bounds(const Mesh<T> &m);
    static Vector3<T> centroid(const Mesh<T> &m);
    static Mesh<T> transform(const Mesh<T> &m, const Matrix4<T> &t);
    static Mesh<T> transform(const Mesh<T> &m, const Matrix4<T> &t, const Matrix3<T> &normalMat);
    static Mesh<T> transform(const Mesh<T> &m, const Transform<T> &t);
    static Mesh<T> merge(const Mesh<T> &a, const Mesh<T> &b);
    static Mesh<T> reversed(const Mesh<T> &m);

    AABB<T> bounds() const;
    Vector3<T> centroid() const;
    Mesh<T> transformed(const Matrix4<T> &t) const;
    Mesh<T> transformed(const Matrix4<T> &t, const Matrix3<T> &normalMat) const;
    Mesh<T> transformed(const Transform<T> &t) const;
    Mesh<T> merged(const Mesh<T> &other) const;
    Mesh<T> reversed() const;

    void computeNormals();
    void computeSmoothNormals();
    void flipWinding();
    void reverse();
};

using MeshF = Mesh<float>;
using MeshD = Mesh<double>;

#include "Mesh.tpp"
