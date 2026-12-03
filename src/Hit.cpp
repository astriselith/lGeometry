#include "Hit.hpp"

Hit::Hit(bool hit_, double t_, const Vector3 &point_,
         const Vector3 &normal_, const Vector2 &uv_, int objectId_)
    : hit(hit_), t(t_), point(point_), normal(normal_), uv(uv_), objectId(objectId_) {}

void Hit::_miss(Hit &out)
{
    out.hit = false;
    out.t = Math::INF;
    out.point = Vector3::zero();
    out.normal = Vector3::zero();
    out.uv = Vector2::zero();
    out.objectId = -1;
}

void Hit::_from(double t, const Vector3 &point, const Vector3 &normal, Hit &out)
{
    out.hit = true;
    out.t = t;
    out.point = point;
    out.normal = normal;
    out.uv = Vector2::zero();
    out.objectId = -1;
}

void Hit::_from(double t, const Vector3 &point, const Vector3 &normal,
                const Vector2 &uv, int objectId, Hit &out)
{
    out.hit = true;
    out.t = t;
    out.point = point;
    out.normal = normal;
    out.uv = uv;
    out.objectId = objectId;
}

void Hit::_reversed(const Hit &h, Hit &out)
{
    out = h;
    out.normal = -h.normal;
}

Hit Hit::miss()
{
    Hit out;
    Hit::_miss(out);
    return out;
}

Hit Hit::from(double t, const Vector3 &point, const Vector3 &normal)
{
    Hit out;
    Hit::_from(t, point, normal, out);
    return out;
}

Hit Hit::from(double t, const Vector3 &point, const Vector3 &normal, const Vector2 &uv)
{
    Hit out;
    Hit::_from(t, point, normal, uv, -1, out);
    return out;
}

Hit Hit::from(double t, const Vector3 &point, const Vector3 &normal,
              const Vector2 &uv, int objectId)
{
    Hit out;
    Hit::_from(t, point, normal, uv, objectId, out);
    return out;
}

Hit Hit::reversed(const Hit &h)
{
    Hit out;
    Hit::_reversed(h, out);
    return out;
}

bool Hit::isValid() const { return hit; }
double Hit::distance() const { return t; }

Hit Hit::reversed() const { return Hit::reversed(*this); }

bool Hit::operator==(const Hit &o) const
{
    if (hit != o.hit)
        return false;
    if (!hit)
        return true;
    return t == o.t && point == o.point && normal == o.normal && uv == o.uv && objectId == o.objectId;
}

bool Hit::operator!=(const Hit &o) const
{
    return !(*this == o);
}