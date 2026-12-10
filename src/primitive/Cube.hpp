#pragma once

#include "Shape.hpp"
#include "Vector3.hpp"
#include <type_traits>

template <typename T>
class Cube : public Shape<T>
{
    static_assert(std::is_arithmetic_v<T>, "Cube<T> requires an arithmetic type");

public:
    Vector3<T> min;
    Vector3<T> max;

    Cube() = default;
    Cube(const Vector3<T>& min_, const Vector3<T>& max_);

    Vector3<T> center() const;
    Vector3<T> extents() const;
    Vector3<T> size() const;
    bool    contains(const Vector3<T>& p) const;
    Vector3<T> closestPoint(const Vector3<T>& p) const;
    T  distance(const Vector3<T>& p) const;

    void _intersect(const Ray<T>& r, T& t, bool& out) const override;
    void _trace(const Ray<T>& r, Hit<T>& out) const override;
    void _mesh(Mesh<T>& out) const override;

    void _mesh(int segments, Mesh<T>& out) const;
    Mesh<T> mesh(int segments) const;

    bool operator==(const Cube<T>& o) const;
    bool operator!=(const Cube<T>& o) const;
};

using CubeF = Cube<float>;
using CubeD = Cube<double>;

#include "Cube.tpp"
