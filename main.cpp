#include <cstdio>
#include <string>
#include <vector>
#include <unordered_map>
#include "Mesh.hpp"
#include "Math.hpp"

static int passed = 0;
static int failed = 0;

static std::unordered_map<std::string, std::vector<std::string>> failsByTag;

static void check(bool cond, const char *tag, const char *name)
{
    if (cond)
    {
        passed++;
    }
    else
    {
        failed++;
        failsByTag[tag].push_back(name);
    }
}

static bool approx(double a, double b, double eps = 1e-6)
{
    return Math::abs(a - b) < eps;
}

static bool approxVec(const Vector3 &a, const Vector3 &b, double eps = 1e-6)
{
    return approx(a.x, b.x, eps)
        && approx(a.y, b.y, eps)
        && approx(a.z, b.z, eps);
}

static bool approxVec2(const Vector2 &a, const Vector2 &b, double eps = 1e-6)
{
    return approx(a.x, b.x, eps)
        && approx(a.y, b.y, eps);
}

static void printFails()
{
    if (failsByTag.empty())
        return;

    std::printf("\n=== Falhas ===\n");
    for (const auto &pair : failsByTag)
    {
        std::printf("fails: %s\n", pair.first.c_str());
        for (const auto &name : pair.second)
        {
            std::printf("  - %s\n", name.c_str());
        }
    }
}

static Mesh makeTriangle()
{
    Mesh m;
    m.vertices = {
        Vertex{Vector3{0, 0, 0}, Vector3{0, 0, 1}, Vector2{0, 0}, Vector3{1, 1, 1}},
        Vertex{Vector3{1, 0, 0}, Vector3{0, 0, 1}, Vector2{1, 0}, Vector3{1, 1, 1}},
        Vertex{Vector3{0, 1, 0}, Vector3{0, 0, 1}, Vector2{0, 1}, Vector3{1, 1, 1}},
    };
    m.indices = {0, 1, 2};
    return m;
}

static Mesh makeQuad()
{
    Mesh m;
    m.vertices = {
        Vertex{Vector3{-1, -1, 0}, Vector3{0, 0, 1}, Vector2{0, 0}, Vector3{1, 1, 1}},
        Vertex{Vector3{ 1, -1, 0}, Vector3{0, 0, 1}, Vector2{1, 0}, Vector3{1, 1, 1}},
        Vertex{Vector3{ 1,  1, 0}, Vector3{0, 0, 1}, Vector2{1, 1}, Vector3{1, 1, 1}},
        Vertex{Vector3{-1,  1, 0}, Vector3{0, 0, 1}, Vector2{0, 1}, Vector3{1, 1, 1}},
    };
    m.indices = {0, 1, 2, 0, 2, 3};
    return m;
}

