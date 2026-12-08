#include "Transform.hpp"

Transform::Transform(const Vector3 &position_, const Quaternion &rotation_,
                     const Vector3 &scale_)
    : position(position_), rotation(rotation_), scale(scale_) {}

void Transform::_toMatrix4(const Transform &t, Matrix4 &out) {
  Matrix4 T = Matrix4::translate(t.position);
  Matrix4 R = Quaternion::toMatrix4(t.rotation);
  Matrix4 S = Matrix4::scale(t.scale);

  out = T * R * S;
}

void Transform::_toMatrix3(const Transform &t, Matrix3 &out) {
  Matrix3 R = Quaternion::toMatrix3(t.rotation);
  Matrix3 S = Matrix3::scale(t.scale);

  out = R * S;
}

void Transform::_inverse(const Transform &t, Transform &out) {
  Quaternion invRot = t.rotation.conjugate();
  invRot = invRot.normalize();

  Vector3 invScale{t.scale.x != 0.0 ? 1.0 / t.scale.x : 0.0,
                   t.scale.y != 0.0 ? 1.0 / t.scale.y : 0.0,
                   t.scale.z != 0.0 ? 1.0 / t.scale.z : 0.0};

  Vector3 pScaled{t.position.x * invScale.x, t.position.y * invScale.y,
                  t.position.z * invScale.z};

  Vector3 invPos = invRot.rotate(-pScaled);

  out.position = invPos;
  out.rotation = invRot;
  out.scale = invScale;
}

void Transform::_compose(const Transform &parent, const Transform &child,
                         Transform &out) {
  Vector3 childScaled{parent.scale.x * child.position.x,
                      parent.scale.y * child.position.y,
                      parent.scale.z * child.position.z};

  out.position = parent.position + parent.rotation.rotate(childScaled);
  out.rotation = parent.rotation * child.rotation;
  out.scale =
      Vector3{parent.scale.x * child.scale.x, parent.scale.y * child.scale.y,
              parent.scale.z * child.scale.z};
}

void Transform::_blend(const Transform &a, const Transform &b, float t,
                       Transform &out) {
  out.position = Vector3::lerp(a.position, b.position, t);
  out.rotation = Quaternion::slerp(a.rotation, b.rotation, t);
  out.scale = Vector3::lerp(a.scale, b.scale, t);
}

void Transform::_transformPoint(const Transform &t, const Vector3 &p,
                                Vector3 &out) {
  Vector3 s{p.x * t.scale.x, p.y * t.scale.y, p.z * t.scale.z};
  out = t.position + t.rotation.rotate(s);
}

void Transform::_transformDirection(const Transform &t, const Vector3 &v,
                                    Vector3 &out) {
  Vector3 s{v.x * t.scale.x, v.y * t.scale.y, v.z * t.scale.z};
  out = t.rotation.rotate(s);
}

void Transform::_transformNormal(const Transform &t, const Vector3 &n,
                                 Vector3 &out) {
  Vector3 s;
  s.x = t.scale.x != 0.0 ? n.x / t.scale.x : 0.0;
  s.y = t.scale.y != 0.0 ? n.y / t.scale.y : 0.0;
  s.z = t.scale.z != 0.0 ? n.z / t.scale.z : 0.0;

  out = t.rotation.rotate(s);
  double len = out.length();
  if (len > 0.0)
    out = out / len;
}

void Transform::_lookAt(const Vector3 &eye, const Vector3 &target,
                        const Vector3 &up, Transform &out) {
  Matrix4 view = Matrix4::lookAt(eye, target, up);
  Matrix4 cameraToWorld = Matrix4::inverse(view);
  Transform::_fromMatrix4(cameraToWorld, out);
}

