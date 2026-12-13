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
    float distanceSquared = 0.0f;
    Vector4f sum;
    Vector4f midpoint;
    Vector4f extent;
    Vector4f halfExtent;
    sum.v = _mm_add_ps(min.v, max.v);
    Vector3::DivideScalar(&midpoint, &sum, 2.0f);
    sum.v = _mm_sub_ps(p->v, midpoint.v);
    extent.v = _mm_sub_ps(max.v, min.v);
    Vector3::DivideScalar(&halfExtent, &extent, 2.0f);
    float outside;
    if (sum.x > halfExtent.x)
    {
        outside = sum.x - halfExtent.x;
        distanceSquared = outside * outside + distanceSquared;
    }
    else if (sum.x < -halfExtent.x)
    {
        outside = halfExtent.x + sum.x;
        distanceSquared = outside * outside + distanceSquared;
    }
    if (sum.y > halfExtent.y)
    {
        outside = sum.y - halfExtent.y;
        distanceSquared = outside * outside + distanceSquared;
    }
    else if (sum.y < -halfExtent.y)
    {
        outside = halfExtent.y + sum.y;
        distanceSquared = outside * outside + distanceSquared;
    }
    if (sum.z > halfExtent.z)
    {
        outside = sum.z - halfExtent.z;
        distanceSquared = outside * outside + distanceSquared;
    }
    else if (sum.z < -halfExtent.z)
    {
        outside = halfExtent.z + sum.z;
        distanceSquared = outside * outside + distanceSquared;
    }
    return distanceSquared;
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
    Vector4f lower(s_infinity, s_infinity, s_infinity, 1.0f);
    lower.NormalizeW();
    float negativeInfinity = -s_infinity;
    min.v = lower.v;

    Vector4f upper;
    lower.x = negativeInfinity;
    lower.y = negativeInfinity;
    lower.z = negativeInfinity;
    const volatile Vector4f &negative = lower;
    upper.x = negative.x;
    upper.y = negative.y;
    upper.z = negative.z;
    upper.w = 1.0f;
    upper.NormalizeW();
    max.v = upper.v;

    for (unsigned int i = 0; i < count; ++i)
    {
        // TriggerSubObject passes a strided array of aligned Vector3f vertices at 0x005438C1.
        const void *vertex = static_cast<const char *>(points) + i * stride;
        const Vector3f &point = *static_cast<const Vector3f *>(vertex);
        min.x = point.x < min.x ? point.x : min.x;
        min.y = point.y < min.y ? point.y : min.y;
        min.z = point.z < min.z ? point.z : min.z;
        max.x = point.x > max.x ? point.x : max.x;
        max.y = point.y > max.y ? point.y : max.y;
        max.z = point.z > max.z ? point.z : max.z;
    }
    UpdateCenter();
}

namespace Math
{
// FUNCTION: 0x004D31C0
bool AABB::IntersectSegment(const Vector4f *from, Vector4f *to, Vector4f *hit, void *params, void *p5)
{
    Vector4f start, end;
    bool ok;
    {
        Vector4f point(from->x, from->y, from->z, 1.0f);
        Matrix4x4f::MultiplyVector4(&start, matrices[1], point);
        point.x = to->x;
        point.y = to->y;
        point.z = to->z;
        point.w = 1.0f;
        Matrix4x4f::MultiplyVector4(&end, matrices[1], point);

        float invEnd = end.w != 0.0f ? 1.0f / end.w : 1.0f;
        Vector4f localEnd(end.x * invEnd, end.y * invEnd, end.z * invEnd);
        float invStart = start.w != 0.0f ? 1.0f / start.w : 1.0f;
        point.x = start.x * invStart;
        point.y = start.y * invStart;
        point.z = start.z * invStart;
        ok = Geometry::ClipSegmentToAABB(&point, &localEnd, &min, &max, hit, 0);
    }
    if (ok)
    {
        Vector4f transformed;
        Vector4f contact(hit->x, hit->y, hit->z, 1.0f);
        Vector4f worldHit(*Matrix4x4f::MultiplyVector4(&transformed, matrices[0], contact));
        worldHit.NormalizeW();
        hit->v = worldHit.v;
        if (params == 0 || ((char *)params)[6] != 1)
        {
            to->v = worldHit.v;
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

// FUNCTION: 0x00ACECA0 `dynamic initializer for 'Math::AABB::s_infinity''
float Math::AABB::s_infinity = std::numeric_limits<float>::infinity();