static Mesh makeCube()
{
    Mesh m;
    m.vertices = {
        Vertex{Vector3{-1,-1,-1}, Vector3{ 0, 0,-1}, Vector2{0,0}, Vector3{1,0,0}},
        Vertex{Vector3{ 1,-1,-1}, Vector3{ 0, 0,-1}, Vector2{1,0}, Vector3{1,0,0}},
        Vertex{Vector3{ 1, 1,-1}, Vector3{ 0, 0,-1}, Vector2{1,1}, Vector3{1,0,0}},
        Vertex{Vector3{-1, 1,-1}, Vector3{ 0, 0,-1}, Vector2{0,1}, Vector3{1,0,0}},

        Vertex{Vector3{-1,-1, 1}, Vector3{ 0, 0, 1}, Vector2{0,0}, Vector3{0,1,0}},
        Vertex{Vector3{ 1,-1, 1}, Vector3{ 0, 0, 1}, Vector2{1,0}, Vector3{0,1,0}},
        Vertex{Vector3{ 1, 1, 1}, Vector3{ 0, 0, 1}, Vector2{1,1}, Vector3{0,1,0}},
        Vertex{Vector3{-1, 1, 1}, Vector3{ 0, 0, 1}, Vector2{0,1}, Vector3{0,1,0}},

        Vertex{Vector3{-1,-1,-1}, Vector3{-1, 0, 0}, Vector2{0,0}, Vector3{0,0,1}},
        Vertex{Vector3{-1,-1, 1}, Vector3{-1, 0, 0}, Vector2{1,0}, Vector3{0,0,1}},
        Vertex{Vector3{-1, 1, 1}, Vector3{-1, 0, 0}, Vector2{1,1}, Vector3{0,0,1}},
        Vertex{Vector3{-1, 1,-1}, Vector3{-1, 0, 0}, Vector2{0,1}, Vector3{0,0,1}},

        Vertex{Vector3{ 1,-1,-1}, Vector3{ 1, 0, 0}, Vector2{0,0}, Vector3{1,1,0}},
        Vertex{Vector3{ 1,-1, 1}, Vector3{ 1, 0, 0}, Vector2{1,0}, Vector3{1,1,0}},
        Vertex{Vector3{ 1, 1, 1}, Vector3{ 1, 0, 0}, Vector2{1,1}, Vector3{1,1,0}},
        Vertex{Vector3{ 1, 1,-1}, Vector3{ 1, 0, 0}, Vector2{0,1}, Vector3{1,1,0}},

        Vertex{Vector3{-1,-1,-1}, Vector3{ 0,-1, 0}, Vector2{0,0}, Vector3{0,1,1}},
        Vertex{Vector3{ 1,-1,-1}, Vector3{ 0,-1, 0}, Vector2{1,0}, Vector3{0,1,1}},
        Vertex{Vector3{ 1,-1, 1}, Vector3{ 0,-1, 0}, Vector2{1,1}, Vector3{0,1,1}},
        Vertex{Vector3{-1,-1, 1}, Vector3{ 0,-1, 0}, Vector2{0,1}, Vector3{0,1,1}},

        Vertex{Vector3{-1, 1,-1}, Vector3{ 0, 1, 0}, Vector2{0,0}, Vector3{1,0,1}},
        Vertex{Vector3{ 1, 1,-1}, Vector3{ 0, 1, 0}, Vector2{1,0}, Vector3{1,0,1}},
        Vertex{Vector3{ 1, 1, 1}, Vector3{ 0, 1, 0}, Vector2{1,1}, Vector3{1,0,1}},
        Vertex{Vector3{-1, 1, 1}, Vector3{ 0, 1, 0}, Vector2{0,1}, Vector3{1,0,1}},
    };
    m.indices = {
         0, 1, 2,  0, 2, 3,
         4, 6, 5,  4, 7, 6,
         8, 9,10,  8,10,11,
        12,14,13, 12,15,14,
        16,17,18, 16,18,19,
        20,22,21, 20,23,22,
    };
    return m;
}

static void testEmpty()
{
    const char *T = "empty";
    Mesh m;
    check(m.vertexCount()   == 0, T, "vertexCount");
    check(m.indexCount()    == 0, T, "indexCount");
    check(m.triangleCount() == 0, T, "triangleCount");
    check(m.empty(),              T, "empty");

    AABB b = m.bounds();
    check(b.min.x > b.max.x, T, "bounds.min.x");
    check(b.min.y > b.max.y, T, "bounds.min.y");
    check(b.min.z > b.max.z, T, "bounds.min.z");

    Vector3 c = m.centroid();
    check(approxVec(c, Vector3::zero()), T, "centroid");
}

static void testTriangle()
{
    const char *T = "triangle";
    Mesh m = makeTriangle();

    check(m.vertexCount()   == 3, T, "vertexCount");
    check(m.indexCount()    == 3, T, "indexCount");
    check(m.triangleCount() == 1, T, "triangleCount");
    check(!m.empty(),             T, "not empty");

    AABB b = m.bounds();
    check(approxVec(b.min, Vector3(0, 0, 0)), T, "bounds.min");
    check(approxVec(b.max, Vector3(1, 1, 0)), T, "bounds.max");

    Vector3 c = m.centroid();
    check(approx(c.x, 1.0/3.0), T, "centroid.x");
    check(approx(c.y, 1.0/3.0), T, "centroid.y");
    check(approx(c.z, 0.0),     T, "centroid.z");
}

