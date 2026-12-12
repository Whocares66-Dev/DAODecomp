// The original translation unit of the object 0x004D2A60..0x004D3360 (tools/tu_map.py), functions in exe order
// (tools/tu_restore.py).

#include "PCH/CorePCH.h"
#include "Math/AABB.h"
#include "Math/Matrix4x4f.h"
#include "Math/Vector3.h"
#include <limits>
#include "Geometry.h"

namespace Math
{
// FUNCTION: 0x004D2A60
void CollisionObject::SetMatrixA(const Matrix4x4f *src)
{
    matrices[0] = *src;
    Matrix4x4f inverse;
    matrices[1] = *matrices[0].InverseRigid(&inverse);
}

// FUNCTION: 0x004D2AD0
void CollisionObject::SetMatrixB(const Matrix4x4f *src)
{
    matrices[2] = *src;
    Matrix4x4f inverse;
    matrices[3] = *matrices[2].InverseRigid(&inverse);
}

} // namespace Math

// From src/Core/0x004D2B40_Math_AABB_UpdateCenter.cpp
// FUNCTION: 0x004D2B40
void Math::AABB::UpdateCenter()
{
    center.x = (max.x + min.x) * 0.5;
    center.y = (max.y + min.y) * 0.5;
    center.z = (max.z + min.z) * 0.5;
}

// From src/Core/0x004D2B90_Math_AABB_AABB.cpp
// FUNCTION: 0x004D2B90
Math::AABB::AABB(const ::Vector3f *points, unsigned int count) throw()
    : min(0.0f, 0.0f, 0.0f), max(0.0f, 0.0f, 0.0f), center(0.0f, 0.0f, 0.0f)
{
    min.x = 1.0e33f;
    min.y = 1.0e33f;
    min.z = 1.0e33f;
    max.x = -1.0e33f;
    max.y = -1.0e33f;
    max.z = -1.0e33f;
    for (unsigned int i = 0; i < count; ++i)
    {
        min.x = min.x < points[i].x ? min.x : points[i].x;
        min.y = min.y < points[i].y ? min.y : points[i].y;
        min.z = min.z < points[i].z ? min.z : points[i].z;
        max.x = max.x > points[i].x ? max.x : points[i].x;
        max.y = max.y > points[i].y ? max.y : points[i].y;
        max.z = max.z > points[i].z ? max.z : points[i].z;
    }
    UpdateCenter();
}

// From src/Core/0x004D2D30_Math_AABB_DistanceSquared.cpp
// FUNCTION: 0x004D2D30
float Math::AABB::DistanceSquared(const Vector4f *p)
{
    float dist = 0.0f;
    Vector4f sum;
    Vector4f center;
    Vector4f ext;
    Vector4f half;
    sum.v = _mm_add_ps(min.v, max.v);
    Vector3::DivideScalar(&center, &sum, 2.0f);
    sum.v = _mm_sub_ps(p->v, center.v);
    ext.v = _mm_sub_ps(max.v, min.v);
    Vector3::DivideScalar(&half, &ext, 2.0f);
    float t;
    if (sum.x > half.x)
    {
        t = sum.x - half.x;
        dist = t * t + 0.0;
    }
    else
    {
        if (sum.x < -half.x)
        {
            t = half.x + sum.x;
            dist = t * t + 0.0;
        }
    }
    if (sum.y > half.y)
    {
        t = sum.y - half.y;
        dist = t * t + dist;
    }
    else
    {
        if (sum.y < -half.y)
        {
            t = half.y + sum.y;
            dist = t * t + dist;
        }
    }
    if (sum.z > half.z)
    {
        t = sum.z - half.z;
        dist = t * t + dist;
    }
    else
    {
        if (sum.z < -half.z)
        {
            t = half.z + sum.z;
            dist = t * t + dist;
        }
    }
    return dist;
}

