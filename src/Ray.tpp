#pragma once

#include "Ray.hpp"


template <typename T>
Ray<T>::Ray(const Vector3<T> &origin_, const Vector3<T> &direction_, T maxDistance_)
    : origin(origin_), direction(direction_), maxDistance(maxDistance_)
{
    if (this->direction.lengthSquared() > 0.0)
        this->direction = this->direction.normalize();
}

template <typename T>
void Ray<T>::_at(const Ray<T> &r, T t, Vector3<T> &out)
{
    out = r.origin + r.direction * t;
}

template <typename T>
void Ray<T>::_reversed(const Ray<T> &r, Ray<T> &out)
{
    out.origin = r.origin;
    out.direction = -r.direction;
}

template <typename T>
void Ray<T>::_normalize(const Ray<T> &r, Ray<T> &out)
{
    out.origin = r.origin;
    T len = r.direction.length();
    if (len > 0.0)
        out.direction = r.direction / len;
    else
        out.direction = Vector3<T>::zero();
}

template <typename T>
void Ray<T>::_closestPoint(const Ray<T> &r, const Vector3<T> &p, Vector3<T> &out)
{
    T t = Vector3<T>::dot(p - r.origin, r.direction);
    if (t < 0.0)
        t = 0.0;
    if (r.maxDistance > 0.0 && t > r.maxDistance)
        t = r.maxDistance;
    out = r.origin + r.direction * t;
}

template <typename T>
void Ray<T>::_distanceSquared(const Ray<T> &r, const Vector3<T> &p, T &out)
{
    Vector3<T> c;
    Ray<T>::_closestPoint(r, p, c);
    out = Vector3<T>::distanceSquared(p, c);
}

template <typename T>
void Ray<T>::_distance(const Ray<T> &r, const Vector3<T> &p, T &out)
{
    T d2;
    Ray<T>::_distanceSquared(r, p, d2);
    out = Math::sqrt(d2);
}

template <typename T>
void Ray<T>::_projection(const Ray<T> &r, const Vector3<T> &p, T &out)
{
    out = Vector3<T>::dot(p - r.origin, r.direction);
}

template <typename T>
void Ray<T>::_contains(const Ray<T> &r, const Vector3<T> &p, bool &out)
{
    T t = Vector3<T>::dot(p - r.origin, r.direction);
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

    Vector3<T> proj = r.origin + r.direction * t;
    out = Vector3<T>::distanceSquared(proj, p) < 1e-18;
}

template <typename T>
void Ray<T>::_reflect(const Ray<T> &r, const Vector3<T> &normal, Ray<T> &out)
{
    Vector3<T> n = normal.normalize();
    out.origin = r.origin;
    out.direction = r.direction - n * (2.0 * Vector3<T>::dot(r.direction, n));
    out.maxDistance = r.maxDistance;
}

template <typename T>
void Ray<T>::_refract(const Ray<T> &r, const Vector3<T> &normal, T eta, Ray<T> &out)
{
    Vector3<T> n = normal.normalize();
    T nd = Vector3<T>::dot(n, r.direction);
    T k = 1.0 - eta * eta * (1.0 - nd * nd);

    out.origin = r.origin;
    out.maxDistance = r.maxDistance;

    if (k < 0.0)
    {
        out.direction = Vector3<T>::zero();
        return;
    }

    T s = eta * nd + Math::sqrt(k);
    out.direction = r.direction * eta - n * s;
}

template <typename T>
Vector3<T> Ray<T>::at(const Ray<T> &r, T t)
{
    Vector3<T> out;
    Ray<T>::_at(r, t, out);
    return out;
}
template <typename T>
Ray<T> Ray<T>::reversed(const Ray<T> &r)
{
    Ray<T> out;
    Ray<T>::_reversed(r, out);
    return out;
}
template <typename T>
Ray<T> Ray<T>::normalized(const Ray<T> &r)
{
    Ray<T> out;
    Ray<T>::_normalize(r, out);
    return out;
}
template <typename T>
Vector3<T> Ray<T>::closestPoint(const Ray<T> &r, const Vector3<T> &p)
{
    Vector3<T> out;
    Ray<T>::_closestPoint(r, p, out);
    return out;
}
template <typename T>
T Ray<T>::distanceSquared(const Ray<T> &r, const Vector3<T> &p)
{
    T out;
    Ray<T>::_distanceSquared(r, p, out);
    return out;
}
template <typename T>
T Ray<T>::distance(const Ray<T> &r, const Vector3<T> &p)
{
    T out;
    Ray<T>::_distance(r, p, out);
    return out;
}
template <typename T>
T Ray<T>::projection(const Ray<T> &r, const Vector3<T> &p)
{
    T out;
    Ray<T>::_projection(r, p, out);
    return out;
}
template <typename T>
bool Ray<T>::contains(const Ray<T> &r, const Vector3<T> &p)
{
    bool out;
    Ray<T>::_contains(r, p, out);
    return out;
}
template <typename T>
Ray<T> Ray<T>::reflected(const Ray<T> &r, const Vector3<T> &normal)
{
    Ray<T> out;
    Ray<T>::_reflect(r, normal, out);
    return out;
}
template <typename T>
Ray<T> Ray<T>::refracted(const Ray<T> &r, const Vector3<T> &normal, T eta)
{
    Ray<T> out;
    Ray<T>::_refract(r, normal, eta, out);
    return out;
}

template <typename T>
Vector3<T> Ray<T>::at(T t) const { return Ray<T>::at(*this, t); }
template <typename T>
Ray<T> Ray<T>::reversed() const { return Ray<T>::reversed(*this); }
template <typename T>
Ray<T> Ray<T>::normalized() const { return Ray<T>::normalized(*this); }
template <typename T>
Vector3<T> Ray<T>::closestPoint(const Vector3<T> &p) const { return Ray<T>::closestPoint(*this, p); }
template <typename T>
T Ray<T>::distanceSquared(const Vector3<T> &p) const { return Ray<T>::distanceSquared(*this, p); }
template <typename T>
T Ray<T>::distance(const Vector3<T> &p) const { return Ray<T>::distance(*this, p); }
template <typename T>
T Ray<T>::projection(const Vector3<T> &p) const { return Ray<T>::projection(*this, p); }
template <typename T>
bool Ray<T>::contains(const Vector3<T> &p) const { return Ray<T>::contains(*this, p); }
template <typename T>
Ray<T> Ray<T>::reflected(const Vector3<T> &normal) const { return Ray<T>::reflected(*this, normal); }
template <typename T>
Ray<T> Ray<T>::refracted(const Vector3<T> &normal, T eta) const { return Ray<T>::refracted(*this, normal, eta); }

template <typename T>
bool Ray<T>::withinMax(T t) const
{
    return maxDistance <= 0.0 || t <= maxDistance;
}

template <typename T>
bool Ray<T>::operator==(const Ray<T> &o) const
{
    return origin == o.origin && direction == o.direction && maxDistance == o.maxDistance;
}

template <typename T>
bool Ray<T>::operator!=(const Ray<T> &o) const
{
    return !(*this == o);
}