void Transform::_fromMatrix4(const Matrix4 &m, Transform &out) {
  Vector3 sx{m.m00, m.m10, m.m20};
  Vector3 sy{m.m01, m.m11, m.m21};
  Vector3 sz{m.m02, m.m12, m.m22};

  double lenX = sx.length();
  double lenY = sy.length();
  double lenZ = sz.length();

  Vector3 scale{lenX, lenY, lenZ};

  if (Vector3::dot(sx, Vector3::cross(sy, sz)) < 0.0)
    scale.x = -scale.x;

  Vector3 x = (scale.x != 0.0) ? sx / scale.x : Vector3{1, 0, 0};
  Vector3 y = (scale.y != 0.0) ? sy / scale.y : Vector3{0, 1, 0};
  Vector3 z = (scale.z != 0.0) ? sz / scale.z : Vector3{0, 0, 1};

  Matrix3 rot;
  rot.m00 = x.x;
  rot.m01 = y.x;
  rot.m02 = z.x;
  rot.m10 = x.y;
  rot.m11 = y.y;
  rot.m12 = z.y;
  rot.m20 = x.z;
  rot.m21 = y.z;
  rot.m22 = z.z;

  out.position = Vector3{m.m03, m.m13, m.m23};
  out.rotation = Quaternion::fromMatrix3(rot);
  out.scale = scale;
}

Matrix4 Transform::toMatrix4(const Transform &t) {
  Matrix4 out;
  Transform::_toMatrix4(t, out);
  return out;
}
Matrix3 Transform::toMatrix3(const Transform &t) {
  Matrix3 out;
  Transform::_toMatrix3(t, out);
  return out;
}
Transform Transform::inverse(const Transform &t) {
  Transform out;
  Transform::_inverse(t, out);
  return out;
}
Transform Transform::compose(const Transform &parent, const Transform &child) {
  Transform out;
  Transform::_compose(parent, child, out);
  return out;
}
Transform Transform::blend(const Transform &a, const Transform &b, float t) {
  Transform out;
  Transform::_blend(a, b, t, out);
  return out;
}
Vector3 Transform::transformPoint(const Transform &t, const Vector3 &p) {
  Vector3 out;
  Transform::_transformPoint(t, p, out);
  return out;
}
Vector3 Transform::transformDirection(const Transform &t, const Vector3 &v) {
  Vector3 out;
  Transform::_transformDirection(t, v, out);
  return out;
}
Vector3 Transform::transformNormal(const Transform &t, const Vector3 &n) {
  Vector3 out;
  Transform::_transformNormal(t, n, out);
  return out;
}
Transform Transform::lookAt(const Vector3 &eye, const Vector3 &target,
                            const Vector3 &up) {
  Transform out;
  Transform::_lookAt(eye, target, up, out);
  return out;
}
Transform Transform::fromMatrix4(const Matrix4 &m) {
  Transform out;
  Transform::_fromMatrix4(m, out);
  return out;
}

Transform Transform::identity() {
  return Transform{Vector3::zero(), Quaternion::identity(), Vector3::one()};
}

Matrix4 Transform::toMatrix4() const { return Transform::toMatrix4(*this); }
Matrix3 Transform::toMatrix3() const { return Transform::toMatrix3(*this); }
Transform Transform::inverse() const { return Transform::inverse(*this); }
Transform Transform::blend(const Transform &other, float t) const {
  return Transform::blend(*this, other, t);
}
Transform Transform::composedWith(const Transform &child) const {
  return Transform::compose(*this, child);
}
Transform Transform::composedInto(const Transform &parent) const {
  return Transform::compose(parent, *this);
}
Vector3 Transform::transformPoint(const Vector3 &p) const {
  return Transform::transformPoint(*this, p);
}
Vector3 Transform::transformDirection(const Vector3 &v) const {
  return Transform::transformDirection(*this, v);
}
Vector3 Transform::transformNormal(const Vector3 &n) const {
  return Transform::transformNormal(*this, n);
}

Transform &Transform::translate(const Vector3 &v) {
  position += v;
  return *this;
}

Transform &Transform::rotate(const Quaternion &q) {
  rotation = (rotation * q).normalize();
  return *this;
}

Transform &Transform::scaleBy(const Vector3 &s) {
  scale = Vector3{scale.x * s.x, scale.y * s.y, scale.z * s.z};
  return *this;
}

bool Transform::operator==(const Transform &o) const {
  return position == o.position && rotation == o.rotation && scale == o.scale;
}

bool Transform::operator!=(const Transform &o) const { return !(*this == o); }