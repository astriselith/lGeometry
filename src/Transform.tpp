#pragma once

#include "Transform.hpp"


template <typename T>
Transform<T>::Transform(const Vector3<T> &position_, const Quaternion<T> &rotation_,
                     const Vector3<T> &scale_)
    : position(position_), rotation(rotation_), scale(scale_) {}

template <typename T>
void Transform<T>::_toMatrix4(const Transform<T> &t, Matrix4<T> &out) {
  Matrix4<T> translation = Matrix4<T>::translate(t.position);
  Matrix4<T> R = Quaternion<T>::toMatrix4(t.rotation);
  Matrix4<T> S = Matrix4<T>::scale(t.scale);

  out = translation * R * S;
}

template <typename T>
void Transform<T>::_toMatrix3(const Transform<T> &t, Matrix3<T> &out) {
  Matrix3<T> R = Quaternion<T>::toMatrix3(t.rotation);
  Matrix3<T> S = Matrix3<T>::scale(t.scale);

  out = R * S;
}

template <typename T>
void Transform<T>::_inverse(const Transform<T> &t, Transform<T> &out) {
  Quaternion<T> invRot = t.rotation.conjugate();
  invRot = invRot.normalize();

  Vector3<T> invScale{t.scale.x != 0.0 ? 1.0 / t.scale.x : 0.0,
                   t.scale.y != 0.0 ? 1.0 / t.scale.y : 0.0,
                   t.scale.z != 0.0 ? 1.0 / t.scale.z : 0.0};

  Vector3<T> pScaled{t.position.x * invScale.x, t.position.y * invScale.y,
                  t.position.z * invScale.z};

  Vector3<T> invPos = invRot.rotate(-pScaled);

  out.position = invPos;
  out.rotation = invRot;
  out.scale = invScale;
}

template <typename T>
void Transform<T>::_compose(const Transform<T> &parent, const Transform<T> &child,
                         Transform<T> &out) {
  Vector3<T> childScaled{parent.scale.x * child.position.x,
                      parent.scale.y * child.position.y,
                      parent.scale.z * child.position.z};

  out.position = parent.position + parent.rotation.rotate(childScaled);
  out.rotation = parent.rotation * child.rotation;
  out.scale =
      Vector3<T>{parent.scale.x * child.scale.x, parent.scale.y * child.scale.y,
              parent.scale.z * child.scale.z};
}

template <typename T>
void Transform<T>::_blend(const Transform<T> &a, const Transform<T> &b, T t,
                       Transform<T> &out) {
  out.position = Vector3<T>::lerp(a.position, b.position, t);
  out.rotation = Quaternion<T>::slerp(a.rotation, b.rotation, t);
  out.scale = Vector3<T>::lerp(a.scale, b.scale, t);
}

template <typename T>
void Transform<T>::_transformPoint(const Transform<T> &t, const Vector3<T> &p,
                                Vector3<T> &out) {
  Vector3<T> s{p.x * t.scale.x, p.y * t.scale.y, p.z * t.scale.z};
  out = t.position + t.rotation.rotate(s);
}

template <typename T>
void Transform<T>::_transformDirection(const Transform<T> &t, const Vector3<T> &v,
                                    Vector3<T> &out) {
  Vector3<T> s{v.x * t.scale.x, v.y * t.scale.y, v.z * t.scale.z};
  out = t.rotation.rotate(s);
}

template <typename T>
void Transform<T>::_transformNormal(const Transform<T> &t, const Vector3<T> &n,
                                 Vector3<T> &out) {
  Vector3<T> s;
  s.x = t.scale.x != 0.0 ? n.x / t.scale.x : 0.0;
  s.y = t.scale.y != 0.0 ? n.y / t.scale.y : 0.0;
  s.z = t.scale.z != 0.0 ? n.z / t.scale.z : 0.0;

  out = t.rotation.rotate(s);
  T len = out.length();
  if (len > 0.0)
    out = out / len;
}

template <typename T>
void Transform<T>::_lookAt(const Vector3<T> &eye, const Vector3<T> &target,
                        const Vector3<T> &up, Transform<T> &out) {
  Matrix4<T> view = Matrix4<T>::lookAt(eye, target, up);
  Matrix4<T> cameraToWorld = Matrix4<T>::inverse(view);
  Transform<T>::_fromMatrix4(cameraToWorld, out);
}

template <typename T>
void Transform<T>::_fromMatrix4(const Matrix4<T> &m, Transform<T> &out) {
  Vector3<T> sx{m.m00, m.m10, m.m20};
  Vector3<T> sy{m.m01, m.m11, m.m21};
  Vector3<T> sz{m.m02, m.m12, m.m22};

  T lenX = sx.length();
  T lenY = sy.length();
  T lenZ = sz.length();

  Vector3<T> scale{lenX, lenY, lenZ};

  if (Vector3<T>::dot(sx, Vector3<T>::cross(sy, sz)) < 0.0)
    scale.x = -scale.x;

  Vector3<T> x = (scale.x != 0.0) ? sx / scale.x : Vector3<T>{1, 0, 0};
  Vector3<T> y = (scale.y != 0.0) ? sy / scale.y : Vector3<T>{0, 1, 0};
  Vector3<T> z = (scale.z != 0.0) ? sz / scale.z : Vector3<T>{0, 0, 1};

  Matrix3<T> rot;
  rot.m00 = x.x;
  rot.m01 = y.x;
  rot.m02 = z.x;
  rot.m10 = x.y;
  rot.m11 = y.y;
  rot.m12 = z.y;
  rot.m20 = x.z;
  rot.m21 = y.z;
  rot.m22 = z.z;

  out.position = Vector3<T>{m.m03, m.m13, m.m23};
  out.rotation = Quaternion<T>::fromMatrix3(rot);
  out.scale = scale;
}

