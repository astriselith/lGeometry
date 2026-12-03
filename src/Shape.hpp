#pragma once

#include "Ray.hpp"
#include "Hit.hpp"
#include "Mesh.hpp"

class Shape
{
public:
    virtual ~Shape() = default;

    virtual void _intersect(const Ray &r, double &t, bool &out) const = 0;
    virtual void _trace(const Ray &r, Hit &out) const = 0;
    virtual void _mesh(Mesh &out) const = 0;

    static bool intersect(const Ray &r, const Shape &s, double &t);
    static Hit trace(const Ray &r, const Shape &s);
    static Mesh mesh(const Shape &s);

    bool intersect(const Ray &r, double &t) const;
    Hit trace(const Ray &r) const;
    Mesh mesh() const;
};