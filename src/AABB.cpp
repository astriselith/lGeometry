#include "AABB.hpp"
#include "Math.hpp"

AABB::AABB(const Vector3& min_, const Vector3& max_)
    : min(min_), max(max_) {}

void AABB::_empty(AABB& out)
{
    out.min = Vector3{ Math::INF,  Math::INF,  Math::INF};
    out.max = Vector3{-Math::INF, -Math::INF, -Math::INF};
}

void AABB::_infinite(AABB& out)
{
    out.min = Vector3{-Math::INF, -Math::INF, -Math::INF};
    out.max = Vector3{ Math::INF,  Math::INF,  Math::INF};
}

void AABB::_fromCenterExtents(const Vector3& c, const Vector3& e, AABB& out)
{
    out.min = c - e;
    out.max = c + e;
}

void AABB::_fromPoints(const Vector3* pts, size_t count, AABB& out)
{
    AABB::_empty(out);
    for (size_t i = 0; i < count; ++i)
        AABB::_expand(out, pts[i], out);
}

void AABB::_center(const AABB& b, Vector3& out)
{
    out = (b.min + b.max) * 0.5;
}

void AABB::_extents(const AABB& b, Vector3& out)
{
    out = (b.max - b.min) * 0.5;
}

void AABB::_size(const AABB& b, Vector3& out)
{
    out = b.max - b.min;
}

void AABB::_volume(const AABB& b, double& out)
{
    Vector3 s;
    AABB::_size(b, s);
    out = s.x * s.y * s.z;
}

void AABB::_expand(const AABB& b, const Vector3& p, AABB& out)
{
    out.min = Vector3::min(b.min, p);
    out.max = Vector3::max(b.max, p);
}

void AABB::_expand(const AABB& b, const AABB& o, AABB& out)
{
    out.min = Vector3::min(b.min, o.min);
    out.max = Vector3::max(b.max, o.max);
}

void AABB::_merge(const AABB& a, const AABB& b, AABB& out)
{
    AABB::_expand(a, b, out);
}

void AABB::_contains(const AABB& b, const Vector3& p, bool& out)
{
    out = p.x >= b.min.x && p.x <= b.max.x
       && p.y >= b.min.y && p.y <= b.max.y
       && p.z >= b.min.z && p.z <= b.max.z;
}

void AABB::_contains(const AABB& b, const AABB& o, bool& out)
{
    out = o.min.x >= b.min.x && o.max.x <= b.max.x
       && o.min.y >= b.min.y && o.max.y <= b.max.y
       && o.min.z >= b.min.z && o.max.z <= b.max.z;
}

void AABB::_intersects(const AABB& a, const AABB& b, bool& out)
{
    out = a.min.x <= b.max.x && a.max.x >= b.min.x
       && a.min.y <= b.max.y && a.max.y >= b.min.y
       && a.min.z <= b.max.z && a.max.z >= b.min.z;
}

void AABB::_closestPoint(const AABB& b, const Vector3& p, Vector3& out)
{
    out.x = Math::clamp(p.x, b.min.x, b.max.x);
    out.y = Math::clamp(p.y, b.min.y, b.max.y);
    out.z = Math::clamp(p.z, b.min.z, b.max.z);
}

void AABB::_distanceSquared(const AABB& b, const Vector3& p, double& out)
{
    Vector3 c;
    AABB::_closestPoint(b, p, c);
    out = Vector3::distanceSquared(p, c);
}

void AABB::_distance(const AABB& b, const Vector3& p, double& out)
{
    double d2;
    AABB::_distanceSquared(b, p, d2);
    out = Math::sqrt(d2);
}

void AABB::_corner(const AABB& b, int i, Vector3& out)
{
    out.x = (i & 1) ? b.max.x : b.min.x;
    out.y = (i & 2) ? b.max.y : b.min.y;
    out.z = (i & 4) ? b.max.z : b.min.z;
}

