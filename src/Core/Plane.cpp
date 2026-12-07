// The original translation unit of the object 0x004D4210..0x004D4580 (tools/tu_map.py), functions in exe order
// (tools/tu_restore.py).

#include "PCH/CorePCH.h"
#include "Math/MathEpsilon.h"

#define MIN(a, b) ((a) < (b) ? (a) : (b))
#define MAX(a, b) ((a) > (b) ? (a) : (b))
#include "Math/Vector4f.h"
#include "Math/Vector3Decl.h"
#include "Math/Float4.h"
#include <xmmintrin.h>
#include <math.h>
#include "Math/Plane.h"

namespace Math
{
struct __declspec(align(16)) Vector4
{
    float x, y, z, w;
};

struct __declspec(align(16)) Vector3
{
    float x, y, z;
};

struct Vec4
{
    float x, y, z, w;
};

} // namespace Math

using Math::Plane;

using Math::Vec4;

static __forceinline float Dot(const Math::Vector3 &a, const Math::Vector3 &b)
{
    return a.x * b.x + a.y * b.y + a.z * b.z;
}

using Math::Vector4;

// From src/Core/0x004D4210_Math_Vector4f_DivideInPlace.cpp
// FUNCTION: 0x004D4210
void Math::Vector4f::DivideInPlace(float s)
{
    __m128 v = _mm_load_ps(&x);
    float r = 1.0f / s;
    float t[3];
    t[0] = r;
    t[1] = r;
    t[2] = r;
    _mm_store_ps(&x, _mm_mul_ps(v, _mm_load_ps(t)));
}

// From src/Core/0x004D4250_Math_Plane_Plane.cpp
// FUNCTION: 0x004D4250
Math::Plane::Plane() : normal(0.0f, 0.0f, 1.0f)
{
    normal.w = 0;
}

// From src/Core/0x004D4270_Math_Plane_PlaneFromPointNormal.cpp
// FUNCTION: 0x004D4270
Plane::Plane(const Math::Vector3 *point, const Math::Vector3 *normal) : normal(0.0f, 0.0f, 0.0f)
{
    Vec4 buf;
    float *r = (float *)::Vector3::Normalized((::Vector3 *)&buf, (const ::Vector3 *)normal);
    this->normal.v = *(__m128 *)r;
    this->normal.w = Dot(*(const Math::Vector3 *)&this->normal, *point);
}

// From src/Core/0x004D42D0_Math_Plane_SignedDistance.cpp
// FUNCTION: 0x004D42D0
float Plane::SignedDistance(const Math::Vector3 *p) const
{
    float dot = normal.x * p->x + normal.y * p->y + normal.z * p->z;
    return dot - normal.w;
}

// From src/Core/0x004D4300_Math_Plane_IntersectSegment.cpp
// FUNCTION: 0x004D4300
bool Plane::IntersectSegment(const Math::Vector3 *start, const Math::Vector3 *end, Math::Vector3 *out, bool clamp) const
{
    const Math::Vector3 *startCopy = (const Math::Vector3 *volatile &)start;
    static unsigned int s_guard;
    static __declspec(align(16)) Math::Vector3 s_segmentDir;
    const Math::Vector3 *endCopy;
    if (!(s_guard & 1))
    {
        endCopy = end;
        s_guard |= 1;
        s_segmentDir.x = 0.0;
        s_segmentDir.y = 0.0;
        s_segmentDir.z = 0.0;
    }
    else
    {
        endCopy = (const Math::Vector3 *volatile &)end;
    }
    __m128 finish = *(const __m128 *)endCopy;
    _ReadWriteBarrier();
    __m128 origin = *(const __m128 *)startCopy;
    *(__m128 *)&s_segmentDir = _mm_sub_ps(finish, origin);

    end = startCopy;
    double y = (double)normal.y * s_segmentDir.y;
    _ReadWriteBarrier();
    double x = (volatile float &)s_segmentDir.x;
    float denominator = (float)(x * normal.x + y + normal.z * s_segmentDir.z);

    if (denominator != 0.0f)
    {
        float t = -SignedDistance(end) / denominator;
        bool result;
        if (clamp)
        {
            float lower = (0.0 > t) ? 0.0f : t;
            float bounded = (1.0 < (volatile float &)lower) ? 1.0f : ((0.0 > t) ? 0.0f : t);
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

        Math::Vector3 offset;
        offset.x = s_segmentDir.x * t;
        offset.y = s_segmentDir.y * t;
        offset.z = s_segmentDir.z * t;
        *(__m128 *)out = _mm_add_ps(*(const __m128 *)end, *(__m128 *)&offset);
        return result;
    }
    return false;
}

// From src/Core/0x004D4450_Math_Plane_SetFromPointNormal.cpp
// FUNCTION: 0x004D4450
void Plane::SetFromPointNormal(const Math::Vector3 *point, const Math::Vector3 *src)
{
    Vector4 buf;
    Vector4 *r = (Vector4 *)::Vector3::Normalized((::Vector3 *)&buf, (const ::Vector3 *)src);
    normal.v = *(__m128 *)r;
    normal.w = Dot(*(const Math::Vector3 *)&normal, *point);
}

// From src/Core/0x004D44A0_Math_Plane_SetFromNormalDistance.cpp
// FUNCTION: 0x004D44A0
void Math::Plane::SetFromNormalDistance(const void *normal, float d, bool normalise)
{
    const float *src = (const float *)normal;
    Vec4 n4;
    n4.x = src[0];
    n4.y = src[1];
    n4.z = src[2];
    volatile float r = d;
    if (normalise)
    {
        float len = sqrtf(src[0] * src[0] + src[1] * src[1] + src[2] * src[2]);
        if (len >= 0.000001f)
        {
            float inv = 1.0f / len;
            Vec4 s;
            s.x = inv;
            s.y = inv;
            s.z = inv;
            this->normal.v = _mm_mul_ps(*(__m128 *)&n4, *(__m128 *)&s);
            r = d / len;
            this->normal.w = r;
            return;
        }
    }
    this->normal.v = *(__m128 *)&n4;
    this->normal.w = r;
}
