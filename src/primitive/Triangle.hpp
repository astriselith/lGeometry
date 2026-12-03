#pragma once

#include "Shape.hpp"
#include "Vector3.hpp"
#include "Vector2.hpp"

class Triangle : public Shape
{
public:
    Vector3 a;
    Vector3 b;
    Vector3 c;

    Triangle() = default;
    Triangle(const Vector3& a_, const Vector3& b_, const Vector3& c_);

    Vector3 normal() const;
    Vector3 normalUnnormalized() const;
    double  area() const;
    double  perimeter() const;
    Vector3 centroid() const;
    Vector3 barycentric(const Vector3& p) const;
    bool    contains(const Vector3& p) const;
    Vector3 closestPoint(const Vector3& p) const;
    double  distance(const Vector3& p) const;
    bool    isDegenerate() const;

    void _intersect(const Ray& r, double& t, bool& out) const override;
    void _trace(const Ray& r, Hit& out) const override;
    void _mesh(Mesh& out) const override;

    void _mesh(int segments, Mesh& out) const;
    Mesh mesh(int segments) const;

    Vector3& operator[](int i);
    const Vector3& operator[](int i) const;

    bool operator==(const Triangle& o) const;
    bool operator!=(const Triangle& o) const;
};