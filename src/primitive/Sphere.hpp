#pragma once

#include "Shape.hpp"
#include "Vector3.hpp"

class Sphere : public Shape
{
public:
    Vector3 center;
    double  radius;

    Sphere() = default;
    Sphere(const Vector3& center_, double radius_);

    double  volume() const;
    double  surfaceArea() const;
    bool    contains(const Vector3& p) const;
    Vector3 closestPoint(const Vector3& p) const;
    double  distance(const Vector3& p) const;

    void _intersect(const Ray &r, double &t, bool &out) const override;
    void _trace(const Ray &r, Hit &out) const override;
    void _mesh(Mesh &out) const override;

    void _mesh(int stacks, int slices, Mesh& out) const;
    Mesh mesh(int stacks, int slices) const;

    bool operator==(const Sphere& o) const;
    bool operator!=(const Sphere& o) const;
};