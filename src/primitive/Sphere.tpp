#pragma once

#include "Sphere.hpp"


template <typename T>
Sphere<T>::Sphere(const Vector3<T> &center_, T radius_)
    : center(center_), radius(radius_) {}

template <typename T>
T Sphere<T>::volume() const
{
    return (4.0 / 3.0) * Math::PI * radius * radius * radius;
}

template <typename T>
T Sphere<T>::surfaceArea() const
{
    return 4.0 * Math::PI * radius * radius;
}

template <typename T>
bool Sphere<T>::contains(const Vector3<T> &p) const
{
    return Vector3<T>::distanceSquared(center, p) <= radius * radius;
}

template <typename T>
Vector3<T> Sphere<T>::closestPoint(const Vector3<T> &p) const
{
    Vector3<T> d = p - center;
    T len = d.length();
    if (len == 0.0)
        return center + Vector3<T>{0.0, radius, 0.0};
    return center + d * (radius / len);
}

template <typename T>
T Sphere<T>::distance(const Vector3<T> &p) const
{
    T d2 = Vector3<T>::distanceSquared(center, p);
    T r2 = radius * radius;
    if (d2 > r2)
    {
        T d = Math::sqrt(d2);
        T diff = d - radius;
        return diff * diff;
    }
    return 0.0;
}

template <typename T>
void Sphere<T>::_intersect(const Ray<T> &r, T &t, bool &out) const
{
    Vector3<T> oc = r.origin - center;
    T a = Vector3<T>::dot(r.direction, r.direction);
    T b = 2.0 * Vector3<T>::dot(oc, r.direction);
    T c = Vector3<T>::dot(oc, oc) - radius * radius;
    T disc = b * b - 4.0 * a * c;

    if (disc < 0.0)
    {
        out = false;
        t = 0.0;
        return;
    }

    T sqrtD = Math::sqrt(disc);
    T t0 = (-b - sqrtD) / (2.0 * a);
    T t1 = (-b + sqrtD) / (2.0 * a);

    T tt;
    if (t0 >= 0.0)
        tt = t0;
    else if (t1 >= 0.0)
        tt = t1;
    else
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
void Sphere<T>::_trace(const Ray<T> &r, Hit<T> &out) const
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
    Vector3<T> n = (p - center) / radius;
    Hit<T>::_from(t, p, n, out);
}

template <typename T>
void Sphere<T>::_mesh(Mesh<T> &out) const
{
    _mesh(16, 32, out);
}

template <typename T>
void Sphere<T>::_mesh(int stacks, int slices, Mesh<T> &out) const
{
    out.vertices.clear();
    out.indices.clear();

    for (int i = 0; i <= stacks; ++i)
    {
        T phi = Math::PI * i / stacks;
        for (int j = 0; j <= slices; ++j)
        {
            T theta = 2.0 * Math::PI * j / slices;

            Vector3<T> n{
                static_cast<T>(Math::sin(phi) * Math::cos(theta)),
                static_cast<T>(Math::cos(phi)),
                static_cast<T>(Math::sin(phi) * Math::sin(theta))};

            Vector3<T> p = center + n * radius;
            Vector2<T> uv{(T)j / slices, (T)i / stacks};

            out.vertices.push_back(Vertex<T>{p, n, uv, Vector3<T>{1, 1, 1}});
        }
    }

    for (int i = 0; i < stacks; ++i)
    {
        for (int j = 0; j < slices; ++j)
        {
            uint32_t a = i * (slices + 1) + j;
            uint32_t b = a + slices + 1;

            out.indices.push_back(a);
            out.indices.push_back(a + 1);
            out.indices.push_back(b);

            out.indices.push_back(a + 1);
            out.indices.push_back(b + 1);
            out.indices.push_back(b);
        }
    }
}

template <typename T>
Mesh<T> Sphere<T>::mesh(int stacks, int slices) const
{
    Mesh<T> out;
    _mesh(stacks, slices, out);
    return out;
}

template <typename T>
bool Sphere<T>::operator==(const Sphere<T> &o) const
{
    return center == o.center && radius == o.radius;
}

template <typename T>
bool Sphere<T>::operator!=(const Sphere<T> &o) const
{
    return !(*this == o);
}
