#pragma once

#include "Shape.hpp"
#include "Vector3.hpp"

class Cube : public Shape
{
public:
    Vector3 min;
    Vector3 max;

    Cube() = default;
    Cube(const Vector3& min_, const Vector3& max_);

    Vector3 center() const;
    Vector3 extents() const;
    Vector3 size() const;
    bool    contains(const Vector3& p) const;
    Vector3 closestPoint(const Vector3& p) const;
    double  distance(const Vector3& p) const;

    void _intersect(const Ray& r, double& t, bool& out) const override;
    void _trace(const Ray& r, Hit& out) const override;
    void _mesh(Mesh& out) const override;

    void _mesh(int segments, Mesh& out) const;
    Mesh mesh(int segments) const;

    bool operator==(const Cube& o) const;
    bool operator!=(const Cube& o) const;
};