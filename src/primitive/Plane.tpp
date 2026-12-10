#pragma once

#include "Plane.hpp"


template <typename T>
Plane<T>::Plane(const Vector3<T> &normal_, T d_)
    : normal(normal_), d(d_) {}

template <typename T>
Plane<T> Plane<T>::fromPointNormal(const Vector3<T> &point, const Vector3<T> &normal)
{
    Vector3<T> n = normal.normalize();
    return Plane<T>{n, -Vector3<T>::dot(n, point)};
}

template <typename T>
Plane<T> Plane<T>::fromPoints(const Vector3<T> &a, const Vector3<T> &b, const Vector3<T> &c)
{
    Vector3<T> n = Vector3<T>::cross(b - a, c - a).normalize();
    return Plane<T>{n, -Vector3<T>::dot(n, a)};
}

template <typename T>
Plane<T> Plane<T>::normalized() const
{
    T len = normal.length();
    if (len == 0.0)
        return *this;
    return Plane<T>{normal / len, d / len};
}

template <typename T>
Plane<T> Plane<T>::flipped() const
{
    return Plane<T>{-normal, -d};
}

template <typename T>
Vector3<T> Plane<T>::pointOnPlane() const
{
    return normal * (-d);
}

template <typename T>
T Plane<T>::distance(const Vector3<T> &p) const
{
    return Vector3<T>::dot(normal, p) + d;
}

template <typename T>
int Plane<T>::side(const Vector3<T> &p) const
{
    T dist = distance(p);
    if (dist > 1e-9)
        return 1;
    if (dist < -1e-9)
        return -1;
    return 0;
}

template <typename T>
Vector3<T> Plane<T>::project(const Vector3<T> &p) const
{
    T dist = Vector3<T>::dot(normal, p) + d;
    return p - normal * dist;
}

template <typename T>
bool Plane<T>::contains(const Vector3<T> &p) const
{
    return Math::abs(distance(p)) < 1e-9;
}

template <typename T>
void Plane<T>::_intersect(const Ray<T> &r, T &t, bool &out) const
{
    T denom = Vector3<T>::dot(normal, r.direction);

    if (Math::abs(denom) < 1e-12)
    {
        out = false;
        t = 0.0;
        return;
    }

    T tt = -(Vector3<T>::dot(normal, r.origin) + d) / denom;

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
void Plane<T>::_trace(const Ray<T> &r, Hit<T> &out) const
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
    Hit<T>::_from(t, p, normal, out);
}

template <typename T>
void Plane<T>::_mesh(Mesh<T> &out) const
{
    _mesh(1.0, 1, out);
}

template <typename T>
void Plane<T>::_mesh(T size, int segments, Mesh<T> &out) const
{
    out.vertices.clear();
    out.indices.clear();

    if (segments < 1)
        segments = 1;

    Vector3<T> n = normal.normalize();

    Vector3<T> u, v;

    if (Math::abs(n.y) < 0.9)
        u = Vector3<T>::cross(Vector3<T>::unitY(), n).normalize();
    else
        u = Vector3<T>::cross(Vector3<T>::unitX(), n).normalize();

    v = Vector3<T>::cross(n, u);

    Vector3<T> center = pointOnPlane();
    T half = size * 0.5;
    T step = size / segments;

    for (int j = 0; j <= segments; ++j)
    {
        for (int i = 0; i <= segments; ++i)
        {
            T x = -half + i * step;
            T y = -half + j * step;

            Vector3<T> p = center + u * x + v * y;
            Vector2<T> uv{T(i) / T(segments), T(1) - T(j) / T(segments)};

            out.vertices.push_back(Vertex<T>{p, n, uv, Vector3<T>{1, 1, 1}});
        }
    }

    int stride = segments + 1;
    for (int j = 0; j < segments; ++j)
    {
        for (int i = 0; i < segments; ++i)
        {
            uint32_t a = j * stride + i;
            uint32_t b = a + 1;
            uint32_t c = a + stride;
            uint32_t d = c + 1;

            out.indices.push_back(a);
            out.indices.push_back(c);
            out.indices.push_back(b);

            out.indices.push_back(b);
            out.indices.push_back(c);
            out.indices.push_back(d);
        }
    }
}

template <typename T>
Mesh<T> Plane<T>::mesh(T size, int segments) const
{
    Mesh<T> out;
    _mesh(size, segments, out);
    return out;
}

template <typename T>
bool Plane<T>::operator==(const Plane<T> &o) const
{
    return normal == o.normal && d == o.d;
}

template <typename T>
bool Plane<T>::operator!=(const Plane<T> &o) const
{
    return !(*this == o);
}
