#include "Shape.hpp"

bool Shape::intersect(const Ray &r, const Shape &s, double &t)
{
    bool out;
    s._intersect(r, t, out);
    return out;
}

Hit Shape::trace(const Ray &r, const Shape &s)
{
    Hit out;
    s._trace(r, out);
    return out;
}

Mesh Shape::mesh(const Shape &s)
{
    Mesh out;
    s._mesh(out);
    return out;
}

bool Shape::intersect(const Ray &r, double &t) const
{
    return Shape::intersect(r, *this, t);
}

Hit Shape::trace(const Ray &r) const
{
    return Shape::trace(r, *this);
}

Mesh Shape::mesh() const
{
    return Shape::mesh(*this);
}