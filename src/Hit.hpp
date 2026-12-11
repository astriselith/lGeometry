#pragma once

#include "macro.h"
#include "Vector2.hpp"
#include "Vector3.hpp"
#include "Math.hpp"

#include <type_traits>

template <typename T>
class Hit
{
    static_assert(std::is_arithmetic_v<T>, "Hit<T> requires an arithmetic type");
public:
    bool hit = false;
    T t = Math::INF;
    Vector3<T> point;
    Vector3<T> normal;
    Vector2<T> uv;
    int objectId = -1;

    Hit() = default;
    Hit(bool hit_, T t_, const Vector3<T> &point_,
        const Vector3<T> &normal_, const Vector2<T> &uv_, int objectId_);

    static void _miss(Hit<T> &out);
    static void _from(T t, const Vector3<T> &point, const Vector3<T> &normal, Hit<T> &out);
    static void _from(T t, const Vector3<T> &point, const Vector3<T> &normal,
                      const Vector2<T> &uv, int objectId, Hit<T> &out);
    static void _reversed(const Hit<T> &h, Hit<T> &out);

    static Hit<T> miss();
    static Hit<T> from(T t, const Vector3<T> &point, const Vector3<T> &normal);
    static Hit<T> from(T t, const Vector3<T> &point, const Vector3<T> &normal, const Vector2<T> &uv);
    static Hit<T> from(T t, const Vector3<T> &point, const Vector3<T> &normal,
                    const Vector2<T> &uv, int objectId);
    static Hit<T> reversed(const Hit<T> &h);

    bool isValid() const;
    T distance() const;

Hit<T> reversed() const { inlining return Hit<T>::reversed(*this); }

    bool operator==(const Hit<T> &o) const;
    bool operator!=(const Hit<T> &o) const;

};

using HitF = Hit<float>;
using HitD = Hit<double>;

#include "Hit.tpp"