static void testQuad()
{
    const char *T = "quad";
    Mesh m = makeQuad();

    check(m.vertexCount()   == 4, T, "vertexCount");
    check(m.indexCount()    == 6, T, "indexCount");
    check(m.triangleCount() == 2, T, "triangleCount");

    AABB b = m.bounds();
    check(approxVec(b.min, Vector3(-1, -1, 0)), T, "bounds.min");
    check(approxVec(b.max, Vector3( 1,  1, 0)), T, "bounds.max");
    check(approx(b.volume(), 0.0),              T, "bounds.volume");

    Vector3 c = m.centroid();
    check(approx(c.x, 0.0), T, "centroid.x");
    check(approx(c.y, 0.0), T, "centroid.y");
    check(approx(c.z, 0.0), T, "centroid.z");
}

static void testCube()
{
    const char *T = "cube";
    Mesh m = makeCube();

    check(m.vertexCount()   == 24, T, "vertexCount");
    check(m.indexCount()    == 36, T, "indexCount");
    check(m.triangleCount() == 12, T, "triangleCount");

    AABB b = m.bounds();
    check(approxVec(b.min, Vector3(-1, -1, -1)), T, "bounds.min");
    check(approxVec(b.max, Vector3( 1,  1,  1)), T, "bounds.max");
    check(approxVec(b.center(),  Vector3(0, 0, 0)), T, "bounds.center");
    check(approxVec(b.extents(), Vector3(1, 1, 1)), T, "bounds.extents");
    check(approxVec(b.size(),    Vector3(2, 2, 2)), T, "bounds.size");
    check(approx(b.volume(), 8.0),                  T, "bounds.volume");

    Vector3 c = m.centroid();
    check(approx(c.x, 0.0), T, "centroid.x");
    check(approx(c.y, 0.0), T, "centroid.y");
    check(approx(c.z, 0.0), T, "centroid.z");
}

static void testTransformTranslate()
{
    const char *T = "transformTranslate";
    Mesh m = makeTriangle();

    Matrix4 t = Matrix4::translate(Vector3{10, 20, 30});
    Mesh m2 = m.transformed(t);

    check(m2.vertexCount() == 3, T, "vertexCount");
    check(approxVec(m2.vertices[0].position, Vector3(10, 20, 30)), T, "v0.position");
    check(approxVec(m2.vertices[1].position, Vector3(11, 20, 30)), T, "v1.position");
    check(approxVec(m2.vertices[2].position, Vector3(10, 21, 30)), T, "v2.position");

    check(approxVec(m2.vertices[0].normal, Vector3(0, 0, 1)), T, "v0.normal");

    AABB b = m2.bounds();
    check(approxVec(b.min, Vector3(10, 20, 30)), T, "bounds.min");
    check(approxVec(b.max, Vector3(11, 21, 30)), T, "bounds.max");
}

static void testTransformScaleUniform()
{
    const char *T = "transformScaleUniform";
    Mesh m = makeTriangle();

    Matrix4 t = Matrix4::scale(2.0);
    Mesh m2 = m.transformed(t);

    check(approxVec(m2.vertices[0].position, Vector3(0, 0, 0)), T, "v0");
    check(approxVec(m2.vertices[1].position, Vector3(2, 0, 0)), T, "v1");
    check(approxVec(m2.vertices[2].position, Vector3(0, 2, 0)), T, "v2");

    check(approx(m2.vertices[0].normal.x, 0.0), T, "n.x");
    check(approx(m2.vertices[0].normal.y, 0.0), T, "n.y");
    check(approx(m2.vertices[0].normal.z, 1.0), T, "n.z");
}

static void testTransformScaleNonuniformNormal()
{
    const char *T = "transformScaleNonuniform";
    Mesh m = makeTriangle();
    Vector3 n = Vector3(1, 1, 0).normalize();
    m.vertices[0].normal = n;
    m.vertices[1].normal = n;
    m.vertices[2].normal = n;

    Matrix4 t = Matrix4::scale(Vector3{2, 1, 1});
    Mesh m2 = m.transformed(t);

    Vector3 r = m2.vertices[0].normal;
    check(approx(r.x, 1.0 / Math::sqrt(5.0)), T, "n.x");
    check(approx(r.y, 2.0 / Math::sqrt(5.0)), T, "n.y");
    check(approx(r.z, 0.0),                    T, "n.z");
    check(approx(r.length(), 1.0),             T, "n.length");
}

