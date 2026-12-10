#pragma once

#include "Triangle.hpp"


template <typename T>
Triangle<T>::Triangle(const Vector3<T> &a_, const Vector3<T> &b_, const Vector3<T> &c_)
    : a(a_), b(b_), c(c_) {}

template <typename T>
Vector3<T> Triangle<T>::normalUnnormalized() const
{
    return Vector3<T>::cross(b - a, c - a);
}

template <typename T>
Vector3<T> Triangle<T>::normal() const
{
    Vector3<T> n = normalUnnormalized();
    T len = n.length();
    if (len > 0.0)
        return n / len;
    return Vector3<T>::zero();
}

template <typename T>
T Triangle<T>::area() const
{
    return normalUnnormalized().length() * 0.5;
}

template <typename T>
T Triangle<T>::perimeter() const
{
    return Vector3<T>::distance(a, b) + Vector3<T>::distance(b, c) + Vector3<T>::distance(c, a);
}

template <typename T>
Vector3<T> Triangle<T>::centroid() const
{
    return (a + b + c) / 3.0;
}

template <typename T>
Vector3<T> Triangle<T>::barycentric(const Vector3<T> &p) const
{
    Vector3<T> v0 = b - a;
    Vector3<T> v1 = c - a;
    Vector3<T> v2 = p - a;

    T d00 = Vector3<T>::dot(v0, v0);
    T d01 = Vector3<T>::dot(v0, v1);
    T d11 = Vector3<T>::dot(v1, v1);
    T d20 = Vector3<T>::dot(v2, v0);
    T d21 = Vector3<T>::dot(v2, v1);

    T denom = d00 * d11 - d01 * d01;
    if (denom == 0.0)
        return Vector3<T>::zero();

    T v = (d11 * d20 - d01 * d21) / denom;
    T w = (d00 * d21 - d01 * d20) / denom;
    T u = 1.0 - v - w;

    return Vector3<T>{u, v, w};
}

template <typename T>
bool Triangle<T>::contains(const Vector3<T> &p) const
{
    Vector3<T> bc = barycentric(p);
    const T eps = -1e-9;
    return bc.x >= eps && bc.y >= eps && bc.z >= eps;
}

template <typename T>
Vector3<T> Triangle<T>::closestPoint(const Vector3<T> &p) const
{
    Vector3<T> ab = b - a;
    Vector3<T> ac = c - a;
    Vector3<T> ap = p - a;

    T d1 = Vector3<T>::dot(ab, ap);
    T d2 = Vector3<T>::dot(ac, ap);
    if (d1 <= 0.0 && d2 <= 0.0)
        return a;

    Vector3<T> bp = p - b;
    T d3 = Vector3<T>::dot(ab, bp);
    T d4 = Vector3<T>::dot(ac, bp);
    if (d3 >= 0.0 && d4 <= d3)
        return b;

    T vc = d1 * d4 - d3 * d2;
    if (vc <= 0.0 && d1 >= 0.0 && d3 <= 0.0)
    {
        T v = d1 / (d1 - d3);
        return a + ab * v;
    }

    Vector3<T> cp = p - c;
    T d5 = Vector3<T>::dot(ab, cp);
    T d6 = Vector3<T>::dot(ac, cp);
    if (d6 >= 0.0 && d5 <= d6)
        return c;

    T vb = d5 * d2 - d1 * d6;
    if (vb <= 0.0 && d2 >= 0.0 && d6 <= 0.0)
    {
        T w = d2 / (d2 - d6);
        return a + ac * w;
    }

    T va = d3 * d6 - d5 * d4;
    if (va <= 0.0 && (d4 - d3) >= 0.0 && (d5 - d6) >= 0.0)
    {
        T w = (d4 - d3) / ((d4 - d3) + (d5 - d6));
        return b + (c - b) * w;
    }

    T denom = va + vb + vc;
    if (denom == 0.0)
        return a;

    T v = vb / denom;
    T w = vc / denom;
    return a + ab * v + ac * w;
}

template <typename T>
T Triangle<T>::distance(const Vector3<T> &p) const
{
    Vector3<T> c2 = closestPoint(p);
    return Vector3<T>::distance(p, c2);
}

