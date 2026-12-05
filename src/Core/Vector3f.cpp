// The original translation unit of the object 0x00451950..0x00451B30 (tools/tu_map.py), functions in exe order
// (tools/tu_restore.py).

#include "PCH/CorePCH.h"

#define MIN(a, b) ((a) < (b) ? (a) : (b))
#define MAX(a, b) ((a) > (b) ? (a) : (b))
#include "Math/Vector3f.h"
#include "FixedArray.h"
#include "Pathfinding/AreaGridMap.h"
#include "ECMemory/ECMemory.h"
#include "Math/Vector3.h"
#include <math.h>
#include <ostream>
#include "Math/Vector4f.h"
#include "Math/VectorUA4f.h"
#include <dao_x87.h>
#include <xmmintrin.h>

static __forceinline float Len2(Vector3 v)
{
    return v.y * v.y + v.x * v.x + v.z * v.z;
}

__forceinline void Multiply(volatile float &out, const volatile float &a, float b)
{
    out = a * b;
}

#include "Math/Float4.h"

// FUNCTION: 0x00451950 Vector3f::Vector3f
Vector3f *dao_emit_Vector3f_default(unsigned int n)
{
    return new Vector3f[n];
}

// The inline accessor's COMDAT is emitted by NormalizedOrXAxis.
// FUNCTION: 0x00451960 Vector3f::UnitX

// From src/Core/0x00451990_Vector3_Magnitude.cpp
// FUNCTION: 0x00451990
inline __declspec(noinline) float Vector3::Magnitude(const Vector3 &v)
{
    return sqrt(v.x * v.x + v.y * v.y + v.z * v.z);
}

// From src/Core/0x004519D0_Math_Vector4f_Distance.cpp
// FUNCTION: 0x004519D0
inline __declspec(noinline) float __cdecl Math::Vector4f::Distance(const Vector4f &a, const Vector4f &b)
{
    __m128 d = _mm_sub_ps(a.v, b.v);
    float s = (d.m128_f32[1] * d.m128_f32[1] + d.m128_f32[0] * d.m128_f32[0]) + d.m128_f32[2] * d.m128_f32[2];
    return sqrtf(s);
}

extern __declspec(selectany) float (*const g_vector3MagnitudeEntry)(const Vector3 &) = &Vector3::Magnitude;
extern __declspec(selectany) float(__cdecl *const g_vector4fDistanceEntry)(
    const Math::Vector4f &, const Math::Vector4f &) = &Math::Vector4f::Distance;

// FUNCTION: 0x00451A30
Vector3 Vector3::Normalized(const Vector3 &v)
{
    Vector3 out;
    float lenSq = v.x * v.x + v.y * v.y + v.z * v.z;
    if (lenSq <= 0.000001f)
    {
        const Vector3f *u = &Vector3f::UnitX();
        out.x = u->x;
        out.y = u->y;
        out.z = u->z;
        return out;
    }
    float len = (float)sqrt((double)lenSq);
    float r = 1.0f / len;
    out.x = v.x * r;
    out.y = v.y * r;
    out.z = v.z * r;
    return out;
}

// FUNCTION: 0x00451AF0
Vector3 *Vector3::Cross(Vector3 *out, const Vector3 *a, const Vector3 *b)
{
    out->x = a->y * b->z - a->z * b->y;
    out->y = a->z * b->x - a->x * b->z;
    out->z = b->y * a->x - b->x * a->y;
    return out;
}