static void testTransformRotate()
{
    const char *T = "transformRotate";
    Mesh m = makeTriangle();

    Matrix4 t = Matrix4::rotateZ(Math::PI * 0.5);
    Mesh m2 = m.transformed(t);

    check(approx(m2.vertices[1].position.x,  0.0), T, "v1.x");
    check(approx(m2.vertices[1].position.y,  1.0), T, "v1.y");
    check(approx(m2.vertices[2].position.x, -1.0), T, "v2.x");
    check(approx(m2.vertices[2].position.y,  0.0), T, "v2.y");

    check(approx(m2.vertices[0].normal.x, 0.0), T, "n.x");
    check(approx(m2.vertices[0].normal.y, 0.0), T, "n.y");
    check(approx(m2.vertices[0].normal.z, 1.0), T, "n.z");
}

static void testTransformDoesNotMutateSource()
{
    const char *T = "transformImmutable";
    Mesh m = makeTriangle();
    Vector3 originalPos = m.vertices[0].position;

    Matrix4 t = Matrix4::translate(Vector3{100, 0, 0});
    Mesh m2 = m.transformed(t);

    check(approxVec(m.vertices[0].position, originalPos),  T, "source unchanged");
    check(!approxVec(m2.vertices[0].position, originalPos), T, "dest changed");
}

static void testTransformPreservesUvAndColor()
{
    const char *T = "transformPreserves";
    Mesh m = makeTriangle();
    Vector2 uv0 = m.vertices[0].uv;
    Vector3 c0  = m.vertices[0].color;

    Matrix4 t = Matrix4::translate(Vector3{1, 2, 3});
    Mesh m2 = m.transformed(t);

    check(approxVec2(m2.vertices[0].uv, uv0),   T, "uv");
    check(approxVec(m2.vertices[0].color, c0),  T, "color");
}

static void testTransformNormalStaysUnitLength()
{
    const char *T = "transformUnitNormal";
    Mesh m = makeCube();
    Matrix4 t = Matrix4::scale(Vector3{0.5, 3.0, 1.5}) * Matrix4::rotateZ(0.3);
    Mesh m2 = m.transformed(t);

    for (size_t i = 0; i < m2.vertices.size(); ++i)
    {
        double len = m2.vertices[i].normal.length();
        check(approx(len, 1.0, 1e-6), T, "length");
    }
}

static void testTransformNormalPerpendicularAfterScale()
{
    const char *T = "transformPerp";
    Mesh m;
    m.vertices = {
        Vertex{Vector3{0, 0, 0}, Vector3{0, 1, 0}, Vector2{0, 0}, Vector3{1, 1, 1}},
        Vertex{Vector3{1, 0, 0}, Vector3{0, 1, 0}, Vector2{1, 0}, Vector3{1, 1, 1}},
        Vertex{Vector3{0, 0, 1}, Vector3{0, 1, 0}, Vector2{0, 1}, Vector3{1, 1, 1}},
    };
    m.indices = {0, 1, 2};

    Matrix4 t = Matrix4::scale(Vector3{2, 2, 2});
    Mesh m2 = m.transformed(t);

    Vector3 n = m2.vertices[0].normal;
    check(approx(n.x, 0.0), T, "n.x");
    check(approx(n.y, 1.0), T, "n.y");
    check(approx(n.z, 0.0), T, "n.z");
}

static void testMerge()
{
    const char *T = "merge";
    Mesh a = makeTriangle();
    Mesh b = makeQuad();

    Mesh m = Mesh::merge(a, b);

    check(m.vertexCount()   == a.vertexCount()   + b.vertexCount(),   T, "vertexCount");
    check(m.indexCount()    == a.indexCount()    + b.indexCount(),    T, "indexCount");
    check(m.triangleCount() == a.triangleCount() + b.triangleCount(), T, "triangleCount");

    check(approxVec(m.vertices[0].position, a.vertices[0].position), T, "a.v0.position");
    check(approxVec(m.vertices[3].position, b.vertices[0].position), T, "b.v0.position");

    check(m.indices[0] == 0, T, "idx0");
    check(m.indices[1] == 1, T, "idx1");
    check(m.indices[2] == 2, T, "idx2");
    check(m.indices[3] == 3, T, "idx3");
    check(m.indices[4] == 4, T, "idx4");
    check(m.indices[5] == 5, T, "idx5");
}

