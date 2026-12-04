#include "Math/Vector4f.h"
#include "Math/Float4.h"
#include <xmmintrin.h>
#include <math.h>

#define MIN(a, b) ((a) < (b) ? (a) : (b))
#define MAX(a, b) ((a) > (b) ? (a) : (b))

// From src/Core/0x004519D0_Math_Vector4f_Distance.cpp
// FUNCTION: 0x004519D0
inline __declspec(noinline) float __cdecl Math::Vector4f::Distance(const Vector4f &a, const Vector4f &b)
{
    __m128 d = _mm_sub_ps(a.v, b.v);
    float s = (d.m128_f32[1] * d.m128_f32[1] + d.m128_f32[0] * d.m128_f32[0]) + d.m128_f32[2] * d.m128_f32[2];
    return sqrtf(s);
}

extern __declspec(selectany) float(__cdecl *const g_emit_Vector4f_Distance)(
    const Math::Vector4f &, const Math::Vector4f &) = &Math::Vector4f::Distance;

// From src/Core/0x00452EF0_Math_Vector4f_NormalizedW.cpp
// FUNCTION: 0x00452EF0
Math::Vector4f *Math::Vector4f::NormalizedW(const float *source)
{
    Math::Vector4f tmp(source[0], source[1], source[2], source[3]);
    tmp.NormalizeW();
    v = tmp.v;
    return this;
}

// The header's inline UnitW, emitted here out of line.
// FUNCTION: 0x00461FD0 Math::Vector4f::UnitW
extern __declspec(selectany) const Math::Vector4f *(__cdecl *const g_vector4fUnitW)() = &Math::Vector4f::UnitW;

// From src/Core/0x004D4820_Math_Vector4f_DivideXYZ.cpp
// FUNCTION: 0x004D4820
Math::Vector4f *__cdecl Math::Vector4f::DivideXYZ(Vector4f *out, const Vector4f *v, float s)
{
    float *o = &out->x;
    const float *p = &v->x;
    float r = 1.0f / s;
    o[0] = p[0];
    o[1] = p[1];
    o[2] = p[2];
    o[3] = p[3];
    __declspec(align(16)) float t[4];
    t[0] = r;
    t[1] = r;
    t[2] = r;
    t[3] = 1.0f;
    __m128 a = _mm_load_ps(o);
    a = _mm_mul_ps(a, _mm_load_ps(t));
    _mm_store_ps(o, a);
    return out;
}

// From src/Core/0x004D4950_Math_Vector4f_Dot4.cpp
// FUNCTION: 0x004D4950
float __cdecl Math::Vector4f::Dot4(const Vector4f &a, const Vector4f &b)
{
    __m128 m = _mm_mul_ps(a.v, b.v);
    return m.m128_f32[0] + m.m128_f32[1] + m.m128_f32[2] + m.m128_f32[3];
}

// From src/Core/0x004EADF0_Math_Vector4f_DistanceSquaredXY.cpp
// FUNCTION: 0x004EADF0
float __cdecl Math::Vector4f::DistanceSquaredXY(const float *a, const float *b)
{
    __m128 va = _mm_load_ps(a);
    __m128 vb = _mm_load_ps(b);
    __m128 d = _mm_sub_ps(va, vb);
    float zz = 0.0f;
    return d.m128_f32[0] * d.m128_f32[0] + d.m128_f32[1] * d.m128_f32[1] + zz * zz;
}

// From src/Core/0x00568D30_Math_Vector4f_AddHomogeneous.cpp
// FUNCTION: 0x00568D30
Math::Vector4f *Math::Vector4f::AddHomogeneous(const Vector4f *other)
{
    Math::Vector4f tmp(other->x, other->y, other->z, other->w);
    this->NormalizeW();
    tmp.NormalizeW();
    float keepW = this->w;
    _mm_store_ps((float *)this, _mm_add_ps(_mm_load_ps((float *)this), _mm_load_ps(&tmp.x)));
    this->w = keepW;
    return this;
}

// From src/Core/0x0067A000_Math_Vector4f_Distance2D.cpp
// FUNCTION: 0x0067A000
float Math::Vector4f::Distance2D(const Vector4f *a, const Vector4f *b)
{
    __m128 va = _mm_load_ps(&a->x);
    __m128 vb = _mm_load_ps(&b->x);
    __m128 d = _mm_sub_ps(va, vb);
    __declspec(align(16)) float r[4];
    _mm_store_ps(r, d);
    float zero = 0.0f;
    float s = (r[0] * r[0] + r[1] * r[1]) + zero * zero;
    return (float)sqrt(s);
}

// From src/Core/0x00810ED0_Math_Vector4f_DividedByScalar.cpp
// FUNCTION: 0x00810ED0
Math::Vector4f *Math::Vector4f::DividedByScalar(Vector4f *out, float divisor) const
{
    float inv = 1.0f / divisor;
    float *o = &out->x;
    o[0] = x * inv;
    o[1] = y * inv;
    o[2] = z * inv;
    o[3] = w * inv;
    return out;
}

// FUNCTION: 0x00810F10
Math::Vector4f *__cdecl Math::Vector4f::Scaled_cdecl(Vector4f *out, float scalar, const Vector4f *v)
{
    out->x = v->x * scalar;
    out->y = v->y * scalar;
    out->z = v->z * scalar;
    out->w = scalar * v->w;
    return out;
}
