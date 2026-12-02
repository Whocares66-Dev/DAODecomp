#include "Math/Vector3.h"
#include "Math/AABB.h"

// From src/Core/0x00451C10_Math_AABB_AABB.cpp
// Emit the shared inline constructor for independent byte verification.
// FUNCTION: 0x00451C10 Math::AABB::AABB
#pragma inline_depth(0)
void ConstructAABB(Math::AABB *out)
{
    out->Math::AABB::AABB();
}
#pragma inline_depth()

// From src/Core/0x00452F40_Math_AABB_operator.cpp
// FUNCTION: 0x00452F40
void *Math::AABB::operator=(void *source)
{
    Math::AABB *s = (Math::AABB *)source;
    CollisionObject::operator=(source);
    *(__m128 *)&min = *(__m128 *)&s->min;
    *(__m128 *)&max = *(__m128 *)&s->max;
    *(__m128 *)&center = *(__m128 *)&s->center;
    return this;
}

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

float Math::AABB::s_infinity;
