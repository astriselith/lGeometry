#pragma once

#include "Vector3.hpp"
#include "Quaternion.hpp"
#include "Matrix3.hpp"
#include "Matrix4.hpp"

class Transform
{
public:
    Vector3    position;
    Quaternion rotation;
    Vector3    scale;

    Transform() = default;
    Transform(const Vector3& position_, const Quaternion& rotation_, const Vector3& scale_);

    static void _toMatrix4(const Transform& t, Matrix4& out);
    static void _toMatrix3(const Transform& t, Matrix3& out);
    static void _inverse(const Transform& t, Transform& out);
    static void _compose(const Transform& parent, const Transform& child, Transform& out);
    static void _blend(const Transform& a, const Transform& b, float t, Transform& out);
    static void _transformPoint(const Transform& t, const Vector3& p, Vector3& out);
    static void _transformDirection(const Transform& t, const Vector3& v, Vector3& out);
    static void _transformNormal(const Transform& t, const Vector3& n, Vector3& out);
    static void _lookAt(const Vector3& eye, const Vector3& target, const Vector3& up, Transform& out);
    static void _fromMatrix4(const Matrix4& m, Transform& out);

    static Matrix4    toMatrix4(const Transform& t);
    static Matrix3    toMatrix3(const Transform& t);
    static Transform  inverse(const Transform& t);
    static Transform  compose(const Transform& parent, const Transform& child);
    static Transform  blend(const Transform& a, const Transform& b, float t);
    static Vector3    transformPoint(const Transform& t, const Vector3& p);
    static Vector3    transformDirection(const Transform& t, const Vector3& v);
    static Vector3    transformNormal(const Transform& t, const Vector3& n);
    static Transform  lookAt(const Vector3& eye, const Vector3& target, const Vector3& up);
    static Transform  fromMatrix4(const Matrix4& m);

    static Transform identity();

    Matrix4    toMatrix4() const;
    Matrix3    toMatrix3() const;
    Transform  inverse() const;
    Transform  blend(const Transform& other, float t) const;
    Transform  composedWith(const Transform& child) const;
    Transform  composedInto(const Transform& parent) const;
    Vector3    transformPoint(const Vector3& p) const;
    Vector3    transformDirection(const Vector3& v) const;
    Vector3    transformNormal(const Vector3& n) const;

    Transform& translate(const Vector3& v);
    Transform& rotate(const Quaternion& q);
    Transform& scaleBy(const Vector3& s);

    bool operator==(const Transform& o) const;
    bool operator!=(const Transform& o) const;
};