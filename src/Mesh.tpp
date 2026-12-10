#pragma once

#include "Mesh.hpp"


template <typename T>
size_t Mesh<T>::vertexCount() const { return vertices.size(); }
template <typename T>
size_t Mesh<T>::indexCount() const { return indices.size(); }
template <typename T>
size_t Mesh<T>::triangleCount() const { return indices.size() / 3; }
template <typename T>
bool Mesh<T>::empty() const { return vertices.empty() || indices.empty(); }

template <typename T>
Vertex<T> &Mesh<T>::vertex(size_t i) { return vertices[i]; }
template <typename T>
const Vertex<T> &Mesh<T>::vertex(size_t i) const { return vertices[i]; }

template <typename T>
void Mesh<T>::_bounds(const Mesh<T> &m, AABB<T> &out)
{
    AABB<T>::_empty(out);
    for (const auto &v : m.vertices)
        AABB<T>::_expand(out, v.position, out);
}

template <typename T>
void Mesh<T>::_centroid(const Mesh<T> &m, Vector3<T> &out)
{
    out = Vector3<T>::zero();
    if (m.vertices.empty())
        return;
    for (const auto &v : m.vertices)
        out += v.position;
    out /= (T)m.vertices.size();
}

template <typename T>
void Mesh<T>::_transform(const Mesh<T> &m, const Matrix4<T> &t, Mesh<T> &out)
{
    Matrix3<T> M{
        t.m00, t.m01, t.m02,
        t.m10, t.m11, t.m12,
        t.m20, t.m21, t.m22};

    Matrix3<T> normalMat = Matrix3<T>::transpose(Matrix3<T>::inverse(M));
    _transform(m, t, normalMat, out);
}

template <typename T>
void Mesh<T>::_transform(const Mesh<T> &m, const Matrix4<T> &t, const Matrix3<T> &normalMat, Mesh<T> &out)
{
    out = m;
    for (auto &v : out.vertices)
    {
        v.position = t.transformPoint(v.position);
        v.normal = normalMat.transformNormal(v.normal);
    }
}

template <typename T>
void Mesh<T>::_transform(const Mesh<T> &m, const Transform<T> &t, Mesh<T> &out)
{
    Matrix4<T> mat = Transform<T>::toMatrix4(t);
    Matrix3<T> mat3 = Transform<T>::toMatrix3(t);
    _transform(m, mat, mat3, out);
}

template <typename T>
void Mesh<T>::_merge(const Mesh<T> &a, const Mesh<T> &b, Mesh<T> &out)
{
    out.vertices.clear();
    out.indices.clear();
    out.vertices.reserve(a.vertices.size() + b.vertices.size());
    out.indices.reserve(a.indices.size() + b.indices.size());

    out.vertices.insert(out.vertices.end(), a.vertices.begin(), a.vertices.end());
    out.indices.insert(out.indices.end(), a.indices.begin(), a.indices.end());

    uint32_t offset = (uint32_t)a.vertices.size();
    out.vertices.insert(out.vertices.end(), b.vertices.begin(), b.vertices.end());
    for (uint32_t i : b.indices)
        out.indices.push_back(i + offset);
}

template <typename T>
void Mesh<T>::_computeNormals(Mesh<T> &m)
{
    for (auto &v : m.vertices)
        v.normal = Vector3<T>::zero();

    for (size_t i = 0; i + 2 < m.indices.size(); i += 3)
    {
        Vertex<T> &a = m.vertices[m.indices[i + 0]];
        Vertex<T> &b = m.vertices[m.indices[i + 1]];
        Vertex<T> &c = m.vertices[m.indices[i + 2]];

        Vector3<T> n = Vector3<T>::cross(b.position - a.position, c.position - a.position);
        a.normal += n;
        b.normal += n;
        c.normal += n;
    }

    for (auto &v : m.vertices)
    {
        T len = v.normal.length();
        if (len > 0.0)
            v.normal /= len;
    }
}

template <typename T>
void Mesh<T>::_computeSmoothNormals(Mesh<T> &m)
{
    _computeNormals(m);
}

template <typename T>
void Mesh<T>::_flipWinding(Mesh<T> &m)
{
    for (size_t i = 0; i + 2 < m.indices.size(); i += 3)
    {
        uint32_t tmp = m.indices[i + 1];
        m.indices[i + 1] = m.indices[i + 2];
        m.indices[i + 2] = tmp;
    }
}

template <typename T>
void Mesh<T>::_reverse(Mesh<T> &m)
{
    _flipWinding(m);
    for (auto &v : m.vertices)
        v.normal = -v.normal;
}

template <typename T>
AABB<T> Mesh<T>::bounds(const Mesh<T> &m)
{
    AABB<T> out;
    Mesh<T>::_bounds(m, out);
    return out;
}
template <typename T>
Vector3<T> Mesh<T>::centroid(const Mesh<T> &m)
{
    Vector3<T> out;
    Mesh<T>::_centroid(m, out);
    return out;
}

template <typename T>
Mesh<T> Mesh<T>::transform(const Mesh<T> &m, const Matrix4<T> &t)
{
    Mesh<T> out;
    Mesh<T>::_transform(m, t, out);
    return out;
}

template <typename T>
Mesh<T> Mesh<T>::transform(const Mesh<T> &m, const Matrix4<T> &t, const Matrix3<T> &normalMat)
{
    Mesh<T> out;
    Mesh<T>::_transform(m, t, normalMat, out);
    return out;
}

template <typename T>
Mesh<T> Mesh<T>::transform(const Mesh<T> &m, const Transform<T> &t)
{
    Mesh<T> out;
    Mesh<T>::_transform(m, t, out);
    return out;
}

template <typename T>
Mesh<T> Mesh<T>::merge(const Mesh<T> &a, const Mesh<T> &b)
{
    Mesh<T> out;
    Mesh<T>::_merge(a, b, out);
    return out;
}

template <typename T>
Mesh<T> Mesh<T>::reversed(const Mesh<T> &m)
{
    Mesh<T> out = m;
    Mesh<T>::_reverse(out);
    return out;
}

template <typename T>
AABB<T> Mesh<T>::bounds() const { return Mesh<T>::bounds(*this); }
template <typename T>
Vector3<T> Mesh<T>::centroid() const { return Mesh<T>::centroid(*this); }

template <typename T>
Mesh<T> Mesh<T>::transformed(const Matrix4<T> &t) const { return Mesh<T>::transform(*this, t); }
template <typename T>
Mesh<T> Mesh<T>::transformed(const Matrix4<T> &t, const Matrix3<T> &normalMat) const { return Mesh<T>::transform(*this, t, normalMat); }
template <typename T>
Mesh<T> Mesh<T>::transformed(const Transform<T> &t) const { return Mesh<T>::transform(*this, t); }
template <typename T>
Mesh<T> Mesh<T>::merged(const Mesh<T> &o) const { return Mesh<T>::merge(*this, o); }
template <typename T>
Mesh<T> Mesh<T>::reversed() const { return Mesh<T>::reversed(*this); }

template <typename T>
void Mesh<T>::computeNormals() { Mesh<T>::_computeNormals(*this); }
template <typename T>
void Mesh<T>::computeSmoothNormals() { Mesh<T>::_computeSmoothNormals(*this); }
template <typename T>
void Mesh<T>::flipWinding() { Mesh<T>::_flipWinding(*this); }
template <typename T>
void Mesh<T>::reverse() { Mesh<T>::_reverse(*this); }
