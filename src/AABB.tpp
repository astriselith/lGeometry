#pragma once

#include "AABB.hpp"


template <typename T>
AABB<T>::AABB(const Vector3<T>& min_, const Vector3<T>& max_)
    : min(min_), max(max_) {}

template <typename T>
void AABB<T>::_empty(AABB<T>& out)
{
    out.min = Vector3<T>{static_cast<T>(Math::INF), static_cast<T>(Math::INF), static_cast<T>(Math::INF)};
    out.max = Vector3<T>{static_cast<T>(-Math::INF), static_cast<T>(-Math::INF), static_cast<T>(-Math::INF)};
}

template <typename T>
void AABB<T>::_infinite(AABB<T>& out)
{
    out.min = Vector3<T>{static_cast<T>(-Math::INF), static_cast<T>(-Math::INF), static_cast<T>(-Math::INF)};
    out.max = Vector3<T>{static_cast<T>(Math::INF), static_cast<T>(Math::INF), static_cast<T>(Math::INF)};
}

template <typename T>
void AABB<T>::_fromCenterExtents(const Vector3<T>& c, const Vector3<T>& e, AABB<T>& out)
{
    out.min = c - e;
    out.max = c + e;
}

template <typename T>
void AABB<T>::_fromPoints(const Vector3<T>* pts, size_t count, AABB<T>& out)
{
    AABB<T>::_empty(out);
    for (size_t i = 0; i < count; ++i)
        AABB<T>::_expand(out, pts[i], out);
}

template <typename T>
void AABB<T>::_center(const AABB<T>& b, Vector3<T>& out)
{
    out = (b.min + b.max) * 0.5;
}

template <typename T>
void AABB<T>::_extents(const AABB<T>& b, Vector3<T>& out)
{
    out = (b.max - b.min) * 0.5;
}

template <typename T>
void AABB<T>::_size(const AABB<T>& b, Vector3<T>& out)
{
    out = b.max - b.min;
}

template <typename T>
void AABB<T>::_volume(const AABB<T>& b, T& out)
{
    Vector3<T> s;
    AABB<T>::_size(b, s);
    out = s.x * s.y * s.z;
}

template <typename T>
void AABB<T>::_expand(const AABB<T>& b, const Vector3<T>& p, AABB<T>& out)
{
    out.min = Vector3<T>::min(b.min, p);
    out.max = Vector3<T>::max(b.max, p);
}

template <typename T>
void AABB<T>::_expand(const AABB<T>& b, const AABB<T>& o, AABB<T>& out)
{
    out.min = Vector3<T>::min(b.min, o.min);
    out.max = Vector3<T>::max(b.max, o.max);
}

template <typename T>
void AABB<T>::_merge(const AABB<T>& a, const AABB<T>& b, AABB<T>& out)
{
    AABB<T>::_expand(a, b, out);
}

template <typename T>
void AABB<T>::_contains(const AABB<T>& b, const Vector3<T>& p, bool& out)
{
    out = p.x >= b.min.x && p.x <= b.max.x
       && p.y >= b.min.y && p.y <= b.max.y
       && p.z >= b.min.z && p.z <= b.max.z;
}

template <typename T>
void AABB<T>::_contains(const AABB<T>& b, const AABB<T>& o, bool& out)
{
    out = o.min.x >= b.min.x && o.max.x <= b.max.x
       && o.min.y >= b.min.y && o.max.y <= b.max.y
       && o.min.z >= b.min.z && o.max.z <= b.max.z;
}

template <typename T>
void AABB<T>::_intersects(const AABB<T>& a, const AABB<T>& b, bool& out)
{
    out = a.min.x <= b.max.x && a.max.x >= b.min.x
       && a.min.y <= b.max.y && a.max.y >= b.min.y
       && a.min.z <= b.max.z && a.max.z >= b.min.z;
}

template <typename T>
void AABB<T>::_closestPoint(const AABB<T>& b, const Vector3<T>& p, Vector3<T>& out)
{
    out.x = Math::clamp(p.x, b.min.x, b.max.x);
    out.y = Math::clamp(p.y, b.min.y, b.max.y);
    out.z = Math::clamp(p.z, b.min.z, b.max.z);
}

template <typename T>
void AABB<T>::_distanceSquared(const AABB<T>& b, const Vector3<T>& p, T& out)
{
    Vector3<T> c;
    AABB<T>::_closestPoint(b, p, c);
    out = Vector3<T>::distanceSquared(p, c);
}

template <typename T>
void AABB<T>::_distance(const AABB<T>& b, const Vector3<T>& p, T& out)
{
    T d2;
    AABB<T>::_distanceSquared(b, p, d2);
    out = Math::sqrt(d2);
}

template <typename T>
void AABB<T>::_corner(const AABB<T>& b, int i, Vector3<T>& out)
{
    out.x = (i & 1) ? b.max.x : b.min.x;
    out.y = (i & 2) ? b.max.y : b.min.y;
    out.z = (i & 4) ? b.max.z : b.min.z;
}

template <typename T>
AABB<T> AABB<T>::empty()
{
    AABB<T> out;
    AABB<T>::_empty(out);
    return out;
}

