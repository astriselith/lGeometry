#include "Triangle.hpp"
#include "Math.hpp"

Triangle::Triangle(const Vector3 &a_, const Vector3 &b_, const Vector3 &c_)
    : a(a_), b(b_), c(c_) {}

Vector3 Triangle::normalUnnormalized() const
{
    return Vector3::cross(b - a, c - a);
}

Vector3 Triangle::normal() const
{
    Vector3 n = normalUnnormalized();
    double len = n.length();
    if (len > 0.0)
        return n / len;
    return Vector3::zero();
}

double Triangle::area() const
{
    return normalUnnormalized().length() * 0.5;
}

double Triangle::perimeter() const
{
    return Vector3::distance(a, b) + Vector3::distance(b, c) + Vector3::distance(c, a);
}

Vector3 Triangle::centroid() const
{
    return (a + b + c) / 3.0;
}

Vector3 Triangle::barycentric(const Vector3 &p) const
{
    Vector3 v0 = b - a;
    Vector3 v1 = c - a;
    Vector3 v2 = p - a;

    double d00 = Vector3::dot(v0, v0);
    double d01 = Vector3::dot(v0, v1);
    double d11 = Vector3::dot(v1, v1);
    double d20 = Vector3::dot(v2, v0);
    double d21 = Vector3::dot(v2, v1);

    double denom = d00 * d11 - d01 * d01;
    if (denom == 0.0)
        return Vector3::zero();

    double v = (d11 * d20 - d01 * d21) / denom;
    double w = (d00 * d21 - d01 * d20) / denom;
    double u = 1.0 - v - w;

    return Vector3{u, v, w};
}

bool Triangle::contains(const Vector3 &p) const
{
    Vector3 bc = barycentric(p);
    const double eps = -1e-9;
    return bc.x >= eps && bc.y >= eps && bc.z >= eps;
}

Vector3 Triangle::closestPoint(const Vector3 &p) const
{
    Vector3 ab = b - a;
    Vector3 ac = c - a;
    Vector3 ap = p - a;

    double d1 = Vector3::dot(ab, ap);
    double d2 = Vector3::dot(ac, ap);
    if (d1 <= 0.0 && d2 <= 0.0)
        return a;

    Vector3 bp = p - b;
    double d3 = Vector3::dot(ab, bp);
    double d4 = Vector3::dot(ac, bp);
    if (d3 >= 0.0 && d4 <= d3)
        return b;

    double vc = d1 * d4 - d3 * d2;
    if (vc <= 0.0 && d1 >= 0.0 && d3 <= 0.0)
    {
        double v = d1 / (d1 - d3);
        return a + ab * v;
    }

    Vector3 cp = p - c;
    double d5 = Vector3::dot(ab, cp);
    double d6 = Vector3::dot(ac, cp);
    if (d6 >= 0.0 && d5 <= d6)
        return c;

    double vb = d5 * d2 - d1 * d6;
    if (vb <= 0.0 && d2 >= 0.0 && d6 <= 0.0)
    {
        double w = d2 / (d2 - d6);
        return a + ac * w;
    }

    double va = d3 * d6 - d5 * d4;
    if (va <= 0.0 && (d4 - d3) >= 0.0 && (d5 - d6) >= 0.0)
    {
        double w = (d4 - d3) / ((d4 - d3) + (d5 - d6));
        return b + (c - b) * w;
    }

    double denom = va + vb + vc;
    if (denom == 0.0)
        return a;

    double v = vb / denom;
    double w = vc / denom;
    return a + ab * v + ac * w;
}

double Triangle::distance(const Vector3 &p) const
{
    Vector3 c2 = closestPoint(p);
    return Vector3::distance(p, c2);
}

bool Triangle::isDegenerate() const
{
    return normalUnnormalized().lengthSquared() < 1e-20;
}

void Triangle::_intersect(const Ray &r, double &t, bool &out) const
{
    const double EPS = 1e-9;

    Vector3 e1 = b - a;
    Vector3 e2 = c - a;
    Vector3 pvec = Vector3::cross(r.direction, e2);
    double det = Vector3::dot(e1, pvec);

    if (Math::abs(det) < EPS)
    {
        out = false;
        t = 0.0;
        return;
    }

    double invDet = 1.0 / det;
    Vector3 tvec = r.origin - a;
    double u = Vector3::dot(tvec, pvec) * invDet;

    if (u < 0.0 || u > 1.0)
    {
        out = false;
        t = 0.0;
        return;
    }

    Vector3 qvec = Vector3::cross(tvec, e1);
    double v = Vector3::dot(r.direction, qvec) * invDet;

    if (v < 0.0 || u + v > 1.0)
    {
        out = false;
        t = 0.0;
        return;
    }

    double tt = Vector3::dot(e2, qvec) * invDet;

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

void Triangle::_trace(const Ray &r, Hit &out) const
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
    Vector3 n = normalUnnormalized().normalize();

    Hit::_from(t, p, n, out);
}

void Triangle::_mesh(Mesh &out) const
{
    _mesh(1, out);
}

void Triangle::_mesh(int segments, Mesh &out) const
{
    out.vertices.clear();
    out.indices.clear();

    if (segments < 1)
        segments = 1;

    Vector3 n = normal();

    std::vector<std::vector<uint32_t>> idx(segments + 1);

    for (int i = 0; i <= segments; ++i)
    {
        idx[i].resize(segments - i + 1);
        for (int j = 0; j <= segments - i; ++j)
        {
            double v = (double)i / segments;
            double w = (double)j / segments;
            double u = 1.0 - v - w;

            Vector3 p = a * u + b * v + c * w;
            Vector2 uv{v, 1.0 - w};

            idx[i][j] = (uint32_t)out.vertices.size();
            out.vertices.push_back(Vertex{p, n, uv, Vector3{1, 1, 1}});
        }
    }

    for (int i = 0; i < segments; ++i)
    {
        for (int j = 0; j < segments - i; ++j)
        {
            uint32_t v0 = idx[i][j];
            uint32_t v1 = idx[i + 1][j];
            uint32_t v2 = idx[i][j + 1];

            out.indices.push_back(v0);
            out.indices.push_back(v1);
            out.indices.push_back(v2);

            if (j < segments - i - 1)
            {
                uint32_t v3 = idx[i + 1][j + 1];

                out.indices.push_back(v1);
                out.indices.push_back(v3);
                out.indices.push_back(v2);
            }
        }
    }
}

Mesh Triangle::mesh(int segments) const
{
    Mesh out;
    _mesh(segments, out);
    return out;
}

Vector3 &Triangle::operator[](int i)
{
    return i == 0 ? a : (i == 1 ? b : c);
}

const Vector3 &Triangle::operator[](int i) const
{
    return i == 0 ? a : (i == 1 ? b : c);
}

bool Triangle::operator==(const Triangle &o) const
{
    return a == o.a && b == o.b && c == o.c;
}

bool Triangle::operator!=(const Triangle &o) const
{
    return !(*this == o);
}