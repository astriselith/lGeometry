#pragma once

#include "Shape.hpp"
#include "Vector3.hpp"
#include <type_traits>

template <typename T>
class Sphere : public Shape<T>
{
    static_assert(std::is_arithmetic_v<T>, "Sphere<T> requires an arithmetic type");

public:
    Vector3<T> center;
    T  radius;

    Sphere() = default;
    Sphere(const Vector3<T>& center_, T radius_);

    T  volume() const;
    T  surfaceArea() const;
    bool    contains(const Vector3<T>& p) const;
    Vector3<T> closestPoint(const Vector3<T>& p) const;
    T  distance(const Vector3<T>& p) const;

    void _intersect(const Ray<T> &r, T &t, bool &out) const override;
    void _trace(const Ray<T> &r, Hit<T> &out) const override;
    void _mesh(Mesh<T> &out) const override;

    void _mesh(int stacks, int slices, Mesh<T>& out) const;
    Mesh<T> mesh(int stacks, int slices) const;

    bool operator==(const Sphere<T>& o) const;
    bool operator!=(const Sphere<T>& o) const;
};

using SphereF = Sphere<float>;
using SphereD = Sphere<double>;

#include "Sphere.tpp"