static void testMergeEmpty()
{
    const char *T = "mergeEmpty";
    Mesh a = makeTriangle();
    Mesh e;

    Mesh m1 = Mesh::merge(a, e);
    check(m1.vertexCount() == a.vertexCount(), T, "right.vertexCount");
    check(m1.indexCount()  == a.indexCount(),  T, "right.indexCount");

    Mesh m2 = Mesh::merge(e, a);
    check(m2.vertexCount() == a.vertexCount(), T, "left.vertexCount");
    check(m2.indexCount()  == a.indexCount(),  T, "left.indexCount");
}

static void testMergeChain()
{
    const char *T = "mergeChain";
    Mesh a = makeTriangle();
    Mesh b = makeQuad();
    Mesh c = makeCube();

    Mesh m = Mesh::merge(Mesh::merge(a, b), c);

    check(m.vertexCount()   == a.vertexCount()   + b.vertexCount()   + c.vertexCount(),   T, "vertexCount");
    check(m.indexCount()    == a.indexCount()    + b.indexCount()    + c.indexCount(),    T, "indexCount");
    check(m.triangleCount() == a.triangleCount() + b.triangleCount() + c.triangleCount(), T, "triangleCount");
}

static void testFlipWinding()
{
    const char *T = "flipWinding";
    Mesh m = makeTriangle();

    check(m.indices[0] == 0, T, "before.0");
    check(m.indices[1] == 1, T, "before.1");
    check(m.indices[2] == 2, T, "before.2");

    m.flipWinding();

    check(m.indices[0] == 0, T, "after.0");
    check(m.indices[1] == 2, T, "after.1");
    check(m.indices[2] == 1, T, "after.2");

    m.flipWinding();

    check(m.indices[0] == 0, T, "restored.0");
    check(m.indices[1] == 1, T, "restored.1");
    check(m.indices[2] == 2, T, "restored.2");
}

static void testFlipWindingCube()
{
    const char *T = "flipWindingCube";
    Mesh m = makeCube();
    std::vector<uint32_t> original = m.indices;

    m.flipWinding();

    check(m.indices.size() == original.size(), T, "size");

    for (size_t i = 0; i + 2 < m.indices.size(); i += 3)
    {
        check(m.indices[i + 0] == original[i + 0], T, "a");
        check(m.indices[i + 1] == original[i + 2], T, "b");
        check(m.indices[i + 2] == original[i + 1], T, "c");
    }
}

static void testReverse()
{
    const char *T = "reverse";
    Mesh m = makeTriangle();
    Vector3 n0 = m.vertices[0].normal;

    m.reverse();

    check(m.indices[0] == 0, T, "idx0");
    check(m.indices[1] == 2, T, "idx1");
    check(m.indices[2] == 1, T, "idx2");

    check(approxVec(m.vertices[0].normal, -n0), T, "n0");
    check(approxVec(m.vertices[1].normal, -n0), T, "n1");
    check(approxVec(m.vertices[2].normal, -n0), T, "n2");
}

static void testComputeNormalsTriangle()
{
    const char *T = "computeNormalsTriangle";
    Mesh m = makeTriangle();
    for (auto& v : m.vertices)
        v.normal = Vector3::zero();

    m.computeNormals();

    for (const auto& v : m.vertices)
    {
        check(approx(v.normal.x, 0.0), T, "n.x");
        check(approx(v.normal.y, 0.0), T, "n.y");
        check(approx(v.normal.z, 1.0), T, "n.z");
        check(approx(v.normal.length(), 1.0), T, "n.length");
    }
}

