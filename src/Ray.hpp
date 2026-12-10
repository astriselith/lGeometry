#pragma once

#include "Vector3.hpp"

#include <type_traits>

template <typename T>
class Ray
{
    static_assert(std::is_arithmetic_v<T>, "Ray<T> requires an arithmetic type");
public:
    Vector3<T> origin;
    Vector3<T> direction;
    T  maxDistance = 0.0;

    Ray() = default;
    Ray(const Vector3<T>& origin_, const Vector3<T>& direction_, T maxDistance_ = 0.0);

    static void _at(const Ray<T>& r, T t, Vector3<T>& out);
    static void _reversed(const Ray<T>& r, Ray<T>& out);
    static void _normalize(const Ray<T>& r, Ray<T>& out);
    static void _closestPoint(const Ray<T>& r, const Vector3<T>& p, Vector3<T>& out);
    static void _distanceSquared(const Ray<T>& r, const Vector3<T>& p, T& out);
    static void _distance(const Ray<T>& r, const Vector3<T>& p, T& out);
    static void _projection(const Ray<T>& r, const Vector3<T>& p, T& out);
    static void _contains(const Ray<T>& r, const Vector3<T>& p, bool& out);
    static void _reflect(const Ray<T>& r, const Vector3<T>& normal, Ray<T>& out);
    static void _refract(const Ray<T>& r, const Vector3<T>& normal, T eta, Ray<T>& out);

    static Vector3<T> at(const Ray<T>& r, T t);
    static Ray<T>     reversed(const Ray<T>& r);
    static Ray<T>     normalized(const Ray<T>& r);
    static Vector3<T> closestPoint(const Ray<T>& r, const Vector3<T>& p);
    static T  distanceSquared(const Ray<T>& r, const Vector3<T>& p);
    static T  distance(const Ray<T>& r, const Vector3<T>& p);
    static T  projection(const Ray<T>& r, const Vector3<T>& p);
    static bool    contains(const Ray<T>& r, const Vector3<T>& p);
    static Ray<T>     reflected(const Ray<T>& r, const Vector3<T>& normal);
    static Ray<T>     refracted(const Ray<T>& r, const Vector3<T>& normal, T eta);

    Vector3<T> at(T t) const;
    Ray<T>     reversed() const;
    Ray<T>     normalized() const;
    Vector3<T> closestPoint(const Vector3<T>& p) const;
    T  distanceSquared(const Vector3<T>& p) const;
    T  distance(const Vector3<T>& p) const;
    T  projection(const Vector3<T>& p) const;
    bool    contains(const Vector3<T>& p) const;
    Ray<T>     reflected(const Vector3<T>& normal) const;
    Ray<T>     refracted(const Vector3<T>& normal, T eta) const;

    bool withinMax(T t) const;

    bool operator==(const Ray<T>& o) const;
    bool operator!=(const Ray<T>& o) const;
};

using RayF = Ray<float>;
using RayD = Ray<double>;

#include "Ray.tpp"
