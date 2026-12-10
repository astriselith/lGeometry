#pragma once

#include "Vertex.hpp"


template <typename T>
Vertex<T>::Vertex(const Vector3<T>& position_, const Vector3<T>& normal_,
               const Vector2<T>& uv_, const Vector3<T>& color_)
    : position(position_), normal(normal_), uv(uv_), color(color_) {}

template <typename T>
void Vertex<T>::_sum(const Vertex<T>& a, const Vertex<T>& b, Vertex<T>& out)
{
    out.position = a.position + b.position;
    out.normal   = a.normal   + b.normal;
    out.uv       = a.uv       + b.uv;
    out.color    = a.color    + b.color;
}

template <typename T>
void Vertex<T>::_sub(const Vertex<T>& a, const Vertex<T>& b, Vertex<T>& out)
{
    out.position = a.position - b.position;
    out.normal   = a.normal   - b.normal;
    out.uv       = a.uv       - b.uv;
    out.color    = a.color    - b.color;
}

template <typename T>
void Vertex<T>::_mul(const Vertex<T>& a, T s, Vertex<T>& out)
{
    out.position = a.position * s;
    out.normal   = a.normal   * s;
    out.uv       = a.uv       * s;
    out.color    = a.color    * s;
}

template <typename T>
void Vertex<T>::_div(const Vertex<T>& a, T s, Vertex<T>& out)
{
    out.position = a.position / s;
    out.normal   = a.normal   / s;
    out.uv       = a.uv       / s;
    out.color    = a.color    / s;
}

template <typename T>
void Vertex<T>::_neg(const Vertex<T>& a, Vertex<T>& out)
{
    out.position = -a.position;
    out.normal   = -a.normal;
    out.uv       = -a.uv;
    out.color    = -a.color;
}

template <typename T>
void Vertex<T>::_lerp(const Vertex<T>& a, const Vertex<T>& b, T t, Vertex<T>& out)
{
    out.position = Vector3<T>::lerp(a.position, b.position, t);
    out.normal   = Vector3<T>::lerp(a.normal,   b.normal,   t);
    out.uv       = Vector2<T>::lerp(a.uv,       b.uv,       t);
    out.color    = Vector3<T>::lerp(a.color,    b.color,    t);
}

template <typename T>
void Vertex<T>::_min(const Vertex<T>& a, const Vertex<T>& b, Vertex<T>& out)
{
    out.position = Vector3<T>::min(a.position, b.position);
    out.normal   = Vector3<T>::min(a.normal,   b.normal);
    out.uv       = Vector2<T>::min(a.uv,       b.uv);
    out.color    = Vector3<T>::min(a.color,    b.color);
}

template <typename T>
void Vertex<T>::_max(const Vertex<T>& a, const Vertex<T>& b, Vertex<T>& out)
{
    out.position = Vector3<T>::max(a.position, b.position);
    out.normal   = Vector3<T>::max(a.normal,   b.normal);
    out.uv       = Vector2<T>::max(a.uv,       b.uv);
    out.color    = Vector3<T>::max(a.color,    b.color);
}

template <typename T>
void Vertex<T>::_dot(const Vertex<T>& a, const Vertex<T>& b, T& out)
{
    out = a.position.x*b.position.x + a.position.y*b.position.y + a.position.z*b.position.z
        + a.normal.x  *b.normal.x   + a.normal.y  *b.normal.y   + a.normal.z  *b.normal.z
        + a.uv.x      *b.uv.x       + a.uv.y      *b.uv.y
        + a.color.x   *b.color.x    + a.color.y   *b.color.y    + a.color.z   *b.color.z;
}

template <typename T>
void Vertex<T>::_lengthSquared(const Vertex<T>& v, T& out)
{
    out = v.position.x*v.position.x + v.position.y*v.position.y + v.position.z*v.position.z
        + v.normal.x  *v.normal.x   + v.normal.y  *v.normal.y   + v.normal.z  *v.normal.z
        + v.uv.x      *v.uv.x       + v.uv.y      *v.uv.y
        + v.color.x   *v.color.x    + v.color.y   *v.color.y    + v.color.z   *v.color.z;
}

template <typename T>
void Vertex<T>::_length(const Vertex<T>& v, T& out)
{
    T l2;
    Vertex<T>::_lengthSquared(v, l2);
    out = Math::sqrt(l2);
}

template <typename T>
void Vertex<T>::_distanceSquared(const Vertex<T>& a, const Vertex<T>& b, T& out)
{
    T dx = a.position.x - b.position.x;
    T dy = a.position.y - b.position.y;
    T dz = a.position.z - b.position.z;
    out = dx*dx + dy*dy + dz*dz;
}

template <typename T>
void Vertex<T>::_distance(const Vertex<T>& a, const Vertex<T>& b, T& out)
{
    T d2;
    Vertex<T>::_distanceSquared(a, b, d2);
    out = Math::sqrt(d2);
}

template <typename T>
Vertex<T> Vertex<T>::sum(const Vertex<T>& a, const Vertex<T>& b)
{
    Vertex<T> out;
    Vertex<T>::_sum(a, b, out);
    return out;
}

template <typename T>
Vertex<T> Vertex<T>::sub(const Vertex<T>& a, const Vertex<T>& b)
{
    Vertex<T> out;
    Vertex<T>::_sub(a, b, out);
    return out;
}

template <typename T>
Vertex<T> Vertex<T>::mul(const Vertex<T>& a, T s)
{
    Vertex<T> out;
    Vertex<T>::_mul(a, s, out);
    return out;
}

