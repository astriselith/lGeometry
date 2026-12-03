#pragma once

#include "Vector3.hpp"

class Ray
{
public:
    Vector3 origin;
    Vector3 direction;
    double  maxDistance = 0.0;

    Ray() = default;
    Ray(const Vector3& origin_, const Vector3& direction_, double maxDistance_ = 0.0);

    static void _at(const Ray& r, double t, Vector3& out);
    static void _reversed(const Ray& r, Ray& out);
    static void _normalize(const Ray& r, Ray& out);
    static void _closestPoint(const Ray& r, const Vector3& p, Vector3& out);
    static void _distanceSquared(const Ray& r, const Vector3& p, double& out);
    static void _distance(const Ray& r, const Vector3& p, double& out);
    static void _projection(const Ray& r, const Vector3& p, double& out);
    static void _contains(const Ray& r, const Vector3& p, bool& out);
    static void _reflect(const Ray& r, const Vector3& normal, Ray& out);
    static void _refract(const Ray& r, const Vector3& normal, double eta, Ray& out);

    static Vector3 at(const Ray& r, double t);
    static Ray     reversed(const Ray& r);
    static Ray     normalized(const Ray& r);
    static Vector3 closestPoint(const Ray& r, const Vector3& p);
    static double  distanceSquared(const Ray& r, const Vector3& p);
    static double  distance(const Ray& r, const Vector3& p);
    static double  projection(const Ray& r, const Vector3& p);
    static bool    contains(const Ray& r, const Vector3& p);
    static Ray     reflected(const Ray& r, const Vector3& normal);
    static Ray     refracted(const Ray& r, const Vector3& normal, double eta);

    Vector3 at(double t) const;
    Ray     reversed() const;
    Ray     normalized() const;
    Vector3 closestPoint(const Vector3& p) const;
    double  distanceSquared(const Vector3& p) const;
    double  distance(const Vector3& p) const;
    double  projection(const Vector3& p) const;
    bool    contains(const Vector3& p) const;
    Ray     reflected(const Vector3& normal) const;
    Ray     refracted(const Vector3& normal, double eta) const;

    bool withinMax(double t) const;

    bool operator==(const Ray& o) const;
    bool operator!=(const Ray& o) const;
};