template <typename T>
bool Triangle<T>::isDegenerate() const
{
    return normalUnnormalized().lengthSquared() < 1e-20;
}

template <typename T>
void Triangle<T>::_intersect(const Ray<T> &r, T &t, bool &out) const
{
    const T EPS = 1e-9;

    Vector3<T> e1 = b - a;
    Vector3<T> e2 = c - a;
    Vector3<T> pvec = Vector3<T>::cross(r.direction, e2);
    T det = Vector3<T>::dot(e1, pvec);

    if (Math::abs(det) < EPS)
    {
        out = false;
        t = 0.0;
        return;
    }

    T invDet = 1.0 / det;
    Vector3<T> tvec = r.origin - a;
    T u = Vector3<T>::dot(tvec, pvec) * invDet;

    if (u < 0.0 || u > 1.0)
    {
        out = false;
        t = 0.0;
        return;
    }

    Vector3<T> qvec = Vector3<T>::cross(tvec, e1);
    T v = Vector3<T>::dot(r.direction, qvec) * invDet;

    if (v < 0.0 || u + v > 1.0)
    {
        out = false;
        t = 0.0;
        return;
    }

    T tt = Vector3<T>::dot(e2, qvec) * invDet;

    if (tt < 0.0)
    {
        out = false;
        t = 0.0;
        return;
    }

    if (!r.withinMax(tt))
    {
        out = false;
        t = 0.0;
        return;
    }

    out = true;
    t = tt;
}

template <typename T>
void Triangle<T>::_trace(const Ray<T> &r, Hit<T> &out) const
{
    T t;
    bool hit;
    _intersect(r, t, hit);

    if (!hit)
    {
        Hit<T>::_miss(out);
        return;
    }

    Vector3<T> p = r.at(t);
    Vector3<T> n = normalUnnormalized().normalize();

    Hit<T>::_from(t, p, n, out);
}

template <typename T>
void Triangle<T>::_mesh(Mesh<T> &out) const
{
    _mesh(1, out);
}

template <typename T>
void Triangle<T>::_mesh(int segments, Mesh<T> &out) const
{
    out.vertices.clear();
    out.indices.clear();

    if (segments < 1)
        segments = 1;

    Vector3<T> n = normal();

    std::vector<std::vector<uint32_t>> idx(segments + 1);

    for (int i = 0; i <= segments; ++i)
    {
        idx[i].resize(segments - i + 1);
        for (int j = 0; j <= segments - i; ++j)
        {
            T v = (T)i / segments;
            T w = (T)j / segments;
            T u = 1.0 - v - w;

            Vector3<T> p = a * u + b * v + c * w;
            Vector2<T> uv{v, T(1) - w};

            idx[i][j] = (uint32_t)out.vertices.size();
            out.vertices.push_back(Vertex<T>{p, n, uv, Vector3<T>{1, 1, 1}});
        }
    }

    for (int i = 0; i < segments; ++i)
    {
        for (int j = 0; j < segments - i; ++j)
        {
            uint32_t v0 = idx[i][j];
            uint32_t v1 = idx[i + 1][j];
            uint32_t v2 = idx[i][j + 1];

            out.indices.push_back(v0);
            out.indices.push_back(v1);
            out.indices.push_back(v2);

            if (j < segments - i - 1)
            {
                uint32_t v3 = idx[i + 1][j + 1];

                out.indices.push_back(v1);
                out.indices.push_back(v3);
                out.indices.push_back(v2);
            }
        }
    }
}

template <typename T>
Mesh<T> Triangle<T>::mesh(int segments) const
{
    Mesh<T> out;
    _mesh(segments, out);
    return out;
}

template <typename T>
Vector3<T> &Triangle<T>::operator[](int i)
{
    return i == 0 ? a : (i == 1 ? b : c);
}

template <typename T>
const Vector3<T> &Triangle<T>::operator[](int i) const
{
    return i == 0 ? a : (i == 1 ? b : c);
}

template <typename T>
bool Triangle<T>::operator==(const Triangle<T> &o) const
{
    return a == o.a && b == o.b && c == o.c;
}

template <typename T>
bool Triangle<T>::operator!=(const Triangle<T> &o) const
{
    return !(*this == o);
}
