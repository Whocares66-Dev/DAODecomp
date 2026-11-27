#include "Math/Vector4f.h"
#include <xmmintrin.h>
#include <math.h>

#define MIN(a, b) ((a) < (b) ? (a) : (b))
#define MAX(a, b) ((a) > (b) ? (a) : (b))

// From src/Core/0x004519D0_Math_Vector4f_Distance.cpp
// FUNCTION: 0x004519D0
float __cdecl Math::Vector4f::Distance(const Vector4f& a, const Vector4f& b)
{
    __m128 d = _mm_sub_ps(a.v, b.v);
    float s = (d.m128_f32[1] * d.m128_f32[1] + d.m128_f32[0] * d.m128_f32[0]) + d.m128_f32[2] * d.m128_f32[2];
    return sqrtf(s);
}

// From src/Core/0x00452EF0_Math_Vector4f_NormalizedW.cpp
// FUNCTION: 0x00452EF0
Math::Vector4f* Math::Vector4f::NormalizedW(const float* source)
{
    Math::Vector4f tmp(source[0], source[1], source[2], source[3]);
    tmp.NormalizeW();
    v = tmp.v;
    return this;
}

// From src/Core/0x0045B080_Math_Vector4f_DistanceSquared.cpp
// FUNCTION: 0x0045B080
float Math::Vector4f::DistanceSquared(const Vector4f* a, const Vector4f* b)
{
    __m128 va = _mm_load_ps(&a->x);
    __m128 vb = _mm_load_ps(&b->x);
    __m128 d = _mm_sub_ps(va, vb);
    __declspec(align(16)) float r[4];
    _mm_store_ps(r, d);
    float s = (r[1] * r[1] + r[0] * r[0]) + r[2] * r[2];
    return s;
}

// Emit the header's inline assignment COMDAT without retaining the pointer at link time.
// FUNCTION: 0x00461FA0 Math::Vector4f::operator=
extern __declspec(selectany) Math::Vector4f& (Math::Vector4f::* const g_vector4fAssignment)(const Math::Vector4f&) =
    &Math::Vector4f::operator=;

// From src/Core/0x00461FD0_Math_Vector4f_UnitW.cpp
// FUNCTION: 0x00461FD0
const Math::Vector4f* __cdecl Math::Vector4f::UnitW()
{
    static Math::Vector4f s_vector(0.0f, 0.0f, 0.0f, 1.0f);
    return &s_vector;
}

// From src/Core/0x00462010_Math_Vector4f_ScaledXYZ.cpp
// FUNCTION: 0x00462010
float* __cdecl Math::Vector4f::ScaledXYZ(float* out, const float* v, float s)
{
    out[0] = v[0];
    out[1] = v[1];
    out[2] = v[2];
    out[3] = v[3];
    __declspec(align(16)) float t[4];
    t[0] = s;
    t[1] = s;
    t[2] = s;
    t[3] = 1.0f;
    *(__m128*)out = _mm_mul_ps(*(__m128*)out, *(__m128*)t);
    return out;
}

// From src/Core/0x00462060_Math_Vector4f_NormalizedXYZ.cpp
// FUNCTION: 0x00462060
float* __cdecl Math::Vector4f::NormalizedXYZ(float* out, const float* v)
{
    Math::Vector4f local(v[0], v[1], v[2], v[3]);
    local.NormalizeW();
    float d = Dot4(local, local);
    if (d <= 1e-06f) {
        static int s_guard;
        static float s_unitX;
        static float s_unitY;
        static float s_unitZ;
        static float s_unitW;
        if ((s_guard & 1) == 0) {
            s_guard |= 1;
            s_unitX = 1.0f;
            s_unitY = 0.0f;
            s_unitZ = 0.0f;
            s_unitW = 0.0f;
        }
        out[0] = s_unitX;
        out[1] = s_unitY;
        out[2] = s_unitZ;
        out[3] = s_unitW;
        return out;
    }
    float inv = 1.0f / sqrtf(d);
    out[0] = local.x;
    out[1] = local.y;
    out[2] = local.z;
    out[3] = local.w;
    __m128 a = *(__m128*)out;
    local.x = inv;
    local.y = inv;
    local.z = inv;
    local.w = 1.0f;
    __m128 b = *(__m128*)&local.x;
    *(__m128*)out = _mm_mul_ps(a, b);
    return out;
}

// From src/Core/0x004CB510_Math_Vector4f_Cross.cpp
// FUNCTION: 0x004CB510
Math::Vector4f* __cdecl Math::Vector4f::Cross(Vector4f* out, const Vector4f* a, const Vector4f* b)
{
    Math::Vector4f la;
    Math::Vector4f lb;
    la.x = ((const float*)a)[0];
    la.y = ((const float*)a)[1];
    la.z = ((const float*)a)[2];
    la.w = ((const float*)a)[3];
    lb.x = ((const float*)b)[0];
    lb.y = ((const float*)b)[1];
    lb.z = ((const float*)b)[2];
    lb.w = ((const float*)b)[3];
    la.NormalizeW();
    lb.NormalizeW();
    __declspec(align(16)) Math::Vector4f t;
    float inv = lb.w != 0.0f ? 1.0f / lb.w : 1.0f;
    t.x = lb.x * inv;
    t.y = *(volatile float*)&lb.y * inv;
    t.z = lb.z * inv;
    t.w = 0.0f;
    inv = la.w != 0.0f ? 1.0f / la.w : 1.0f;
    Math::Vector4f u;
    u.x = la.x * inv;
    u.y = la.y * inv;
    u.z = la.z * inv;
    float* o = (float*)out;
    o[0] = t.z * u.y - t.y * u.z;
    o[1] = t.x * u.z - t.z * u.x;
    o[2] = t.y * u.x - t.x * u.y;
    return out;
}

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

