// The original translation unit of the object 0x004D2A60..0x004D3360 (tools/tu_map.py), functions in exe order
// (tools/tu_restore.py).

#include "Math/AABB.h"
#include "Math/Matrix4x4f.h"

namespace Math
{
struct __declspec(align(16)) Matrix4x4fOut
{
    float f[16];
};

struct Vec4
{
    float x, y, z, w;
};

} // namespace Math

namespace Math
{
class Vector4f;
}

namespace Geometry
{
bool __cdecl ClipSegmentToAABB(const Math::Vector4f *a, const Math::Vector4f *b, const Math::Vector4f *mn,
                               const Math::Vector4f *mx, Math::Vector4f *hit, Math::Vector4f *unk);

}

#include "Math/Vector3.h"

// From src/Core/0x004522E0_Math_CollisionObject_operator.cpp

namespace Math
{
// FUNCTION: 0x004D2A60
void CollisionObject::SetMatrixA(void *matrix)
{
    Matrix4x4f *src = (Matrix4x4f *)matrix;
    Matrix4x4f *d = (Matrix4x4f *)matrices;
    Matrix4x4f &inv = ((Matrix4x4f *)matrices)[1];
    d->row[0] = src->row[0];
    d->row[1] = src->row[1];
    d->row[2] = src->row[2];
    d->row[3] = src->row[3];
    int buf[16];
    Matrix4x4f *p = (Matrix4x4f *)d->InverseRigid((float *)buf);
    inv.row[0] = p->row[0];
    inv.row[1] = p->row[1];
    inv.row[2] = p->row[2];
    inv.row[3] = p->row[3];
}

// FUNCTION: 0x004D2AD0
void CollisionObject::SetMatrixB(void *matrix)
{
    Matrix4x4f *src = (Matrix4x4f *)matrix;
    Matrix4x4f *d = ((Matrix4x4f *)matrices) + 2;
    Matrix4x4f &invB = ((Matrix4x4f *)matrices)[3];
    d->row[0] = src->row[0];
    d->row[1] = src->row[1];
    d->row[2] = src->row[2];
    d->row[3] = src->row[3];
    int buf[16];
    Matrix4x4f *p = (Matrix4x4f *)d->InverseRigid((float *)buf);
    invB.row[0] = p->row[0];
    invB.row[1] = p->row[1];
    invB.row[2] = p->row[2];
    invB.row[3] = p->row[3];
}

} // namespace Math

