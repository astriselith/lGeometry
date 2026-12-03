#include "Vertex.hpp"
#include "Math.hpp" 

Vertex::Vertex(const Vector3& position_, const Vector3& normal_,
               const Vector2& uv_, const Vector3& color_)
    : position(position_), normal(normal_), uv(uv_), color(color_) {}

void Vertex::_sum(const Vertex& a, const Vertex& b, Vertex& out)
{
    out.position = a.position + b.position;
    out.normal   = a.normal   + b.normal;
    out.uv       = a.uv       + b.uv;
    out.color    = a.color    + b.color;
}

void Vertex::_sub(const Vertex& a, const Vertex& b, Vertex& out)
{
    out.position = a.position - b.position;
    out.normal   = a.normal   - b.normal;
    out.uv       = a.uv       - b.uv;
    out.color    = a.color    - b.color;
}

void Vertex::_mul(const Vertex& a, double s, Vertex& out)
{
    out.position = a.position * s;
    out.normal   = a.normal   * s;
    out.uv       = a.uv       * s;
    out.color    = a.color    * s;
}

void Vertex::_div(const Vertex& a, double s, Vertex& out)
{
    out.position = a.position / s;
    out.normal   = a.normal   / s;
    out.uv       = a.uv       / s;
    out.color    = a.color    / s;
}

void Vertex::_neg(const Vertex& a, Vertex& out)
{
    out.position = -a.position;
    out.normal   = -a.normal;
    out.uv       = -a.uv;
    out.color    = -a.color;
}

void Vertex::_lerp(const Vertex& a, const Vertex& b, double t, Vertex& out)
{
    out.position = Vector3::lerp(a.position, b.position, t);
    out.normal   = Vector3::lerp(a.normal,   b.normal,   t);
    out.uv       = Vector2::lerp(a.uv,       b.uv,       t);
    out.color    = Vector3::lerp(a.color,    b.color,    t);
}

void Vertex::_min(const Vertex& a, const Vertex& b, Vertex& out)
{
    out.position = Vector3::min(a.position, b.position);
    out.normal   = Vector3::min(a.normal,   b.normal);
    out.uv       = Vector2::min(a.uv,       b.uv);
    out.color    = Vector3::min(a.color,    b.color);
}

void Vertex::_max(const Vertex& a, const Vertex& b, Vertex& out)
{
    out.position = Vector3::max(a.position, b.position);
    out.normal   = Vector3::max(a.normal,   b.normal);
    out.uv       = Vector2::max(a.uv,       b.uv);
    out.color    = Vector3::max(a.color,    b.color);
}

void Vertex::_dot(const Vertex& a, const Vertex& b, double& out)
{
    out = a.position.x*b.position.x + a.position.y*b.position.y + a.position.z*b.position.z
        + a.normal.x  *b.normal.x   + a.normal.y  *b.normal.y   + a.normal.z  *b.normal.z
        + a.uv.x      *b.uv.x       + a.uv.y      *b.uv.y
        + a.color.x   *b.color.x    + a.color.y   *b.color.y    + a.color.z   *b.color.z;
}

void Vertex::_lengthSquared(const Vertex& v, double& out)
{
    out = v.position.x*v.position.x + v.position.y*v.position.y + v.position.z*v.position.z
        + v.normal.x  *v.normal.x   + v.normal.y  *v.normal.y   + v.normal.z  *v.normal.z
        + v.uv.x      *v.uv.x       + v.uv.y      *v.uv.y
        + v.color.x   *v.color.x    + v.color.y   *v.color.y    + v.color.z   *v.color.z;
}

void Vertex::_length(const Vertex& v, double& out)
{
    double l2;
    Vertex::_lengthSquared(v, l2);
    out = Math::sqrt(l2);
}

void Vertex::_distanceSquared(const Vertex& a, const Vertex& b, double& out)
{
    double dx = a.position.x - b.position.x;
    double dy = a.position.y - b.position.y;
    double dz = a.position.z - b.position.z;
    out = dx*dx + dy*dy + dz*dz;
}

void Vertex::_distance(const Vertex& a, const Vertex& b, double& out)
{
    double d2;
    Vertex::_distanceSquared(a, b, d2);
    out = Math::sqrt(d2);
}

Vertex Vertex::sum(const Vertex& a, const Vertex& b)
{
    Vertex out;
    Vertex::_sum(a, b, out);
    return out;
}

