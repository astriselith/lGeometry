#include "Plane.hpp"
#include "Math.hpp"

Plane::Plane(const Vector3 &normal_, double d_)
    : normal(normal_), d(d_) {}

Plane Plane::fromPointNormal(const Vector3 &point, const Vector3 &normal)
{
    Vector3 n = normal.normalize();
    return Plane{n, -Vector3::dot(n, point)};
}

Plane Plane::fromPoints(const Vector3 &a, const Vector3 &b, const Vector3 &c)
{
    Vector3 n = Vector3::cross(b - a, c - a).normalize();
    return Plane{n, -Vector3::dot(n, a)};
}

Plane Plane::normalized() const
{
    double len = normal.length();
    if (len == 0.0)
        return *this;
    return Plane{normal / len, d / len};
}

Plane Plane::flipped() const
{
    return Plane{-normal, -d};
}

Vector3 Plane::pointOnPlane() const
{
    return normal * (-d);
}

double Plane::distance(const Vector3 &p) const
{
    return Vector3::dot(normal, p) + d;
}

int Plane::side(const Vector3 &p) const
{
    double dist = distance(p);
    if (dist > 1e-9)
        return 1;
    if (dist < -1e-9)
        return -1;
    return 0;
}

Vector3 Plane::project(const Vector3 &p) const
{
    double dist = Vector3::dot(normal, p) + d;
    return p - normal * dist;
}

bool Plane::contains(const Vector3 &p) const
{
    return Math::abs(distance(p)) < 1e-9;
}

void Plane::_intersect(const Ray &r, double &t, bool &out) const
{
    double denom = Vector3::dot(normal, r.direction);

    if (Math::abs(denom) < 1e-12)
    {
        out = false;
        t = 0.0;
        return;
    }

    double tt = -(Vector3::dot(normal, r.origin) + d) / denom;

    if (tt < 0.0)
    {
        out = false;
        t = 0.0;
        return;
    }

    if (!r.withinMax(tt))
    {
        out = false;
        t = 0.0;
        return;
    }

    out = true;
    t = tt;
}

void Plane::_trace(const Ray &r, Hit &out) const
{
    double t;
    bool hit;
    _intersect(r, t, hit);

    if (!hit)
    {
        Hit::_miss(out);
        return;
    }

    Vector3 p = r.at(t);
    Hit::_from(t, p, normal, out);
}

void Plane::_mesh(Mesh &out) const
{
    _mesh(1.0, 1, out);
}

void Plane::_mesh(double size, int segments, Mesh &out) const
{
    out.vertices.clear();
    out.indices.clear();

    if (segments < 1)
        segments = 1;

    Vector3 n = normal.normalize();

    Vector3 u, v;

    if (Math::abs(n.y) < 0.9)
        u = Vector3::cross(Vector3::unitY(), n).normalize();
    else
        u = Vector3::cross(Vector3::unitX(), n).normalize();

    v = Vector3::cross(n, u);

    Vector3 center = pointOnPlane();
    double half = size * 0.5;
    double step = size / segments;

    for (int j = 0; j <= segments; ++j)
    {
        for (int i = 0; i <= segments; ++i)
        {
            double x = -half + i * step;
            double y = -half + j * step;

            Vector3 p = center + u * x + v * y;
            Vector2 uv{(double)i / segments, 1.0 - (double)j / segments};

            out.vertices.push_back(Vertex{p, n, uv, Vector3{1, 1, 1}});
        }
    }

    int stride = segments + 1;
    for (int j = 0; j < segments; ++j)
    {
        for (int i = 0; i < segments; ++i)
        {
            uint32_t a = j * stride + i;
            uint32_t b = a + 1;
            uint32_t c = a + stride;
            uint32_t d = c + 1;

            out.indices.push_back(a);
            out.indices.push_back(c);
            out.indices.push_back(b);

            out.indices.push_back(b);
            out.indices.push_back(c);
            out.indices.push_back(d);
        }
    }
}

Mesh Plane::mesh(double size, int segments) const
{
    Mesh out;
    _mesh(size, segments, out);
    return out;
}

bool Plane::operator==(const Plane &o) const
{
    return normal == o.normal && d == o.d;
}

bool Plane::operator!=(const Plane &o) const
{
    return !(*this == o);
}