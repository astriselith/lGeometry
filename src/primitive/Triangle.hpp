#pragma once

#include "Shape.hpp"
#include "Vector3.hpp"
#include <type_traits>

template <typename T>
class Triangle : public Shape<T>
{
    static_assert(std::is_arithmetic_v<T>, "Triangle<T> requires an arithmetic type");

public:
    Vector3<T> a;
    Vector3<T> b;
    Vector3<T> c;

    Triangle() = default;
    Triangle(const Vector3<T>& a_, const Vector3<T>& b_, const Vector3<T>& c_);

    Vector3<T> normal() const;
    Vector3<T> normalUnnormalized() const;
    T  area() const;
    T  perimeter() const;
    Vector3<T> centroid() const;
    Vector3<T> barycentric(const Vector3<T>& p) const;
    bool    contains(const Vector3<T>& p) const;
    Vector3<T> closestPoint(const Vector3<T>& p) const;
    T  distance(const Vector3<T>& p) const;
    bool    isDegenerate() const;

    void _intersect(const Ray<T>& r, T& t, bool& out) const override;
    void _trace(const Ray<T>& r, Hit<T>& out) const override;
    void _mesh(Mesh<T>& out) const override;

    void _mesh(int segments, Mesh<T>& out) const;
    Mesh<T> mesh(int segments) const;

    Vector3<T>& operator[](int i);
    const Vector3<T>& operator[](int i) const;

    bool operator==(const Triangle<T>& o) const;
    bool operator!=(const Triangle<T>& o) const;
};

using TriangleF = Triangle<float>;
using TriangleD = Triangle<double>;

#include "Triangle.tpp"
