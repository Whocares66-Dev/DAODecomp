// The original translation unit of the object 0x004D4210..0x004D4580 (tools/tu_map.py), functions in exe order
// (tools/tu_restore.py).

#include "PCH/CorePCH.h"
#include "Math/MathEpsilon.h"

#include "Math/Vector4f.h"
#include "Math/Vector3f.h"
#include "Math/Float4.h"
#include <xmmintrin.h>
#include <math.h>
#include "Math/Plane.h"

using Math::Plane;

template <class T> static __forceinline float Dot(const Math::Vector4f &a, const T &b)
{
    return a.x * b.x + a.y * b.y + a.z * b.z;
}

// From src/Core/0x004D4210_Math_Vector4f_DivideInPlace.cpp
// FUNCTION: 0x004D4210
void Math::Vector4f::DivideInPlace(float s)
{
    __m128 value = v;
    float r = 1.0f / s;
    Math::Vector4f scale(r, r, r);
    v = _mm_mul_ps(value, scale.v);
}

// From src/Core/0x004D4250_Math_Plane_Plane.cpp
// FUNCTION: 0x004D4250
Math::Plane::Plane() : normal(0.0f, 0.0f, 1.0f)
{
    normal.w = 0;
}

// From src/Core/0x004D4270_Math_Plane_PlaneFromPointNormal.cpp
// FUNCTION: 0x004D4270
Plane::Plane(const Math::Vector4f *point, const Vector3f *normal) : normal(0.0f, 0.0f, 0.0f)
{
    this->normal.v = Vector3::Normalized(*normal).simd;
    this->normal.w = Dot(*point, this->normal);
}

// From src/Core/0x004D42D0_Math_Plane_SignedDistance.cpp
// FUNCTION: 0x004D42D0
float Plane::SignedDistance(const Math::Vector4f *p) const
{
    float dot = normal.x * p->x + normal.y * p->y + normal.z * p->z;
    return dot - normal.w;
}

// From src/Core/0x004D4300_Math_Plane_IntersectSegment.cpp
// FUNCTION: 0x004D4300
bool Plane::IntersectSegment(const Math::Vector4f *start, const Math::Vector4f *end, Math::Vector4f *out,
                             bool clamp) const
{
    const Math::Vector4f *startCopy = (const Math::Vector4f *volatile &)start;
    static unsigned int s_guard;
    __declspec(align(16)) static float s_segmentDir[4];
    const Math::Vector4f *endCopy;
    if (!(s_guard & 1))
    {
        endCopy = end;
        s_guard |= 1;
        s_segmentDir[0] = 0.0;
        s_segmentDir[1] = 0.0;
        s_segmentDir[2] = 0.0;
    }
    else
    {
        endCopy = (const Math::Vector4f *volatile &)end;
    }
    __m128 finish = endCopy->v;
    _ReadWriteBarrier();
    __m128 origin = startCopy->v;
    *(__m128 *)s_segmentDir = _mm_sub_ps(finish, origin);

    end = startCopy;
    double y = (double)normal.y * s_segmentDir[1];
    double x = (volatile float &)s_segmentDir[0];
    float denominator = (float)(x * normal.x + y + normal.z * s_segmentDir[2]);

    if (denominator != 0.0f)
    {
        float t = -SignedDistance(end) / denominator;
        bool result;
        if (clamp)
        {
            float lower = (0.0 > t) ? 0.0f : t;
            float bounded = (1.0 < lower) ? 1.0f : ((0.0 > t) ? 0.0f : t);
            if (bounded != t)
            {
                result = false;
                t = bounded;
            }
            else
            {
                result = true;
            }
        }
        else
        {
            result = true;
        }

        Math::Vector4f offset;
        offset.x = s_segmentDir[0] * t;
        offset.y = s_segmentDir[1] * t;
        offset.z = s_segmentDir[2] * t;
        out->v = _mm_add_ps(end->v, offset.v);
        return result;
    }
    return false;
}

// From src/Core/0x004D4450_Math_Plane_SetFromPointNormal.cpp
// FUNCTION: 0x004D4450
void Plane::SetFromPointNormal(const Vector3f *point, const Vector3 *src)
{
    __declspec(align(16)) Vector3 buf;
    Vector3 *r = Vector3::Normalized(&buf, src);
    normal.v = *(__m128 *)r;
    normal.w = Dot(normal, *point);
}

// From src/Core/0x004D44A0_Math_Plane_SetFromNormalDistance.cpp
// FUNCTION: 0x004D44A0
void Math::Plane::SetFromNormalDistance(const void *normal, float d, bool normalise)
{
    const float *src = (const float *)normal;
    Math::Vector4f n4;
    n4.x = src[0];
    n4.y = src[1];
    n4.z = src[2];
    volatile float r = d;
    if (normalise)
    {
        float len = sqrtf(src[0] * src[0] + src[1] * src[1] + src[2] * src[2]);
        if (len >= Math::EPSILON)
        {
            float inv = 1.0f / len;
            Math::Vector4f s;
            s.x = inv;
            s.y = inv;
            s.z = inv;
            this->normal.v = _mm_mul_ps(n4.v, s.v);
            r = d / len;
            this->normal.w = r;
            return;
        }
    }
    this->normal.v = n4.v;
    this->normal.w = r;
}