#pragma inline_depth()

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
Math::AABB::AABB(void *points, unsigned int count) throw()
    : min(0.0f, 0.0f, 0.0f), max(0.0f, 0.0f, 0.0f), center(0.0f, 0.0f, 0.0f)
{
    min.x = 9.999999944957273e+32f;
    min.y = 9.999999944957273e+32f;
    min.z = 9.999999944957273e+32f;
    max.x = -9.999999944957273e+32f;
    max.y = -9.999999944957273e+32f;
    max.z = -9.999999944957273e+32f;
    if (count > 0)
    {
        float *p = (float *)points + 2;
        unsigned int n = count;
        do
        {
            min.x = (min.x < p[-2]) ? min.x : p[-2];
            min.y = (min.y < p[-1]) ? min.y : p[-1];
            min.z = (min.z < p[0]) ? min.z : p[0];
            max.x = (max.x > p[-2]) ? max.x : p[-2];
            max.y = (max.y > p[-1]) ? max.y : p[-1];
            max.z = (max.z > p[0]) ? max.z : p[0];
            p += 4;
            n = n - 1;
        } while (n != 0);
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
    *(__m128 *)&sum = _mm_add_ps(*(__m128 *)&min, *(__m128 *)&max);
    Vector3::DivideScalar(&center, &sum, 2.0f);
    *(__m128 *)&sum = _mm_sub_ps(*(__m128 *)p, *(__m128 *)&center);
    *(__m128 *)&ext = _mm_sub_ps(*(__m128 *)&max, *(__m128 *)&min);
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
void Math::AABB::Merge(float *min3, float *max3)
{
    float fVar1;
    if (min.x < min3[0])
    {
        fVar1 = min.x;
    }
    else
    {
        fVar1 = min3[0];
    }
    min.x = fVar1;
    if (min.y < min3[1])
    {
        fVar1 = min.y;
    }
    else
    {
        fVar1 = min3[1];
    }
    min.y = fVar1;
    if (min.z < min3[2])
    {
        fVar1 = min.z;
    }
    else
    {
        fVar1 = min3[2];
    }
    min.z = fVar1;
    if (max.x > max3[0])
    {
        fVar1 = max.x;
    }
    else
    {
        fVar1 = max3[0];
    }
    max.x = fVar1;
    if (max.y > max3[1])
    {
        fVar1 = max.y;
    }
    else
    {
        fVar1 = max3[1];
    }
    max.y = fVar1;
    if (max.z > max3[2])
    {
        fVar1 = max.z;
    }
    else
    {
        fVar1 = max3[2];
    }
    max.z = fVar1;
    UpdateCenter();
}

// From src/Core/0x004D2FE0_Math_AABB_GetCenter.cpp
// FUNCTION: 0x004D2FE0
void Math::AABB::GetCenter(void *out)
{
    *(__m128 *)out = *(__m128 *)&center;
}

// From src/Core/0x004D3000_Math_AABB_SetFromPoints.cpp
// FUNCTION: 0x004D3000
void Math::AABB::SetFromPoints(void *points, unsigned int stride, unsigned int count)
{
    Vector4f mn;
    mn.x = s_infinity;
    mn.y = s_infinity;
    mn.z = s_infinity;
    mn.w = 1.0f;
    mn.NormalizeW();
    float neg = -s_infinity;
    *(__m128 *)&min = *(__m128 *)&mn;

    Vector4f mx;
    mn.x = neg;
    mn.y = neg;
    mn.z = neg;
    mx.x = ((volatile Vector4f *)&mn)->x;
    mx.y = ((volatile Vector4f *)&mn)->y;
    mx.z = ((volatile Vector4f *)&mn)->z;
    mx.w = 1.0f;
    mx.NormalizeW();
    *(__m128 *)&max = *(__m128 *)&mx;

    if (count > 0)
    {
        float *p = (float *)((char *)points + 8);
        unsigned int remaining = count;
        do
        {
            float f;
            if (p[-2] < min.x)
                f = p[-2];
            else
                f = min.x;
            min.x = f;
            if (p[-1] < min.y)
                f = p[-1];
            else
                f = min.y;
            min.y = f;
            if (p[0] < min.z)
                f = p[0];
            else
                f = min.z;
            min.z = f;
            if (p[-2] > max.x)
                f = p[-2];
            else
                f = max.x;
            max.x = f;
            if (p[-1] > max.y)
                f = p[-1];
            else
                f = max.y;
            max.y = f;
            if (p[0] > max.z)
                f = p[0];
            else
                f = max.z;
            p = (float *)((char *)p + stride);
            remaining = remaining - 1;
            max.z = f;
        } while (remaining != 0);
    }
    UpdateCenter();
}

namespace Math
{
// FUNCTION: 0x004D31C0
bool AABB::IntersectSegment(void *from, void *to, void *hit, void *params, void *p5)
{
    struct
    {
        Vec4 b, a, q, c;
    } v;
    Vector4f p;
    p.x = ((float *)from)[0];
    p.y = ((float *)from)[1];
    p.z = ((float *)from)[2];
    p.w = 1.0f;

    Matrix4x4f::MultiplyVector4(&v.a.x, (float *)&matrices[16], &p.x);
    p.x = ((float *)to)[0];
    p.y = ((float *)to)[1];
    p.z = ((float *)to)[2];
    p.w = 1.0f;

    Matrix4x4f::MultiplyVector4(&v.b.x, (float *)&matrices[16], &p.x);
    float invB = (v.b.w != 0.0f) ? 1.0f / v.b.w : 1.0f;

    v.q.x = v.b.x * invB;
    v.q.y = v.b.y * invB;
    v.q.z = v.b.z * invB;
    float invA = (v.a.w != 0.0f) ? 1.0f / v.a.w : 1.0f;
    p.x = v.a.x * invA;
    p.y = v.a.y * invA;
    p.z = v.a.z * invA;
    bool ok = Geometry::ClipSegmentToAABB(
        reinterpret_cast<const Math::Vector4f *>(&p.x), reinterpret_cast<const Math::Vector4f *>(&v.q.x),
        reinterpret_cast<const Math::Vector4f *>(&min.x), reinterpret_cast<const Math::Vector4f *>(&max.x),
        reinterpret_cast<Math::Vector4f *>(hit), 0);
    if (ok)
    {
        v.q.x = ((float *)hit)[0];
        v.q.y = ((float *)hit)[1];
        v.q.z = ((float *)hit)[2];
        v.q.w = 1.0f;

        float *result = Matrix4x4f::MultiplyVector4(&v.c.x, (float *)matrices, &v.q.x);
        p.x = result[0];
        p.y = result[1];
        p.z = result[2];
        p.w = result[3];
        p.NormalizeW();
        *(__m128 *)hit = *(__m128 *)&p;
        if (params == 0 || ((char *)params)[6] != 1)
        {
            *(__m128 *)to = *(__m128 *)&p;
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
