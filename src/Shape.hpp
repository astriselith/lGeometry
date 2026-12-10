#pragma once

#include "Ray.hpp"
#include "Hit.hpp"
#include "Mesh.hpp"

#include <type_traits>

template <typename T>
class Shape
{
    static_assert(std::is_arithmetic_v<T>, "Shape<T> requires an arithmetic type");
public:
    virtual ~Shape() = default;

    virtual void _intersect(const Ray<T> &r, T &t, bool &out) const = 0;
    virtual void _trace(const Ray<T> &r, Hit<T> &out) const = 0;
    virtual void _mesh(Mesh<T> &out) const = 0;

    static bool intersect(const Ray<T> &r, const Shape<T> &s, T &t);
    static Hit<T> trace(const Ray<T> &r, const Shape<T> &s);
    static Mesh<T> mesh(const Shape<T> &s);

    bool intersect(const Ray<T> &r, T &t) const;
    Hit<T> trace(const Ray<T> &r) const;
    Mesh<T> mesh() const;
};

using ShapeF = Shape<float>;
using ShapeD = Shape<double>;

#include "Shape.tpp"
