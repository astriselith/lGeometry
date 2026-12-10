#pragma once

#include "Hit.hpp"


template <typename T>
Hit<T>::Hit(bool hit_, T t_, const Vector3<T> &point_,
         const Vector3<T> &normal_, const Vector2<T> &uv_, int objectId_)
    : hit(hit_), t(t_), point(point_), normal(normal_), uv(uv_), objectId(objectId_) {}

template <typename T>
void Hit<T>::_miss(Hit<T> &out)
{
    out.hit = false;
    out.t = Math::INF;
    out.point = Vector3<T>::zero();
    out.normal = Vector3<T>::zero();
    out.uv = Vector2<T>::zero();
    out.objectId = -1;
}

template <typename T>
void Hit<T>::_from(T t, const Vector3<T> &point, const Vector3<T> &normal, Hit<T> &out)
{
    out.hit = true;
    out.t = t;
    out.point = point;
    out.normal = normal;
    out.uv = Vector2<T>::zero();
    out.objectId = -1;
}

template <typename T>
void Hit<T>::_from(T t, const Vector3<T> &point, const Vector3<T> &normal,
                const Vector2<T> &uv, int objectId, Hit<T> &out)
{
    out.hit = true;
    out.t = t;
    out.point = point;
    out.normal = normal;
    out.uv = uv;
    out.objectId = objectId;
}

template <typename T>
void Hit<T>::_reversed(const Hit<T> &h, Hit<T> &out)
{
    out = h;
    out.normal = -h.normal;
}

template <typename T>
Hit<T> Hit<T>::miss()
{
    Hit<T> out;
    Hit<T>::_miss(out);
    return out;
}

template <typename T>
Hit<T> Hit<T>::from(T t, const Vector3<T> &point, const Vector3<T> &normal)
{
    Hit<T> out;
    Hit<T>::_from(t, point, normal, out);
    return out;
}

template <typename T>
Hit<T> Hit<T>::from(T t, const Vector3<T> &point, const Vector3<T> &normal, const Vector2<T> &uv)
{
    Hit<T> out;
    Hit<T>::_from(t, point, normal, uv, -1, out);
    return out;
}

template <typename T>
Hit<T> Hit<T>::from(T t, const Vector3<T> &point, const Vector3<T> &normal,
              const Vector2<T> &uv, int objectId)
{
    Hit<T> out;
    Hit<T>::_from(t, point, normal, uv, objectId, out);
    return out;
}

template <typename T>
Hit<T> Hit<T>::reversed(const Hit<T> &h)
{
    Hit<T> out;
    Hit<T>::_reversed(h, out);
    return out;
}

template <typename T>
bool Hit<T>::isValid() const { return hit; }
template <typename T>
T Hit<T>::distance() const { return t; }

template <typename T>
Hit<T> Hit<T>::reversed() const { return Hit<T>::reversed(*this); }

template <typename T>
bool Hit<T>::operator==(const Hit<T> &o) const
{
    if (hit != o.hit)
        return false;
    if (!hit)
        return true;
    return t == o.t && point == o.point && normal == o.normal && uv == o.uv && objectId == o.objectId;
}

template <typename T>
bool Hit<T>::operator!=(const Hit<T> &o) const
{
    return !(*this == o);
}
