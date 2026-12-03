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

class Mesh
{
public:
    std::vector<Vertex> vertices;
    std::vector<uint32_t> indices;

    Mesh() = default;

    size_t vertexCount() const;
    size_t indexCount() const;
    size_t triangleCount() const;
    bool empty() const;

    Vertex &vertex(size_t i);
    const Vertex &vertex(size_t i) const;

    static void _bounds(const Mesh &m, AABB &out);
    static void _centroid(const Mesh &m, Vector3 &out);
    static void _transform(const Mesh &m, const Matrix4 &t, Mesh &out);
    static void _transform(const Mesh &m, const Matrix4 &t, const Matrix3 &normalMat, Mesh &out);
    static void _transform(const Mesh &m, const Transform &t, Mesh &out);
    static void _merge(const Mesh &a, const Mesh &b, Mesh &out);
    static void _computeNormals(Mesh &m);
    static void _computeSmoothNormals(Mesh &m);
    static void _flipWinding(Mesh &m);
    static void _reverse(Mesh &m);

    static AABB bounds(const Mesh &m);
    static Vector3 centroid(const Mesh &m);
    static Mesh transform(const Mesh &m, const Matrix4 &t);
    static Mesh transform(const Mesh &m, const Matrix4 &t, const Matrix3 &normalMat);
    static Mesh transform(const Mesh &m, const Transform &t);
    static Mesh merge(const Mesh &a, const Mesh &b);
    static Mesh reversed(const Mesh &m);

    AABB bounds() const;
    Vector3 centroid() const;
    Mesh transformed(const Matrix4 &t) const;
    Mesh transformed(const Matrix4 &t, const Matrix3 &normalMat) const;
    Mesh transformed(const Transform &t) const;
    Mesh merged(const Mesh &other) const;
    Mesh reversed() const;

    void computeNormals();
    void computeSmoothNormals();
    void flipWinding();
    void reverse();
};