// From src/Core/0x004D4820_Math_Vector4f_DivideXYZ.cpp
// FUNCTION: 0x004D4820
Math::Vector4f* __cdecl Math::Vector4f::DivideXYZ(Vector4f* out, const Vector4f* v, float s)
{
    float* o = &out->x;
    const float* p = &v->x;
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
float __cdecl Math::Vector4f::Dot4(const Vector4f& a, const Vector4f& b)
{
    __m128 m = _mm_mul_ps(a.v, b.v);
    return m.m128_f32[0] + m.m128_f32[1] + m.m128_f32[2] + m.m128_f32[3];
}

// From src/Core/0x004D4E10_Math_Vector4f_DivideByW.cpp
// FUNCTION: 0x004D4E10
Math::Vector4f* Math::Vector4f::DivideByW()
{
    if (w != 0.0f) {
        float r = 1.0f / w;
        x = r * x;
        y = y * r;
        z = r * z;
        w = 1.0f;
    }
    return this;
}

// From src/Core/0x004EADF0_Math_Vector4f_DistanceSquaredXY.cpp
// FUNCTION: 0x004EADF0
float __cdecl Math::Vector4f::DistanceSquaredXY(const float* a, const float* b)
{
    __m128 va = _mm_load_ps(a);
    __m128 vb = _mm_load_ps(b);
    __m128 d = _mm_sub_ps(va, vb);
    float zz = 0.0f;
    return d.m128_f32[0] * d.m128_f32[0] + d.m128_f32[1] * d.m128_f32[1] + zz * zz;
}

// From src/Core/0x0053DD30_Math_Vector4f_UnitZW.cpp
// FUNCTION: 0x0053DD30
const Math::Vector4f* __cdecl Math::Vector4f::UnitZW()
{
    static Math::Vector4f s_vector(0.0f, 0.0f, 1.0f, 0.0f);
    return &s_vector;
}

// From src/Core/0x0053DD70_Math_Vector4f_Saturate.cpp
// FUNCTION: 0x0053DD70
void Math::Vector4f::Saturate()
{
    x = MAX(0.0f, MIN(1.0f, x));
    y = MAX(0.0f, MIN(1.0f, y));
    z = MAX(0.0f, MIN(1.0f, z));
    w = MAX(0.0f, MIN(1.0f, w));
}

// From src/Core/0x0053DEC0_Math_Vector4f_Scaled.cpp
// FUNCTION: 0x0053DEC0
void Math::Vector4f::Scaled(Vector4f* out, float s) const
{
    float* o = &out->x;
    o[0] = s * x;
    o[1] = y * s;
    o[2] = z * s;
    o[3] = s * w;
}

// From src/Core/0x00568D30_Math_Vector4f_AddHomogeneous.cpp
// FUNCTION: 0x00568D30
Math::Vector4f* Math::Vector4f::AddHomogeneous(const Vector4f* other)
{
    Math::Vector4f tmp(other->x, other->y, other->z, other->w);
    this->NormalizeW();
    tmp.NormalizeW();
    float keepW = this->w;
    _mm_store_ps((float*)this, _mm_add_ps(_mm_load_ps((float*)this), _mm_load_ps(&tmp.x)));
    this->w = keepW;
    return this;
}

// From src/Core/0x0067A000_Math_Vector4f_Distance2D.cpp
// FUNCTION: 0x0067A000
float Math::Vector4f::Distance2D(const Vector4f* a, const Vector4f* b)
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
Math::Vector4f* Math::Vector4f::DividedByScalar(Vector4f* out, float divisor) const
{
    float inv = 1.0f / divisor;
    float* o = &out->x;
    o[0] = x * inv;
    o[1] = y * inv;
    o[2] = z * inv;
    o[3] = w * inv;
    return out;
}

// From src/Core/0x008377B0_Math_Vector4f_Copy.cpp
// FUNCTION: 0x008377B0
Math::Vector4f* Math::Vector4f::Copy(Math::Vector4f* __restrict dst, const Math::Vector4f* __restrict src)
{
    unsigned int* d = (unsigned int*)dst;
    const unsigned int* s = (const unsigned int*)src;
    unsigned int a = s[0];
    unsigned int b = s[1];
    d[0] = a;
    d[1] = b;
    unsigned int c = s[2];
    unsigned int w = s[3];
    d[2] = c;
    d[3] = w;
    return dst;
}

// From src/Core/0x00A38A20_Math_Vector4f_Add.cpp
// FUNCTION: 0x00A38A20
Math::Vector4f* Math::Vector4f::Add(Vector4f* result, const Vector4f* other) const
{
    result->v = _mm_add_ps(other->v, v);
    return result;
}
