#pragma once

#include "Cube.hpp"


template <typename T>
Cube<T>::Cube(const Vector3<T> &min_, const Vector3<T> &max_)
    : min(min_), max(max_) {}

template <typename T>
Vector3<T> Cube<T>::center() const
{
    return (min + max) * 0.5;
}

template <typename T>
Vector3<T> Cube<T>::extents() const
{
    return (max - min) * 0.5;
}

template <typename T>
Vector3<T> Cube<T>::size() const
{
    return max - min;
}

template <typename T>
bool Cube<T>::contains(const Vector3<T> &p) const
{
    return p.x >= min.x && p.x <= max.x && p.y >= min.y && p.y <= max.y && p.z >= min.z && p.z <= max.z;
}

template <typename T>
Vector3<T> Cube<T>::closestPoint(const Vector3<T> &p) const
{
    return Vector3<T>{
        Math::clamp(p.x, min.x, max.x),
        Math::clamp(p.y, min.y, max.y),
        Math::clamp(p.z, min.z, max.z)};
}

template <typename T>
T Cube<T>::distance(const Vector3<T> &p) const
{
    Vector3<T> c = closestPoint(p);
    return Vector3<T>::distance(p, c);
}

template <typename T>
void Cube<T>::_intersect(const Ray<T> &r, T &t, bool &out) const
{
    T tmin = -Math::INF;
    T tmax = Math::INF;

    for (int i = 0; i < 3; ++i)
    {
        T o = (i == 0) ? r.origin.x : (i == 1 ? r.origin.y : r.origin.z);
        T d = (i == 0) ? r.direction.x : (i == 1 ? r.direction.y : r.direction.z);
        T mn = (i == 0) ? min.x : (i == 1 ? min.y : min.z);
        T mx = (i == 0) ? max.x : (i == 1 ? max.y : max.z);

        if (Math::abs(d) < 1e-12)
        {
            if (o < mn || o > mx)
            {
                out = false;
                t = 0.0;
                return;
            }
        }
        else
        {
            T t1 = (mn - o) / d;
            T t2 = (mx - o) / d;
            if (t1 > t2)
            {
                T tmp = t1;
                t1 = t2;
                t2 = tmp;
            }

            if (t1 > tmin)
                tmin = t1;
            if (t2 < tmax)
                tmax = t2;

            if (tmin > tmax)
            {
                out = false;
                t = 0.0;
                return;
            }
        }
    }

    if (tmax < 0.0)
    {
        out = false;
        t = 0.0;
        return;
    }

    T tt = (tmin >= 0.0) ? tmin : tmax;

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
void Cube<T>::_trace(const Ray<T> &r, Hit<T> &out) const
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

    Vector3<T> n = Vector3<T>::zero();
    const T eps = 1e-9;

    if (Math::abs(p.x - min.x) < eps)
        n.x = -1.0;
    else if (Math::abs(p.x - max.x) < eps)
        n.x = 1.0;
    else if (Math::abs(p.y - min.y) < eps)
        n.y = -1.0;
    else if (Math::abs(p.y - max.y) < eps)
        n.y = 1.0;
    else if (Math::abs(p.z - min.z) < eps)
        n.z = -1.0;
    else if (Math::abs(p.z - max.z) < eps)
        n.z = 1.0;

    Hit<T>::_from(t, p, n, out);
}

template <typename T>
void Cube<T>::_mesh(Mesh<T> &out) const
{
    _mesh(1, out);
}

template <typename T>
void Cube<T>::_mesh(int segments, Mesh<T> &out) const
{
    out.vertices.clear();
    out.indices.clear();

    if (segments < 1)
        segments = 1;

    Vector3<T> s = size();
    Vector3<T> color{1.0, 1.0, 1.0};

    auto pushFace = [&](Vector3<T> n,
                        Vector3<T> origin,
                        Vector3<T> uDir, Vector3<T> vDir,
                        int uSegs, int vSegs)
    {
        uint32_t base = (uint32_t)out.vertices.size();

        for (int j = 0; j <= vSegs; ++j)
        {
            for (int i = 0; i <= uSegs; ++i)
            {
                T u = (T)i / uSegs;
                T v = (T)j / vSegs;

                Vector3<T> p = origin + uDir * u + vDir * v;
                Vector2<T> uv{u, T(1) - v};

                out.vertices.push_back(Vertex<T>{p, n, uv, color});
            }
        }

        int stride = uSegs + 1;
        for (int j = 0; j < vSegs; ++j)
        {
            for (int i = 0; i < uSegs; ++i)
            {
                uint32_t a = base + j * stride + i;
                uint32_t b = a + 1;
                uint32_t c = a + stride;
                uint32_t d = c + 1;

                // Triângulo 1: a, b, c
                out.indices.push_back(a);
                out.indices.push_back(b);
                out.indices.push_back(c);

                // Triângulo 2: b, d, c
                out.indices.push_back(b);
                out.indices.push_back(d);
                out.indices.push_back(c);
            }
        }
    };

    // Face Frontal (+Z)
    pushFace(Vector3<T>{0, 0, 1},
             Vector3<T>{min.x, min.y, max.z},
             Vector3<T>{s.x, 0, 0}, Vector3<T>{0, s.y, 0},
             segments, segments);

    // Face Traseira (-Z)
    pushFace(Vector3<T>{0, 0, -1},
             Vector3<T>{max.x, min.y, min.z},
             Vector3<T>{-s.x, 0, 0}, Vector3<T>{0, s.y, 0},
             segments, segments);

    // Face Esquerda (-X)
    pushFace(Vector3<T>{-1, 0, 0},
             Vector3<T>{min.x, min.y, min.z},
             Vector3<T>{0, 0, s.z}, Vector3<T>{0, s.y, 0},
             segments, segments);

    // Face Direita (+X)
    pushFace(Vector3<T>{1, 0, 0},
             Vector3<T>{max.x, min.y, max.z},
             Vector3<T>{0, 0, -s.z}, Vector3<T>{0, s.y, 0},
             segments, segments);

    // Face Inferior (-Y)
    pushFace(Vector3<T>{0, -1, 0},
             Vector3<T>{min.x, min.y, min.z},
             Vector3<T>{s.x, 0, 0}, Vector3<T>{0, 0, s.z},
             segments, segments);

    // Face Superior (+Y)
    pushFace(Vector3<T>{0, 1, 0},
             Vector3<T>{min.x, max.y, max.z}, // origem no canto +Z
             Vector3<T>{s.x, 0, 0},           // uDir = +X
             Vector3<T>{0, 0, -s.z},          // vDir = -Z
             segments, segments);
}

template <typename T>
Mesh<T> Cube<T>::mesh(int segments) const
{
    Mesh<T> out;
    _mesh(segments, out);
    return out;
}

template <typename T>
bool Cube<T>::operator==(const Cube<T> &o) const
{
    return min == o.min && max == o.max;
}

template <typename T>
bool Cube<T>::operator!=(const Cube<T> &o) const
{
    return !(*this == o);
}