// From src/Core/0x004D2EB0_Math_AABB_Merge.cpp
// FUNCTION: 0x004D2EB0
void Math::AABB::Merge(const Vector4f *min3, const Vector4f *max3)
{
    min.x = min.x < min3->x ? min.x : min3->x;
    min.y = min.y < min3->y ? min.y : min3->y;
    min.z = min.z < min3->z ? min.z : min3->z;
    max.x = max.x > max3->x ? max.x : max3->x;
    max.y = max.y > max3->y ? max.y : max3->y;
    max.z = max.z > max3->z ? max.z : max3->z;
    UpdateCenter();
}

// From src/Core/0x004D2FE0_Math_AABB_GetCenter.cpp
// FUNCTION: 0x004D2FE0
void Math::AABB::GetCenter(Vector4f *out)
{
    out->v = center.v;
}

// From src/Core/0x004D3000_Math_AABB_SetFromPoints.cpp
// FUNCTION: 0x004D3000
void Math::AABB::SetFromPoints(const void *points, unsigned int stride, unsigned int count)
{
    Vector4f mn;
    mn.x = s_infinity;
    mn.y = s_infinity;
    mn.z = s_infinity;
    mn.w = 1.0f;
    mn.NormalizeW();
    float neg = -s_infinity;
    min.v = mn.v;

    Vector4f mx;
    mn.x = neg;
    mn.y = neg;
    mn.z = neg;
    const volatile Vector4f &negative = mn;
    mx.x = negative.x;
    mx.y = negative.y;
    mx.z = negative.z;
    mx.w = 1.0f;
    mx.NormalizeW();
    max.v = mx.v;

    for (unsigned int i = 0; i < count; ++i)
    {
        const ::Vector3 *p = reinterpret_cast<const ::Vector3 *>(static_cast<const char *>(points) + i * stride);
        min.x = p->x < min.x ? p->x : min.x;
        min.y = p->y < min.y ? p->y : min.y;
        min.z = p->z < min.z ? p->z : min.z;
        max.x = p->x > max.x ? p->x : max.x;
        max.y = p->y > max.y ? p->y : max.y;
        max.z = p->z > max.z ? p->z : max.z;
    }
    UpdateCenter();
}

namespace Math
{
// FUNCTION: 0x004D31C0
bool AABB::IntersectSegment(const Vector4f *from, Vector4f *to, Vector4f *hit, void *params, void *p5)
{
    struct
    {
        Vector4f b, a;
        Vector4f q;
        Vector4f c;
    } v;
    Vector4f p;
    p.x = from->x;
    p.y = from->y;
    p.z = from->z;
    p.w = 1.0f;

    Matrix4x4f::MultiplyVector4(&v.a, matrices[1], p);
    p.x = to->x;
    p.y = to->y;
    p.z = to->z;
    p.w = 1.0f;

    Matrix4x4f::MultiplyVector4(&v.b, matrices[1], p);
    float invB = (v.b.w != 0.0f) ? 1.0f / v.b.w : 1.0f;

    v.q.x = v.b.x * invB;
    v.q.y = v.b.y * invB;
    v.q.z = v.b.z * invB;
    float invA = (v.a.w != 0.0f) ? 1.0f / v.a.w : 1.0f;
    p.x = v.a.x * invA;
    p.y = v.a.y * invA;
    p.z = v.a.z * invA;
    bool ok = Geometry::ClipSegmentToAABB(&p, &v.q, &min, &max, hit, 0);
    if (ok)
    {
        v.q.x = hit->x;
        v.q.y = hit->y;
        v.q.z = hit->z;
        v.q.w = 1.0f;

        Math::Vector4f *result = Matrix4x4f::MultiplyVector4(&v.c, matrices[0], v.q);
        p.x = result->x;
        p.y = result->y;
        p.z = result->z;
        p.w = result->w;
        p.NormalizeW();
        hit->v = p.v;
        if (params == 0 || ((char *)params)[6] != 1)
        {
            to->v = p.v;
        }
    }
    return ok;
}
} // namespace Math

// the exe folds this trivial body with Stub::ReturnFalse_12 (0x004137D0)
bool Math::AABB::vf0C(void *, void *, void *)
{
    return 0;
}

float Math::AABB::s_infinity = std::numeric_limits<float>::infinity();
