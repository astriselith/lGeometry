#pragma once

#include <cstddef>
#include "Vector3.hpp"

class AABB
{
public:
    Vector3 min;
    Vector3 max;

    AABB() = default;
    AABB(const Vector3& min_, const Vector3& max_);

    static void _empty(AABB& out);
    static void _infinite(AABB& out);
    static void _fromCenterExtents(const Vector3& c, const Vector3& e, AABB& out);
    static void _fromPoints(const Vector3* pts, size_t count, AABB& out);

    static void _center(const AABB& b, Vector3& out);
    static void _extents(const AABB& b, Vector3& out);
    static void _size(const AABB& b, Vector3& out);
    static void _volume(const AABB& b, double& out);

    static void _expand(const AABB& b, const Vector3& p, AABB& out);
    static void _expand(const AABB& b, const AABB& o, AABB& out);
    static void _merge(const AABB& a, const AABB& b, AABB& out);

    static void _contains(const AABB& b, const Vector3& p, bool& out);
    static void _contains(const AABB& b, const AABB& o, bool& out);
    static void _intersects(const AABB& a, const AABB& b, bool& out);

    static void _closestPoint(const AABB& b, const Vector3& p, Vector3& out);
    static void _distanceSquared(const AABB& b, const Vector3& p, double& out);
    static void _distance(const AABB& b, const Vector3& p, double& out);

    static void _corner(const AABB& b, int i, Vector3& out);

    static AABB empty();
    static AABB infinite();
    static AABB fromCenterExtents(const Vector3& c, const Vector3& e);
    static AABB fromPoints(const Vector3* pts, size_t count);

    static Vector3 center(const AABB& b);
    static Vector3 extents(const AABB& b);
    static Vector3 size(const AABB& b);
    static double  volume(const AABB& b);

    static AABB expanded(const AABB& b, const Vector3& p);
    static AABB expanded(const AABB& b, const AABB& o);
    static AABB merged(const AABB& a, const AABB& b);

    static bool contains(const AABB& b, const Vector3& p);
    static bool contains(const AABB& b, const AABB& o);
    static bool intersects(const AABB& a, const AABB& b);

    static Vector3 closestPoint(const AABB& b, const Vector3& p);
    static double  distanceSquared(const AABB& b, const Vector3& p);
    static double  distance(const AABB& b, const Vector3& p);

    static Vector3 corner(const AABB& b, int i);

    Vector3 center() const;
    Vector3 extents() const;
    Vector3 size() const;
    double  volume() const;

    AABB expanded(const Vector3& p) const;
    AABB expanded(const AABB& o) const;
    AABB merged(const AABB& o) const;

    bool contains(const Vector3& p) const;
    bool contains(const AABB& o) const;
    bool intersects(const AABB& o) const;

    Vector3 closestPoint(const Vector3& p) const;
    double  distanceSquared(const Vector3& p) const;
    double  distance(const Vector3& p) const;

    Vector3 corner(int i) const;

    bool operator==(const AABB& o) const;
    bool operator!=(const AABB& o) const;
};