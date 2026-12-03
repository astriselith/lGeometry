#include "Ray.hpp"
#include "Math.hpp"

Ray::Ray(const Vector3 &origin_, const Vector3 &direction_, double maxDistance_)
    : origin(origin_), direction(direction_), maxDistance(maxDistance_)
{
    if (this->direction.lengthSquared() > 0.0)
        this->direction = this->direction.normalize();
}

void Ray::_at(const Ray &r, double t, Vector3 &out)
{
    out = r.origin + r.direction * t;
}

void Ray::_reversed(const Ray &r, Ray &out)
{
    out.origin = r.origin;
    out.direction = -r.direction;
}

void Ray::_normalize(const Ray &r, Ray &out)
{
    out.origin = r.origin;
    double len = r.direction.length();
    if (len > 0.0)
        out.direction = r.direction / len;
    else
        out.direction = Vector3::zero();
}

void Ray::_closestPoint(const Ray &r, const Vector3 &p, Vector3 &out)
{
    double t = Vector3::dot(p - r.origin, r.direction);
    if (t < 0.0)
        t = 0.0;
    if (r.maxDistance > 0.0 && t > r.maxDistance)
        t = r.maxDistance;
    out = r.origin + r.direction * t;
}

void Ray::_distanceSquared(const Ray &r, const Vector3 &p, double &out)
{
    Vector3 c;
    Ray::_closestPoint(r, p, c);
    out = Vector3::distanceSquared(p, c);
}

void Ray::_distance(const Ray &r, const Vector3 &p, double &out)
{
    double d2;
    Ray::_distanceSquared(r, p, d2);
    out = Math::sqrt(d2);
}

void Ray::_projection(const Ray &r, const Vector3 &p, double &out)
{
    out = Vector3::dot(p - r.origin, r.direction);
}

void Ray::_contains(const Ray &r, const Vector3 &p, bool &out)
{
    double t = Vector3::dot(p - r.origin, r.direction);
    if (t < 0.0)
    {
        out = false;
        return;
    }
    if (!r.withinMax(t))
    {
        out = false;
        return;
    }

    Vector3 proj = r.origin + r.direction * t;
    out = Vector3::distanceSquared(proj, p) < 1e-18;
}

void Ray::_reflect(const Ray &r, const Vector3 &normal, Ray &out)
{
    Vector3 n = normal.normalize();
    out.origin = r.origin;
    out.direction = r.direction - n * (2.0 * Vector3::dot(r.direction, n));
    out.maxDistance = r.maxDistance;
}

void Ray::_refract(const Ray &r, const Vector3 &normal, double eta, Ray &out)
{
    Vector3 n = normal.normalize();
    double nd = Vector3::dot(n, r.direction);
    double k = 1.0 - eta * eta * (1.0 - nd * nd);

    out.origin = r.origin;
    out.maxDistance = r.maxDistance;

    if (k < 0.0)
    {
        out.direction = Vector3::zero();
        return;
    }

    double s = eta * nd + Math::sqrt(k);
    out.direction = r.direction * eta - n * s;
}

Vector3 Ray::at(const Ray &r, double t)
{
    Vector3 out;
    Ray::_at(r, t, out);
    return out;
}
Ray Ray::reversed(const Ray &r)
{
    Ray out;
    Ray::_reversed(r, out);
    return out;
}
Ray Ray::normalized(const Ray &r)
{
    Ray out;
    Ray::_normalize(r, out);
    return out;
}
Vector3 Ray::closestPoint(const Ray &r, const Vector3 &p)
{
    Vector3 out;
    Ray::_closestPoint(r, p, out);
    return out;
}
double Ray::distanceSquared(const Ray &r, const Vector3 &p)
{
    double out;
    Ray::_distanceSquared(r, p, out);
    return out;
}
double Ray::distance(const Ray &r, const Vector3 &p)
{
    double out;
    Ray::_distance(r, p, out);
    return out;
}
double Ray::projection(const Ray &r, const Vector3 &p)
{
    double out;
    Ray::_projection(r, p, out);
    return out;
}
bool Ray::contains(const Ray &r, const Vector3 &p)
{
    bool out;
    Ray::_contains(r, p, out);
    return out;
}
Ray Ray::reflected(const Ray &r, const Vector3 &normal)
{
    Ray out;
    Ray::_reflect(r, normal, out);
    return out;
}
Ray Ray::refracted(const Ray &r, const Vector3 &normal, double eta)
{
    Ray out;
    Ray::_refract(r, normal, eta, out);
    return out;
}

Vector3 Ray::at(double t) const { return Ray::at(*this, t); }
Ray Ray::reversed() const { return Ray::reversed(*this); }
Ray Ray::normalized() const { return Ray::normalized(*this); }
Vector3 Ray::closestPoint(const Vector3 &p) const { return Ray::closestPoint(*this, p); }
double Ray::distanceSquared(const Vector3 &p) const { return Ray::distanceSquared(*this, p); }
double Ray::distance(const Vector3 &p) const { return Ray::distance(*this, p); }
double Ray::projection(const Vector3 &p) const { return Ray::projection(*this, p); }
bool Ray::contains(const Vector3 &p) const { return Ray::contains(*this, p); }
Ray Ray::reflected(const Vector3 &normal) const { return Ray::reflected(*this, normal); }
Ray Ray::refracted(const Vector3 &normal, double eta) const { return Ray::refracted(*this, normal, eta); }

bool Ray::withinMax(double t) const
{
    return maxDistance <= 0.0 || t <= maxDistance;
}

bool Ray::operator==(const Ray &o) const
{
    return origin == o.origin && direction == o.direction && maxDistance == o.maxDistance;
}

bool Ray::operator!=(const Ray &o) const
{
    return !(*this == o);
}