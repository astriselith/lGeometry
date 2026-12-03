#include "Mesh.hpp"
#include "Math.hpp"

size_t Mesh::vertexCount() const { return vertices.size(); }
size_t Mesh::indexCount() const { return indices.size(); }
size_t Mesh::triangleCount() const { return indices.size() / 3; }
bool Mesh::empty() const { return vertices.empty() || indices.empty(); }

Vertex &Mesh::vertex(size_t i) { return vertices[i]; }
const Vertex &Mesh::vertex(size_t i) const { return vertices[i]; }

void Mesh::_bounds(const Mesh &m, AABB &out)
{
    AABB::_empty(out);
    for (const auto &v : m.vertices)
        AABB::_expand(out, v.position, out);
}

void Mesh::_centroid(const Mesh &m, Vector3 &out)
{
    out = Vector3::zero();
    if (m.vertices.empty())
        return;
    for (const auto &v : m.vertices)
        out += v.position;
    out /= (double)m.vertices.size();
}

void Mesh::_transform(const Mesh &m, const Matrix4 &t, Mesh &out)
{
    Matrix3 M{
        t.m00, t.m01, t.m02,
        t.m10, t.m11, t.m12,
        t.m20, t.m21, t.m22};

    Matrix3 normalMat = Matrix3::transpose(Matrix3::inverse(M));
    _transform(m, t, normalMat, out);
}

void Mesh::_transform(const Mesh &m, const Matrix4 &t, const Matrix3 &normalMat, Mesh &out)
{
    out = m;
    for (auto &v : out.vertices)
    {
        v.position = t.transformPoint(v.position);
        v.normal = normalMat.transformNormal(v.normal);
    }
}

void Mesh::_transform(const Mesh &m, const Transform &t, Mesh &out)
{
    Matrix4 mat = Transform::toMatrix4(t);
    Matrix3 mat3 = Transform::toMatrix3(t);
    _transform(m, mat, mat3, out);
}

void Mesh::_merge(const Mesh &a, const Mesh &b, Mesh &out)
{
    out.vertices.clear();
    out.indices.clear();
    out.vertices.reserve(a.vertices.size() + b.vertices.size());
    out.indices.reserve(a.indices.size() + b.indices.size());

    out.vertices.insert(out.vertices.end(), a.vertices.begin(), a.vertices.end());
    out.indices.insert(out.indices.end(), a.indices.begin(), a.indices.end());

    uint32_t offset = (uint32_t)a.vertices.size();
    out.vertices.insert(out.vertices.end(), b.vertices.begin(), b.vertices.end());
    for (uint32_t i : b.indices)
        out.indices.push_back(i + offset);
}

void Mesh::_computeNormals(Mesh &m)
{
    for (auto &v : m.vertices)
        v.normal = Vector3::zero();

    for (size_t i = 0; i + 2 < m.indices.size(); i += 3)
    {
        Vertex &a = m.vertices[m.indices[i + 0]];
        Vertex &b = m.vertices[m.indices[i + 1]];
        Vertex &c = m.vertices[m.indices[i + 2]];

        Vector3 n = Vector3::cross(b.position - a.position, c.position - a.position);
        a.normal += n;
        b.normal += n;
        c.normal += n;
    }

    for (auto &v : m.vertices)
    {
        double len = v.normal.length();
        if (len > 0.0)
            v.normal /= len;
    }
}

void Mesh::_computeSmoothNormals(Mesh &m)
{
    _computeNormals(m);
}

void Mesh::_flipWinding(Mesh &m)
{
    for (size_t i = 0; i + 2 < m.indices.size(); i += 3)
    {
        uint32_t tmp = m.indices[i + 1];
        m.indices[i + 1] = m.indices[i + 2];
        m.indices[i + 2] = tmp;
    }
}

void Mesh::_reverse(Mesh &m)
{
    _flipWinding(m);
    for (auto &v : m.vertices)
        v.normal = -v.normal;
}

AABB Mesh::bounds(const Mesh &m)
{
    AABB out;
    Mesh::_bounds(m, out);
    return out;
}
Vector3 Mesh::centroid(const Mesh &m)
{
    Vector3 out;
    Mesh::_centroid(m, out);
    return out;
}

Mesh Mesh::transform(const Mesh &m, const Matrix4 &t)
{
    Mesh out;
    Mesh::_transform(m, t, out);
    return out;
}

Mesh Mesh::transform(const Mesh &m, const Matrix4 &t, const Matrix3 &normalMat)
{
    Mesh out;
    Mesh::_transform(m, t, normalMat, out);
    return out;
}

Mesh Mesh::transform(const Mesh &m, const Transform &t)
{
    Mesh out;
    Mesh::_transform(m, t, out);
    return out;
}

Mesh Mesh::merge(const Mesh &a, const Mesh &b)
{
    Mesh out;
    Mesh::_merge(a, b, out);
    return out;
}

Mesh Mesh::reversed(const Mesh &m)
{
    Mesh out = m;
    Mesh::_reverse(out);
    return out;
}

AABB Mesh::bounds() const { return Mesh::bounds(*this); }
Vector3 Mesh::centroid() const { return Mesh::centroid(*this); }

Mesh Mesh::transformed(const Matrix4 &t) const { return Mesh::transform(*this, t); }
Mesh Mesh::transformed(const Matrix4 &t, const Matrix3 &normalMat) const { return Mesh::transform(*this, t, normalMat); }
Mesh Mesh::transformed(const Transform &t) const { return Mesh::transform(*this, t); }
Mesh Mesh::merged(const Mesh &o) const { return Mesh::merge(*this, o); }
Mesh Mesh::reversed() const { return Mesh::reversed(*this); }

void Mesh::computeNormals() { Mesh::_computeNormals(*this); }
void Mesh::computeSmoothNormals() { Mesh::_computeSmoothNormals(*this); }
void Mesh::flipWinding() { Mesh::_flipWinding(*this); }
void Mesh::reverse() { Mesh::_reverse(*this); }