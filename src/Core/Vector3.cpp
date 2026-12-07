#include "PCH/CorePCH.h"
#include "Math/Vector3.h"
#include "Math/Vector3f.h"
#include "Math/Vector4f.h"
#include "Math/Float4.h"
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

// The scale of a three-float vector into a destination; the three overloads are one function in the exe (one
// out-of-line body, 0x008D8B00, the library's own copy), here each declaration's own body.
void *Vector3::Scale3(void *out, const float *v, float s)
{
    float *o = static_cast<float *>(out);
    o[0] = v[0] * s;
    o[1] = v[1] * s;
    o[2] = v[2] * s;
    return out;
}

Math::Vector4f __cdecl Vector3::Scale3(const float *v, float s)
{
    return Math::Vector4f(v[0] * s, v[1] * s, v[2] * s);
}

Math::Vector4f __cdecl Vector3::Scale3(const Vector3f &v, float s)
{
    return Math::Vector4f(v.x * s, v.y * s, v.z * s);
}

// From src/Core/0x004EADB0_Vector3_LengthSquared2D.cpp
// FUNCTION: 0x004EADB0
float Vector3::LengthSquared2D(float *vec)
{
    __declspec(align(16)) Vector3 t;
    t.x = vec[0];
    t.y = vec[1];
    t.z = 0.0f;
    float r = Len2(t);
    return r;
}

// FUNCTION: 0x004EADF0
float __cdecl Math::Vector4f::DistanceSquaredXY(const float *a, const float *b)
{
    __m128 va = _mm_load_ps(a);
    __m128 vb = _mm_load_ps(b);
    __m128 d = _mm_sub_ps(va, vb);
    float zz = 0.0f;
    return d.m128_f32[0] * d.m128_f32[0] + d.m128_f32[1] * d.m128_f32[1] + zz * zz;
}

// From src/Core/0x004EAE30_Vector3_FromAngle.cpp
// FUNCTION: 0x004EAE30
float *Vector3::FromAngle(float *out, float angle)
{
    float c;
    float t = -angle * 0.017453279346227646;
    DAO_SinCos(t, &angle, &c);
    out[0] = angle;
    out[1] = c;
    out[2] = 0.0f;
    return out;
}
