#include "PCH/CorePCH.h"
#include "Math/Vector3.h"
#include "Math/Vector3f.h"
#include "Math/Vector4f.h"
#include <dao_x87.h>
#include <xmmintrin.h>

// FUNCTION: 0x00451990 Vector3::Magnitude
template float Vector3::Magnitude(const Math::Vector4f &);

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

// FUNCTION: 0x004EADB0
float Vector3::LengthSquared2D(float *vec)
{
    const Vector3f t(vec[0], vec[1], 0.0f);
    return t.Dot(t);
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