template <typename T>
AABB<T> AABB<T>::infinite()
{
    AABB<T> out;
    AABB<T>::_infinite(out);
    return out;
}

template <typename T>
AABB<T> AABB<T>::fromCenterExtents(const Vector3<T>& c, const Vector3<T>& e)
{
    AABB<T> out;
    AABB<T>::_fromCenterExtents(c, e, out);
    return out;
}

template <typename T>
AABB<T> AABB<T>::fromPoints(const Vector3<T>* pts, size_t count)
{
    AABB<T> out;
    AABB<T>::_fromPoints(pts, count, out);
    return out;
}

template <typename T>
Vector3<T> AABB<T>::center(const AABB<T>& b)
{
    Vector3<T> out;
    AABB<T>::_center(b, out);
    return out;
}

template <typename T>
Vector3<T> AABB<T>::extents(const AABB<T>& b)
{
    Vector3<T> out;
    AABB<T>::_extents(b, out);
    return out;
}

template <typename T>
Vector3<T> AABB<T>::size(const AABB<T>& b)
{
    Vector3<T> out;
    AABB<T>::_size(b, out);
    return out;
}

template <typename T>
T AABB<T>::volume(const AABB<T>& b)
{
    T out;
    AABB<T>::_volume(b, out);
    return out;
}

template <typename T>
AABB<T> AABB<T>::expanded(const AABB<T>& b, const Vector3<T>& p)
{
    AABB<T> out;
    AABB<T>::_expand(b, p, out);
    return out;
}

template <typename T>
AABB<T> AABB<T>::expanded(const AABB<T>& b, const AABB<T>& o)
{
    AABB<T> out;
    AABB<T>::_expand(b, o, out);
    return out;
}

template <typename T>
AABB<T> AABB<T>::merged(const AABB<T>& a, const AABB<T>& b)
{
    AABB<T> out;
    AABB<T>::_merge(a, b, out);
    return out;
}

template <typename T>
bool AABB<T>::contains(const AABB<T>& b, const Vector3<T>& p)
{
    bool out;
    AABB<T>::_contains(b, p, out);
    return out;
}

template <typename T>
bool AABB<T>::contains(const AABB<T>& b, const AABB<T>& o)
{
    bool out;
    AABB<T>::_contains(b, o, out);
    return out;
}

template <typename T>
bool AABB<T>::intersects(const AABB<T>& a, const AABB<T>& b)
{
    bool out;
    AABB<T>::_intersects(a, b, out);
    return out;
}

template <typename T>
Vector3<T> AABB<T>::closestPoint(const AABB<T>& b, const Vector3<T>& p)
{
    Vector3<T> out;
    AABB<T>::_closestPoint(b, p, out);
    return out;
}

template <typename T>
T AABB<T>::distanceSquared(const AABB<T>& b, const Vector3<T>& p)
{
    T out;
    AABB<T>::_distanceSquared(b, p, out);
    return out;
}

template <typename T>
T AABB<T>::distance(const AABB<T>& b, const Vector3<T>& p)
{
    T out;
    AABB<T>::_distance(b, p, out);
    return out;
}

template <typename T>
Vector3<T> AABB<T>::corner(const AABB<T>& b, int i)
{
    Vector3<T> out;
    AABB<T>::_corner(b, i, out);
    return out;
}

template <typename T>
Vector3<T> AABB<T>::center() const { return AABB<T>::center(*this); }
template <typename T>
Vector3<T> AABB<T>::extents() const { return AABB<T>::extents(*this); }
template <typename T>
Vector3<T> AABB<T>::size() const { return AABB<T>::size(*this); }
template <typename T>
T  AABB<T>::volume() const { return AABB<T>::volume(*this); }

template <typename T>
AABB<T> AABB<T>::expanded(const Vector3<T>& p) const { return AABB<T>::expanded(*this, p); }
template <typename T>
AABB<T> AABB<T>::expanded(const AABB<T>& o) const { return AABB<T>::expanded(*this, o); }
template <typename T>
AABB<T> AABB<T>::merged(const AABB<T>& o) const { return AABB<T>::merged(*this, o); }

template <typename T>
bool AABB<T>::contains(const Vector3<T>& p) const { return AABB<T>::contains(*this, p); }
template <typename T>
bool AABB<T>::contains(const AABB<T>& o) const { return AABB<T>::contains(*this, o); }
template <typename T>
bool AABB<T>::intersects(const AABB<T>& o) const { return AABB<T>::intersects(*this, o); }

template <typename T>
Vector3<T> AABB<T>::closestPoint(const Vector3<T>& p) const { return AABB<T>::closestPoint(*this, p); }
template <typename T>
T  AABB<T>::distanceSquared(const Vector3<T>& p) const { return AABB<T>::distanceSquared(*this, p); }
template <typename T>
T  AABB<T>::distance(const Vector3<T>& p) const { return AABB<T>::distance(*this, p); }

template <typename T>
Vector3<T> AABB<T>::corner(int i) const { return AABB<T>::corner(*this, i); }

template <typename T>
bool AABB<T>::operator==(const AABB<T>& o) const
{
    return min == o.min && max == o.max;
}

template <typename T>
bool AABB<T>::operator!=(const AABB<T>& o) const
{
    return !(*this == o);
}