Vertex Vertex::sub(const Vertex& a, const Vertex& b)
{
    Vertex out;
    Vertex::_sub(a, b, out);
    return out;
}

Vertex Vertex::mul(const Vertex& a, double s)
{
    Vertex out;
    Vertex::_mul(a, s, out);
    return out;
}

Vertex Vertex::div(const Vertex& a, double s)
{
    Vertex out;
    Vertex::_div(a, s, out);
    return out;
}

Vertex Vertex::neg(const Vertex& a)
{
    Vertex out;
    Vertex::_neg(a, out);
    return out;
}

Vertex Vertex::lerp(const Vertex& a, const Vertex& b, double t)
{
    Vertex out;
    Vertex::_lerp(a, b, t, out);
    return out;
}

Vertex Vertex::min(const Vertex& a, const Vertex& b)
{
    Vertex out;
    Vertex::_min(a, b, out);
    return out;
}

Vertex Vertex::max(const Vertex& a, const Vertex& b)
{
    Vertex out;
    Vertex::_max(a, b, out);
    return out;
}

double Vertex::dot(const Vertex& a, const Vertex& b)
{
    double out;
    Vertex::_dot(a, b, out);
    return out;
}

double Vertex::lengthSquared(const Vertex& v)
{
    double out;
    Vertex::_lengthSquared(v, out);
    return out;
}

double Vertex::length(const Vertex& v)
{
    double out;
    Vertex::_length(v, out);
    return out;
}

double Vertex::distanceSquared(const Vertex& a, const Vertex& b)
{
    double out;
    Vertex::_distanceSquared(a, b, out);
    return out;
}

double Vertex::distance(const Vertex& a, const Vertex& b)
{
    double out;
    Vertex::_distance(a, b, out);
    return out;
}

Vertex Vertex::zero()
{
    return Vertex{Vector3::zero(), Vector3::zero(), Vector2::zero(), Vector3::zero()};
}

Vertex Vertex::one()
{
    return Vertex{Vector3::one(), Vector3::one(), Vector2::one(), Vector3::one()};
}

Vertex Vertex::sum(const Vertex& o) const { return Vertex::sum(*this, o); }
Vertex Vertex::sub(const Vertex& o) const { return Vertex::sub(*this, o); }
Vertex Vertex::mul(double s) const { return Vertex::mul(*this, s); }
Vertex Vertex::div(double s) const { return Vertex::div(*this, s); }
Vertex Vertex::neg() const { return Vertex::neg(*this); }
Vertex Vertex::lerp(const Vertex& o, double t) const { return Vertex::lerp(*this, o, t); }
Vertex Vertex::min(const Vertex& o) const { return Vertex::min(*this, o); }
Vertex Vertex::max(const Vertex& o) const { return Vertex::max(*this, o); }

double Vertex::dot(const Vertex& o) const { return Vertex::dot(*this, o); }
double Vertex::lengthSquared() const { return Vertex::lengthSquared(*this); }
double Vertex::length() const { return Vertex::length(*this); }
double Vertex::distanceSquared(const Vertex& o) const { return Vertex::distanceSquared(*this, o); }
double Vertex::distance(const Vertex& o) const { return Vertex::distance(*this, o); }

Vertex Vertex::operator+(const Vertex& o) const { return Vertex::sum(*this, o); }
Vertex Vertex::operator-(const Vertex& o) const { return Vertex::sub(*this, o); }
Vertex Vertex::operator*(double s) const { return Vertex::mul(*this, s); }
Vertex Vertex::operator/(double s) const { return Vertex::div(*this, s); }
Vertex Vertex::operator-() const { return Vertex::neg(*this); }

Vertex& Vertex::operator+=(const Vertex& o)
{
    Vertex::_sum(*this, o, *this);
    return *this;
}

Vertex& Vertex::operator-=(const Vertex& o)
{
    Vertex::_sub(*this, o, *this);
    return *this;
}

Vertex& Vertex::operator*=(double s)
{
    Vertex::_mul(*this, s, *this);
    return *this;
}

Vertex& Vertex::operator/=(double s)
{
    Vertex::_div(*this, s, *this);
    return *this;
}

bool Vertex::operator==(const Vertex& o) const
{
    return position == o.position
        && normal   == o.normal
        && uv       == o.uv
        && color    == o.color;
}

bool Vertex::operator!=(const Vertex& o) const
{
    return !(*this == o);
}