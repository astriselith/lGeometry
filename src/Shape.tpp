#pragma once

#include "Shape.hpp"

template <typename T>
bool Shape<T>::intersect(const Ray<T> &r, const Shape<T> &s, T &t)
{
    bool out;
    s._intersect(r, t, out);
    return out;
}

template <typename T>
Hit<T> Shape<T>::trace(const Ray<T> &r, const Shape<T> &s)
{
    Hit<T> out;
    s._trace(r, out);
    return out;
}

template <typename T>
Mesh<T> Shape<T>::mesh(const Shape<T> &s)
{
    Mesh<T> out;
    s._mesh(out);
    return out;
}

template <typename T>
bool Shape<T>::intersect(const Ray<T> &r, T &t) const
{
    return Shape<T>::intersect(r, *this, t);
}

template <typename T>
Hit<T> Shape<T>::trace(const Ray<T> &r) const
{
    return Shape<T>::trace(r, *this);
}

template <typename T>
Mesh<T> Shape<T>::mesh() const
{
    return Shape<T>::mesh(*this);
}