template <typename T>
Vertex<T> Vertex<T>::div(const Vertex<T>& a, T s)
{
    Vertex<T> out;
    Vertex<T>::_div(a, s, out);
    return out;
}

template <typename T>
Vertex<T> Vertex<T>::neg(const Vertex<T>& a)
{
    Vertex<T> out;
    Vertex<T>::_neg(a, out);
    return out;
}

template <typename T>
Vertex<T> Vertex<T>::lerp(const Vertex<T>& a, const Vertex<T>& b, T t)
{
    Vertex<T> out;
    Vertex<T>::_lerp(a, b, t, out);
    return out;
}

template <typename T>
Vertex<T> Vertex<T>::min(const Vertex<T>& a, const Vertex<T>& b)
{
    Vertex<T> out;
    Vertex<T>::_min(a, b, out);
    return out;
}

template <typename T>
Vertex<T> Vertex<T>::max(const Vertex<T>& a, const Vertex<T>& b)
{
    Vertex<T> out;
    Vertex<T>::_max(a, b, out);
    return out;
}

template <typename T>
T Vertex<T>::dot(const Vertex<T>& a, const Vertex<T>& b)
{
    T out;
    Vertex<T>::_dot(a, b, out);
    return out;
}

template <typename T>
T Vertex<T>::lengthSquared(const Vertex<T>& v)
{
    T out;
    Vertex<T>::_lengthSquared(v, out);
    return out;
}

template <typename T>
T Vertex<T>::length(const Vertex<T>& v)
{
    T out;
    Vertex<T>::_length(v, out);
    return out;
}

template <typename T>
T Vertex<T>::distanceSquared(const Vertex<T>& a, const Vertex<T>& b)
{
    T out;
    Vertex<T>::_distanceSquared(a, b, out);
    return out;
}

template <typename T>
T Vertex<T>::distance(const Vertex<T>& a, const Vertex<T>& b)
{
    T out;
    Vertex<T>::_distance(a, b, out);
    return out;
}

template <typename T>
Vertex<T> Vertex<T>::zero()
{
    return Vertex<T>{Vector3<T>::zero(), Vector3<T>::zero(), Vector2<T>::zero(), Vector3<T>::zero()};
}

template <typename T>
Vertex<T> Vertex<T>::one()
{
    return Vertex<T>{Vector3<T>::one(), Vector3<T>::one(), Vector2<T>::one(), Vector3<T>::one()};
}

template <typename T>
Vertex<T> Vertex<T>::sum(const Vertex<T>& o) const { return Vertex<T>::sum(*this, o); }
template <typename T>
Vertex<T> Vertex<T>::sub(const Vertex<T>& o) const { return Vertex<T>::sub(*this, o); }
template <typename T>
Vertex<T> Vertex<T>::mul(T s) const { return Vertex<T>::mul(*this, s); }
template <typename T>
Vertex<T> Vertex<T>::div(T s) const { return Vertex<T>::div(*this, s); }
template <typename T>
Vertex<T> Vertex<T>::neg() const { return Vertex<T>::neg(*this); }
template <typename T>
Vertex<T> Vertex<T>::lerp(const Vertex<T>& o, T t) const { return Vertex<T>::lerp(*this, o, t); }
template <typename T>
Vertex<T> Vertex<T>::min(const Vertex<T>& o) const { return Vertex<T>::min(*this, o); }
template <typename T>
Vertex<T> Vertex<T>::max(const Vertex<T>& o) const { return Vertex<T>::max(*this, o); }

template <typename T>
T Vertex<T>::dot(const Vertex<T>& o) const { return Vertex<T>::dot(*this, o); }
template <typename T>
T Vertex<T>::lengthSquared() const { return Vertex<T>::lengthSquared(*this); }
template <typename T>
T Vertex<T>::length() const { return Vertex<T>::length(*this); }
template <typename T>
T Vertex<T>::distanceSquared(const Vertex<T>& o) const { return Vertex<T>::distanceSquared(*this, o); }
template <typename T>
T Vertex<T>::distance(const Vertex<T>& o) const { return Vertex<T>::distance(*this, o); }

template <typename T>
Vertex<T> Vertex<T>::operator+(const Vertex<T>& o) const { return Vertex<T>::sum(*this, o); }
template <typename T>
Vertex<T> Vertex<T>::operator-(const Vertex<T>& o) const { return Vertex<T>::sub(*this, o); }
template <typename T>
Vertex<T> Vertex<T>::operator*(T s) const { return Vertex<T>::mul(*this, s); }
template <typename T>
Vertex<T> Vertex<T>::operator/(T s) const { return Vertex<T>::div(*this, s); }
template <typename T>
Vertex<T> Vertex<T>::operator-() const { return Vertex<T>::neg(*this); }

template <typename T>
Vertex<T>& Vertex<T>::operator+=(const Vertex<T>& o)
{
    Vertex<T>::_sum(*this, o, *this);
    return *this;
}

template <typename T>
Vertex<T>& Vertex<T>::operator-=(const Vertex<T>& o)
{
    Vertex<T>::_sub(*this, o, *this);
    return *this;
}

template <typename T>
Vertex<T>& Vertex<T>::operator*=(T s)
{
    Vertex<T>::_mul(*this, s, *this);
    return *this;
}

template <typename T>
Vertex<T>& Vertex<T>::operator/=(T s)
{
    Vertex<T>::_div(*this, s, *this);
    return *this;
}

template <typename T>
bool Vertex<T>::operator==(const Vertex<T>& o) const
{
    return position == o.position
        && normal   == o.normal
        && uv       == o.uv
        && color    == o.color;
}

template <typename T>
bool Vertex<T>::operator!=(const Vertex<T>& o) const
{
    return !(*this == o);
}
