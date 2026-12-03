#pragma once

#include "Vector2.hpp"
#include "Vector3.hpp"

class Vertex
{
public:
    Vector3 position;
    Vector3 normal;
    Vector2 uv;
    Vector3 color;

    Vertex() = default;
    Vertex(const Vector3& position_, const Vector3& normal_,
           const Vector2& uv_, const Vector3& color_);

    static void _sum(const Vertex& a, const Vertex& b, Vertex& out);
    static void _sub(const Vertex& a, const Vertex& b, Vertex& out);
    static void _mul(const Vertex& a, double s, Vertex& out);
    static void _div(const Vertex& a, double s, Vertex& out);
    static void _neg(const Vertex& a, Vertex& out);
    static void _lerp(const Vertex& a, const Vertex& b, double t, Vertex& out);
    static void _min(const Vertex& a, const Vertex& b, Vertex& out);
    static void _max(const Vertex& a, const Vertex& b, Vertex& out);

    static void _dot(const Vertex& a, const Vertex& b, double& out);
    static void _lengthSquared(const Vertex& v, double& out);
    static void _length(const Vertex& v, double& out);
    static void _distanceSquared(const Vertex& a, const Vertex& b, double& out);
    static void _distance(const Vertex& a, const Vertex& b, double& out);

    static Vertex sum(const Vertex& a, const Vertex& b);
    static Vertex sub(const Vertex& a, const Vertex& b);
    static Vertex mul(const Vertex& a, double s);
    static Vertex div(const Vertex& a, double s);
    static Vertex neg(const Vertex& a);
    static Vertex lerp(const Vertex& a, const Vertex& b, double t);
    static Vertex min(const Vertex& a, const Vertex& b);
    static Vertex max(const Vertex& a, const Vertex& b);

    static double dot(const Vertex& a, const Vertex& b);
    static double lengthSquared(const Vertex& v);
    static double length(const Vertex& v);
    static double distanceSquared(const Vertex& a, const Vertex& b);
    static double distance(const Vertex& a, const Vertex& b);

    static Vertex zero();
    static Vertex one();

    Vertex sum(const Vertex& o) const;
    Vertex sub(const Vertex& o) const;
    Vertex mul(double s) const;
    Vertex div(double s) const;
    Vertex neg() const;
    Vertex lerp(const Vertex& o, double t) const;
    Vertex min(const Vertex& o) const;
    Vertex max(const Vertex& o) const;

    double dot(const Vertex& o) const;
    double lengthSquared() const;
    double length() const;
    double distanceSquared(const Vertex& o) const;
    double distance(const Vertex& o) const;

    Vertex operator+(const Vertex& o) const;
    Vertex operator-(const Vertex& o) const;
    Vertex operator*(double s) const;
    Vertex operator/(double s) const;
    Vertex operator-() const;

    Vertex& operator+=(const Vertex& o);
    Vertex& operator-=(const Vertex& o);
    Vertex& operator*=(double s);
    Vertex& operator/=(double s);

    bool operator==(const Vertex& o) const;
    bool operator!=(const Vertex& o) const;
};