#pragma once

#include "Vector2.hpp"
#include "Vector3.hpp"
#include "Math.hpp"

class Hit
{
public:
    bool hit = false;
    double t = Math::INF;
    Vector3 point;
    Vector3 normal;
    Vector2 uv;
    int objectId = -1;

    Hit() = default;
    Hit(bool hit_, double t_, const Vector3 &point_,
        const Vector3 &normal_, const Vector2 &uv_, int objectId_);

    static void _miss(Hit &out);
    static void _from(double t, const Vector3 &point, const Vector3 &normal, Hit &out);
    static void _from(double t, const Vector3 &point, const Vector3 &normal,
                      const Vector2 &uv, int objectId, Hit &out);
    static void _reversed(const Hit &h, Hit &out);

    static Hit miss();
    static Hit from(double t, const Vector3 &point, const Vector3 &normal);
    static Hit from(double t, const Vector3 &point, const Vector3 &normal, const Vector2 &uv);
    static Hit from(double t, const Vector3 &point, const Vector3 &normal,
                    const Vector2 &uv, int objectId);
    static Hit reversed(const Hit &h);

    bool isValid() const;
    double distance() const;

    Hit reversed() const;

    bool operator==(const Hit &o) const;
    bool operator!=(const Hit &o) const;
};