template <typename T>
Matrix4<T> Transform<T>::toMatrix4(const Transform<T> &t) {
  Matrix4<T> out;
  Transform<T>::_toMatrix4(t, out);
  return out;
}
template <typename T>
Matrix3<T> Transform<T>::toMatrix3(const Transform<T> &t) {
  Matrix3<T> out;
  Transform<T>::_toMatrix3(t, out);
  return out;
}
template <typename T>
Transform<T> Transform<T>::inverse(const Transform<T> &t) {
  Transform<T> out;
  Transform<T>::_inverse(t, out);
  return out;
}
template <typename T>
Transform<T> Transform<T>::compose(const Transform<T> &parent, const Transform<T> &child) {
  Transform<T> out;
  Transform<T>::_compose(parent, child, out);
  return out;
}
template <typename T>
Transform<T> Transform<T>::blend(const Transform<T> &a, const Transform<T> &b, T t) {
  Transform<T> out;
  Transform<T>::_blend(a, b, t, out);
  return out;
}
template <typename T>
Vector3<T> Transform<T>::transformPoint(const Transform<T> &t, const Vector3<T> &p) {
  Vector3<T> out;
  Transform<T>::_transformPoint(t, p, out);
  return out;
}
template <typename T>
Vector3<T> Transform<T>::transformDirection(const Transform<T> &t, const Vector3<T> &v) {
  Vector3<T> out;
  Transform<T>::_transformDirection(t, v, out);
  return out;
}
template <typename T>
Vector3<T> Transform<T>::transformNormal(const Transform<T> &t, const Vector3<T> &n) {
  Vector3<T> out;
  Transform<T>::_transformNormal(t, n, out);
  return out;
}
template <typename T>
Transform<T> Transform<T>::lookAt(const Vector3<T> &eye, const Vector3<T> &target,
                            const Vector3<T> &up) {
  Transform<T> out;
  Transform<T>::_lookAt(eye, target, up, out);
  return out;
}
template <typename T>
Transform<T> Transform<T>::fromMatrix4(const Matrix4<T> &m) {
  Transform<T> out;
  Transform<T>::_fromMatrix4(m, out);
  return out;
}

template <typename T>
Transform<T> Transform<T>::identity() {
  return Transform<T>{Vector3<T>::zero(), Quaternion<T>::identity(), Vector3<T>::one()};
}

template <typename T>
Matrix4<T> Transform<T>::toMatrix4() const { return Transform<T>::toMatrix4(*this); }
template <typename T>
Matrix3<T> Transform<T>::toMatrix3() const { return Transform<T>::toMatrix3(*this); }
template <typename T>
Transform<T> Transform<T>::inverse() const { return Transform<T>::inverse(*this); }
template <typename T>
Transform<T> Transform<T>::blend(const Transform<T> &other, T t) const {
  return Transform<T>::blend(*this, other, t);
}
template <typename T>
Transform<T> Transform<T>::composedWith(const Transform<T> &child) const {
  return Transform<T>::compose(*this, child);
}
template <typename T>
Transform<T> Transform<T>::composedInto(const Transform<T> &parent) const {
  return Transform<T>::compose(parent, *this);
}
template <typename T>
Vector3<T> Transform<T>::transformPoint(const Vector3<T> &p) const {
  return Transform<T>::transformPoint(*this, p);
}
template <typename T>
Vector3<T> Transform<T>::transformDirection(const Vector3<T> &v) const {
  return Transform<T>::transformDirection(*this, v);
}
template <typename T>
Vector3<T> Transform<T>::transformNormal(const Vector3<T> &n) const {
  return Transform<T>::transformNormal(*this, n);
}

template <typename T>
Transform<T> &Transform<T>::translate(const Vector3<T> &v) {
  position += v;
  return *this;
}

template <typename T>
Transform<T> &Transform<T>::rotate(const Quaternion<T> &q) {
  rotation = (rotation * q).normalize();
  return *this;
}

template <typename T>
Transform<T> &Transform<T>::scaleBy(const Vector3<T> &s) {
  scale = Vector3<T>{scale.x * s.x, scale.y * s.y, scale.z * s.z};
  return *this;
}

template <typename T>
bool Transform<T>::operator==(const Transform<T> &o) const {
  return position == o.position && rotation == o.rotation && scale == o.scale;
}

template <typename T>
bool Transform<T>::operator!=(const Transform<T> &o) const { return !(*this == o); }
