#include "Math/Vector3.h"
#include "Math/Vector3f.h"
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

// The inline accessor's COMDAT is emitted by NormalizedOrXAxis.
// FUNCTION: 0x00451960 Vector3f::UnitX

// From src/Core/0x00451990_Vector3_Magnitude.cpp
// FUNCTION: 0x00451990
inline __declspec(noinline) float Vector3::Magnitude(const Vector3 &v)
{
    return sqrt(v.x * v.x + v.y * v.y + v.z * v.z);
}

extern __declspec(selectany) float (*const g_vector3MagnitudeEntry)(const Vector3 &) = &Vector3::Magnitude;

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
    Math::Vector4f r;
    r.x = v[0] * s;
    r.y = v[1] * s;
    r.z = v[2] * s;
    return r;
}

Math::Vector4f __cdecl Vector3::Scale3(const Vector3f &v, float s)
{
    Math::Vector4f r;
    r.x = v.x * s;
    r.y = v.y * s;
    r.z = v.z * s;
    return r;
}

// FUNCTION: 0x00451AF0
Vector3 *Vector3::Cross(Vector3 *out, const Vector3 *a, const Vector3 *b)
{
    out->x = a->y * b->z - a->z * b->y;
    out->y = a->z * b->x - a->x * b->z;
    out->z = b->y * a->x - b->x * a->y;
    return out;
}

// Take the address of the inline accessor to emit its COMDAT.
// FUNCTION: 0x00465770 Vector3f::Zero
extern __declspec(selectany) const Vector3f &(*const g_vector3fZeroEntry)() = &Vector3f::Zero;

class WideStringStream;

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

// FUNCTION: 0x0057BDF0
void __cdecl Vector3::NormalizedPair(const Vector3 &a, const Vector3 &b, float *outA, float *outB)
{
    const float lengthSqA = a.Dot(a);
    const float lengthSqB = b.Dot(b);
    float *const normalA = outA;
    float *const normalB = outB;
    __m128 v;
    v.m128_f32[0] = lengthSqA;
    v.m128_f32[1] = lengthSqB;
    v.m128_f32[2] = 1.0f;
    v.m128_f32[3] = 1.0f;
    __m128 w;
    _mm_store_ps(w.m128_f32, _mm_rsqrt_ps(_mm_load_ps(v.m128_f32)));

    const float invLengthA = w.m128_f32[0];
    v.m128_f32[0] = invLengthA * a.x;
    v.m128_f32[1] = invLengthA * a.y;
    v.m128_f32[2] = invLengthA * a.z;
    _mm_store_ps(normalA, v);

    const float invLengthB = w.m128_f32[1];
    v.m128_f32[0] = b.x * invLengthB;
    v.m128_f32[1] = b.y * invLengthB;
    v.m128_f32[2] = b.z * invLengthB;
    _mm_store_ps(normalB, v);
}

// From src/Core/0x0057BEC0_Vector3_Normalized.cpp
// FUNCTION: 0x0057BEC0
Vector3 *__cdecl Vector3::Normalized(Vector3 *out, const Vector3 &in)
{
    float len2 = in.x * in.x + in.y * in.y + in.z * in.z;
    float r;
    _mm_store_ss(&r, _mm_rsqrt_ss(_mm_load_ss(&len2)));
    float ty = in.y * r;
    float tz = in.z * r;
    out->x = in.x * r;
    out->y = ty;
    out->z = tz;
    return out;
}

// FUNCTION: 0x0057C4F0 Vector3f::UnitZ
extern __declspec(selectany) const Vector3f &(*const g_vector3UnitZEntry)() = &Vector3f::UnitZ;

// FUNCTION: 0x0062EA50
bool Vector3::IsZeroXYZ() const
{
    return !(x != 0.0f || y != 0.0f || z != 0.0f);
}

// FUNCTION: 0x0076EA20
Vector3 *__cdecl Vector3::ProjectOnto(Vector3 *__restrict out, const Vector3 *a, const Vector3 *b)
{
    float dot = a->x * b->x + a->y * b->y + a->z * b->z;
    float len = b->x * b->x + b->y * b->y + b->z * b->z;
    float k = dot / len;
    out->x = b->x * k;
    out->y = b->y * k;
    out->z = b->z * k;
    return out;
}
