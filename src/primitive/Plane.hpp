#pragma once

#include "Shape.hpp"
#include "Vector3.hpp"

class Plane : public Shape
{
public:
    Vector3 normal;
    double  d;

    Plane() = default;
    Plane(const Vector3& normal_, double d_);

    static Plane fromPointNormal(const Vector3& point, const Vector3& normal);
    static Plane fromPoints(const Vector3& a, const Vector3& b, const Vector3& c);

    Plane   normalized() const;
    Plane   flipped() const;
    Vector3 pointOnPlane() const;
    double  distance(const Vector3& p) const;
    int     side(const Vector3& p) const;
    Vector3 project(const Vector3& p) const;
    bool    contains(const Vector3& p) const;

    void _intersect(const Ray& r, double& t, bool& out) const override;
    void _trace(const Ray& r, Hit& out) const override;
    void _mesh(Mesh& out) const override;

    void _mesh(double size, int segments, Mesh& out) const;
    Mesh mesh(double size, int segments) const;

    bool operator==(const Plane& o) const;
    bool operator!=(const Plane& o) const;
};