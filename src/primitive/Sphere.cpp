#include "Sphere.hpp"
#include "Math.hpp"

Sphere::Sphere(const Vector3 &center_, double radius_)
    : center(center_), radius(radius_) {}

double Sphere::volume() const
{
    return (4.0 / 3.0) * Math::PI * radius * radius * radius;
}

double Sphere::surfaceArea() const
{
    return 4.0 * Math::PI * radius * radius;
}

bool Sphere::contains(const Vector3 &p) const
{
    return Vector3::distanceSquared(center, p) <= radius * radius;
}

Vector3 Sphere::closestPoint(const Vector3 &p) const
{
    Vector3 d = p - center;
    double len = d.length();
    if (len == 0.0)
        return center + Vector3{0.0, radius, 0.0};
    return center + d * (radius / len);
}

double Sphere::distance(const Vector3 &p) const
{
    double d2 = Vector3::distanceSquared(center, p);
    double r2 = radius * radius;
    if (d2 > r2)
    {
        double d = Math::sqrt(d2);
        double diff = d - radius;
        return diff * diff;
    }
    return 0.0;
}

void Sphere::_intersect(const Ray &r, double &t, bool &out) const
{
    Vector3 oc = r.origin - center;
    double a = Vector3::dot(r.direction, r.direction);
    double b = 2.0 * Vector3::dot(oc, r.direction);
    double c = Vector3::dot(oc, oc) - radius * radius;
    double disc = b * b - 4.0 * a * c;

    if (disc < 0.0)
    {
        out = false;
        t = 0.0;
        return;
    }

    double sqrtD = Math::sqrt(disc);
    double t0 = (-b - sqrtD) / (2.0 * a);
    double t1 = (-b + sqrtD) / (2.0 * a);

    double tt;
    if (t0 >= 0.0)
        tt = t0;
    else if (t1 >= 0.0)
        tt = t1;
    else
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

void Sphere::_trace(const Ray &r, Hit &out) const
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
    Vector3 n = (p - center) / radius;
    Hit::_from(t, p, n, out);
}

void Sphere::_mesh(Mesh &out) const
{
    _mesh(16, 32, out);
}

void Sphere::_mesh(int stacks, int slices, Mesh &out) const
{
    out.vertices.clear();
    out.indices.clear();

    for (int i = 0; i <= stacks; ++i)
    {
        double phi = Math::PI * i / stacks;
        for (int j = 0; j <= slices; ++j)
        {
            double theta = 2.0 * Math::PI * j / slices;

            Vector3 n{
                Math::sin(phi) * Math::cos(theta),
                Math::cos(phi),
                Math::sin(phi) * Math::sin(theta)};

            Vector3 p = center + n * radius;
            Vector2 uv{(double)j / slices, (double)i / stacks};

            out.vertices.push_back(Vertex{p, n, uv, Vector3{1, 1, 1}});
        }
    }

    for (int i = 0; i < stacks; ++i)
    {
        for (int j = 0; j < slices; ++j)
        {
            uint32_t a = i * (slices + 1) + j;
            uint32_t b = a + slices + 1;

            out.indices.push_back(a);
            out.indices.push_back(a + 1);
            out.indices.push_back(b);

            out.indices.push_back(a + 1);
            out.indices.push_back(b + 1);
            out.indices.push_back(b);
        }
    }
}

Mesh Sphere::mesh(int stacks, int slices) const
{
    Mesh out;
    _mesh(stacks, slices, out);
    return out;
}

bool Sphere::operator==(const Sphere &o) const
{
    return center == o.center && radius == o.radius;
}

bool Sphere::operator!=(const Sphere &o) const
{
    return !(*this == o);
}