AABB AABB::empty()
{
    AABB out;
    AABB::_empty(out);
    return out;
}

AABB AABB::infinite()
{
    AABB out;
    AABB::_infinite(out);
    return out;
}

AABB AABB::fromCenterExtents(const Vector3& c, const Vector3& e)
{
    AABB out;
    AABB::_fromCenterExtents(c, e, out);
    return out;
}

AABB AABB::fromPoints(const Vector3* pts, size_t count)
{
    AABB out;
    AABB::_fromPoints(pts, count, out);
    return out;
}

Vector3 AABB::center(const AABB& b)
{
    Vector3 out;
    AABB::_center(b, out);
    return out;
}

Vector3 AABB::extents(const AABB& b)
{
    Vector3 out;
    AABB::_extents(b, out);
    return out;
}

Vector3 AABB::size(const AABB& b)
{
    Vector3 out;
    AABB::_size(b, out);
    return out;
}

double AABB::volume(const AABB& b)
{
    double out;
    AABB::_volume(b, out);
    return out;
}

AABB AABB::expanded(const AABB& b, const Vector3& p)
{
    AABB out;
    AABB::_expand(b, p, out);
    return out;
}

AABB AABB::expanded(const AABB& b, const AABB& o)
{
    AABB out;
    AABB::_expand(b, o, out);
    return out;
}

AABB AABB::merged(const AABB& a, const AABB& b)
{
    AABB out;
    AABB::_merge(a, b, out);
    return out;
}

bool AABB::contains(const AABB& b, const Vector3& p)
{
    bool out;
    AABB::_contains(b, p, out);
    return out;
}

bool AABB::contains(const AABB& b, const AABB& o)
{
    bool out;
    AABB::_contains(b, o, out);
    return out;
}

bool AABB::intersects(const AABB& a, const AABB& b)
{
    bool out;
    AABB::_intersects(a, b, out);
    return out;
}

Vector3 AABB::closestPoint(const AABB& b, const Vector3& p)
{
    Vector3 out;
    AABB::_closestPoint(b, p, out);
    return out;
}

double AABB::distanceSquared(const AABB& b, const Vector3& p)
{
    double out;
    AABB::_distanceSquared(b, p, out);
    return out;
}

double AABB::distance(const AABB& b, const Vector3& p)
{
    double out;
    AABB::_distance(b, p, out);
    return out;
}

Vector3 AABB::corner(const AABB& b, int i)
{
    Vector3 out;
    AABB::_corner(b, i, out);
    return out;
}

Vector3 AABB::center() const { return AABB::center(*this); }
Vector3 AABB::extents() const { return AABB::extents(*this); }
Vector3 AABB::size() const { return AABB::size(*this); }
double  AABB::volume() const { return AABB::volume(*this); }

AABB AABB::expanded(const Vector3& p) const { return AABB::expanded(*this, p); }
AABB AABB::expanded(const AABB& o) const { return AABB::expanded(*this, o); }
AABB AABB::merged(const AABB& o) const { return AABB::merged(*this, o); }

bool AABB::contains(const Vector3& p) const { return AABB::contains(*this, p); }
bool AABB::contains(const AABB& o) const { return AABB::contains(*this, o); }
bool AABB::intersects(const AABB& o) const { return AABB::intersects(*this, o); }

Vector3 AABB::closestPoint(const Vector3& p) const { return AABB::closestPoint(*this, p); }
double  AABB::distanceSquared(const Vector3& p) const { return AABB::distanceSquared(*this, p); }
double  AABB::distance(const Vector3& p) const { return AABB::distance(*this, p); }

Vector3 AABB::corner(int i) const { return AABB::corner(*this, i); }

bool AABB::operator==(const AABB& o) const
{
    return min == o.min && max == o.max;
}

bool AABB::operator!=(const AABB& o) const
{
    return !(*this == o);
}