static void testComputeNormalsQuad()
{
    const char *T = "computeNormalsQuad";
    Mesh m = makeQuad();
    for (auto& v : m.vertices)
        v.normal = Vector3::zero();

    m.computeNormals();

    for (const auto& v : m.vertices)
    {
        check(approx(v.normal.x, 0.0), T, "n.x");
        check(approx(v.normal.y, 0.0), T, "n.y");
        check(approx(v.normal.z, 1.0), T, "n.z");
    }
}

static void testComputeNormalsSharedVertex()
{
    const char *T = "computeNormalsShared";
    Mesh m;
    m.vertices = {
        Vertex{Vector3{0, 0, 0}, Vector3::zero(), Vector2{0, 0}, Vector3{1, 1, 1}},
        Vertex{Vector3{1, 0, 0}, Vector3::zero(), Vector2{1, 0}, Vector3{1, 1, 1}},
        Vertex{Vector3{0, 1, 0}, Vector3::zero(), Vector2{0, 1}, Vector3{1, 1, 1}},
        Vertex{Vector3{0, 0, 1}, Vector3::zero(), Vector2{0, 0}, Vector3{1, 1, 1}},
    };
    m.indices = {
        0, 1, 2,
        0, 1, 3,
    };

    m.computeNormals();

    check(approx(m.vertices[0].normal.length(), 1.0), T, "length");
}

static void testComputeNormalsDegenerate()
{
    const char *T = "computeNormalsDegenerate";
    Mesh m;
    m.vertices = {
        Vertex{Vector3{0, 0, 0}, Vector3::zero(), Vector2{0, 0}, Vector3{1, 1, 1}},
        Vertex{Vector3{1, 0, 0}, Vector3::zero(), Vector2{1, 0}, Vector3{1, 1, 1}},
        Vertex{Vector3{2, 0, 0}, Vector3::zero(), Vector2{0, 1}, Vector3{1, 1, 1}},
    };
    m.indices = {0, 1, 2};

    m.computeNormals();

    for (const auto& v : m.vertices)
    {
        check(!Math::isNaN(v.normal.x), T, "x");
        check(!Math::isNaN(v.normal.y), T, "y");
        check(!Math::isNaN(v.normal.z), T, "z");
    }
}

static void testBoundsAfterTransform()
{
    const char *T = "boundsAfterTransform";
    Mesh m = makeCube();
    Matrix4 t = Matrix4::translate(Vector3{5, 0, 0}) * Matrix4::scale(2.0);
    Mesh m2 = m.transformed(t);

    AABB b = m2.bounds();
    check(approx(b.min.x, 3.0), T, "min.x");
    check(approx(b.max.x, 7.0), T, "max.x");
    check(approx(b.min.y, -2.0), T, "min.y");
    check(approx(b.max.y,  2.0), T, "max.y");
    check(approx(b.min.z, -2.0), T, "min.z");
    check(approx(b.max.z,  2.0), T, "max.z");
}

static void testIndicesValidity()
{
    const char *T = "indicesValidity";
    Mesh m = makeCube();
    for (uint32_t i : m.indices)
        check(i < m.vertices.size(), T, "index < vertexCount");
}

static void testNormalsUnitLengthCube()
{
    const char *T = "normalsUnitLength";
    Mesh m = makeCube();
    for (const auto& v : m.vertices)
    {
        double len = v.normal.length();
        check(approx(len, 1.0), T, "length");
    }
}

int main()
{
    testEmpty();
    testTriangle();
    testQuad();
    testCube();

    testTransformTranslate();
    testTransformScaleUniform();
    testTransformScaleNonuniformNormal();
    testTransformRotate();
    testTransformDoesNotMutateSource();
    testTransformPreservesUvAndColor();
    testTransformNormalStaysUnitLength();
    testTransformNormalPerpendicularAfterScale();

    testMerge();
    testMergeEmpty();
    testMergeChain();

    testFlipWinding();
    testFlipWindingCube();
    testReverse();

    testComputeNormalsTriangle();
    testComputeNormalsQuad();
    testComputeNormalsSharedVertex();
    testComputeNormalsDegenerate();

    testBoundsAfterTransform();
    testIndicesValidity();
    testNormalsUnitLengthCube();

    printFails();

    std::printf("\nMesh: %d passed, %d failed\n", passed, failed);
    return failed == 0 ? 0 : 1;
}