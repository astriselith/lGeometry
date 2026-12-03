#include "Cube.hpp"
#include "Math.hpp"

Cube::Cube(const Vector3 &min_, const Vector3 &max_)
    : min(min_), max(max_) {}

Vector3 Cube::center() const
{
    return (min + max) * 0.5;
}

Vector3 Cube::extents() const
{
    return (max - min) * 0.5;
}

Vector3 Cube::size() const
{
    return max - min;
}

bool Cube::contains(const Vector3 &p) const
{
    return p.x >= min.x && p.x <= max.x && p.y >= min.y && p.y <= max.y && p.z >= min.z && p.z <= max.z;
}

Vector3 Cube::closestPoint(const Vector3 &p) const
{
    return Vector3{
        Math::clamp(p.x, min.x, max.x),
        Math::clamp(p.y, min.y, max.y),
        Math::clamp(p.z, min.z, max.z)};
}

double Cube::distance(const Vector3 &p) const
{
    Vector3 c = closestPoint(p);
    return Vector3::distance(p, c);
}

void Cube::_intersect(const Ray &r, double &t, bool &out) const
{
    double tmin = -Math::INF;
    double tmax = Math::INF;

    for (int i = 0; i < 3; ++i)
    {
        double o = (i == 0) ? r.origin.x : (i == 1 ? r.origin.y : r.origin.z);
        double d = (i == 0) ? r.direction.x : (i == 1 ? r.direction.y : r.direction.z);
        double mn = (i == 0) ? min.x : (i == 1 ? min.y : min.z);
        double mx = (i == 0) ? max.x : (i == 1 ? max.y : max.z);

        if (Math::abs(d) < 1e-12)
        {
            if (o < mn || o > mx)
            {
                out = false;
                t = 0.0;
                return;
            }
        }
        else
        {
            double t1 = (mn - o) / d;
            double t2 = (mx - o) / d;
            if (t1 > t2)
            {
                double tmp = t1;
                t1 = t2;
                t2 = tmp;
            }

            if (t1 > tmin)
                tmin = t1;
            if (t2 < tmax)
                tmax = t2;

            if (tmin > tmax)
            {
                out = false;
                t = 0.0;
                return;
            }
        }
    }

    if (tmax < 0.0)
    {
        out = false;
        t = 0.0;
        return;
    }

    double tt = (tmin >= 0.0) ? tmin : tmax;

    if (!r.withinMax(tt))
    {
        out = false;
        t = 0.0;
        return;
    }

    out = true;
    t = tt;
}

void Cube::_trace(const Ray &r, Hit &out) const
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

    Vector3 n = Vector3::zero();
    const double eps = 1e-9;

    if (Math::abs(p.x - min.x) < eps)
        n.x = -1.0;
    else if (Math::abs(p.x - max.x) < eps)
        n.x = 1.0;
    else if (Math::abs(p.y - min.y) < eps)
        n.y = -1.0;
    else if (Math::abs(p.y - max.y) < eps)
        n.y = 1.0;
    else if (Math::abs(p.z - min.z) < eps)
        n.z = -1.0;
    else if (Math::abs(p.z - max.z) < eps)
        n.z = 1.0;

    Hit::_from(t, p, n, out);
}

void Cube::_mesh(Mesh &out) const
{
    _mesh(1, out);
}

void Cube::_mesh(int segments, Mesh &out) const
{
    out.vertices.clear();
    out.indices.clear();

    if (segments < 1)
        segments = 1;

    Vector3 s = size();
    Vector3 color{1.0, 1.0, 1.0};

    auto pushFace = [&](Vector3 n,
                        Vector3 origin,
                        Vector3 uDir, Vector3 vDir,
                        int uSegs, int vSegs)
    {
        uint32_t base = (uint32_t)out.vertices.size();

        for (int j = 0; j <= vSegs; ++j)
        {
            for (int i = 0; i <= uSegs; ++i)
            {
                double u = (double)i / uSegs;
                double v = (double)j / vSegs;

                Vector3 p = origin + uDir * u + vDir * v;
                Vector2 uv{u, 1.0 - v};

                out.vertices.push_back(Vertex{p, n, uv, color});
            }
        }

        int stride = uSegs + 1;
        for (int j = 0; j < vSegs; ++j)
        {
            for (int i = 0; i < uSegs; ++i)
            {
                uint32_t a = base + j * stride + i;
                uint32_t b = a + 1;
                uint32_t c = a + stride;
                uint32_t d = c + 1;

                // Triângulo 1: a, b, c
                out.indices.push_back(a);
                out.indices.push_back(b);
                out.indices.push_back(c);

                // Triângulo 2: b, d, c
                out.indices.push_back(b);
                out.indices.push_back(d);
                out.indices.push_back(c);
            }
        }
    };

    // Face Frontal (+Z)
    pushFace(Vector3{0, 0, 1},
             Vector3{min.x, min.y, max.z},
             Vector3{s.x, 0, 0}, Vector3{0, s.y, 0},
             segments, segments);

    // Face Traseira (-Z)
    pushFace(Vector3{0, 0, -1},
             Vector3{max.x, min.y, min.z},
             Vector3{-s.x, 0, 0}, Vector3{0, s.y, 0},
             segments, segments);

    // Face Esquerda (-X)
    pushFace(Vector3{-1, 0, 0},
             Vector3{min.x, min.y, min.z},
             Vector3{0, 0, s.z}, Vector3{0, s.y, 0},
             segments, segments);

    // Face Direita (+X)
    pushFace(Vector3{1, 0, 0},
             Vector3{max.x, min.y, max.z},
             Vector3{0, 0, -s.z}, Vector3{0, s.y, 0},
             segments, segments);

    // Face Inferior (-Y)
    pushFace(Vector3{0, -1, 0},
             Vector3{min.x, min.y, min.z},
             Vector3{s.x, 0, 0}, Vector3{0, 0, s.z},
             segments, segments);

    // Face Superior (+Y)
    pushFace(Vector3{0, 1, 0},
             Vector3{min.x, max.y, max.z}, // origem no canto +Z
             Vector3{s.x, 0, 0},           // uDir = +X
             Vector3{0, 0, -s.z},          // vDir = -Z
             segments, segments);
}

Mesh Cube::mesh(int segments) const
{
    Mesh out;
    _mesh(segments, out);
    return out;
}

bool Cube::operator==(const Cube &o) const
{
    return min == o.min && max == o.max;
}

bool Cube::operator!=(const Cube &o) const
{
    return !(*this == o);
}