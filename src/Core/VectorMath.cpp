// The original translation unit of the object 0x004D4580..0x004D4F40 (tools/tu_map.py), functions in exe order
// (tools/tu_restore.py).

#include "PCH/CorePCH.h"
#include "Endian.h"
#include "Math/Float4.h"
#include "Math/Vector3.h"
#include "Math/Vector3Decl.h"
#include "Math/Vector3f.h"
#include "Math/Vector4f.h"
#include "Math/VectorUA4f.h"
#include <dao_x87.h>
#include <math.h>
#include <ostream>
#include <xmmintrin.h>

#define MIN(a, b) ((a) < (b) ? (a) : (b))
#define MAX(a, b) ((a) > (b) ? (a) : (b))

static __forceinline float Len2(Vector3 v)
{
    return v.y * v.y + v.x * v.x + v.z * v.z;
}

__forceinline void Multiply(volatile float &out, const volatile float &a, float b)
{
    out = a * b;
}

__forceinline Math::Float4 MakeZero() throw()
{
    return Math::Float4(0.0f, 0.0f, 0.0f, 0.0f);
}

// From src/Core/0x004D4580_Vector3_CopyXYZ.cpp
// FUNCTION: 0x004D4580
void *Vector3::CopyXYZ(void *src)
{
    const float *s = (const float *)src;
    x = s[0];
    y = s[1];
    z = s[2];
    return this;
}

// From src/Core/0x004D45A0_Vector3_FromVector4Homogeneous.cpp
// FUNCTION: 0x004D45A0
void *Vector3::FromVector4Homogeneous(void *v)
{
    Math::VectorUA4f local(v);
    local.DivideByW();
    x = local.x;
    y = local.y;
    z = local.z;
    return this;
}

// From src/Core/0x004D45E0_Endian_SwapVector3.cpp
// FUNCTION: 0x004D45E0
void Endian::SwapVector3()
{
    SwapUInt32Array(this, 3);
}

// From src/Resources/0x004D45F0_Endian_SwapVector3Array.cpp
// FUNCTION: 0x004D45F0
void Endian::SwapVector3Array(void *p, int count)
{
    if (0 < count)
    {
        do
        {
            ((Endian *)p)->SwapVector3();
            p = (void *)((int)p + 0x10);
            count = count + -1;
        } while (count != 0);
    }
}

// From src/Resources/0x004D4620_Endian_SwapVector4Array.cpp
// FUNCTION: 0x004D4620
void Endian::SwapVector4Array(void *p, int count)
{
    if (count > 0)
    {
        do
        {
            ((Endian *)p)->SwapVector4();
            p = (char *)p + 0x10;
            count = count - 1;
        } while (count != 0);
    }
}

// FUNCTION: 0x004D4650
Math::Vector4f *Math::Vector4f::NormalizeW()
{
    float s = (-fabsf(w) >= 0.0f) ? 1.0f : w;
    float r = 1.0f / s;
    __declspec(align(16)) float t[4];
    t[0] = r;
    t[1] = r;
    t[2] = r;
    t[3] = r;
    __m128 b = _mm_load_ps(t);
    __m128 v = _mm_load_ps(&x);
    v = _mm_mul_ps(v, b);
    _mm_store_ps(&x, v);
    return this;
}

// FUNCTION: 0x004D46C0
Math::Vector4f *__cdecl Math::Vector4f::AddHomogeneous(Vector4f *out, const Vector4f *a, const Vector4f *b)
{
    Math::Vector4f *o = out;
    const Math::Vector4f *pa = a;
    const Math::Vector4f *pb = b;
    o->x = pa->x;
    o->y = pa->y;
    o->z = pa->z;
    o->w = pa->w;
    Math::Vector4f tmp(pb->x, pb->y, pb->z, pb->w);
    o->NormalizeW();
    tmp.NormalizeW();
    float m = (o->w > tmp.w) ? o->w : tmp.w;
    __m128 v = _mm_add_ps(_mm_load_ps(&o->x), _mm_load_ps(&tmp.x));
    _mm_store_ps(&o->x, v);
    o->w = m;
    return out;
}

// FUNCTION: 0x004D4750
Math::Vector4f *__cdecl Math::Vector4f::SubHomogeneous(Vector4f *out, const Vector4f *a, const Vector4f *b)
{
    Math::Vector4f *o = out;
    const float *fa = &a->x;
    const float *fb = &b->x;
    o->x = fa[0];
    o->y = fa[1];
    o->z = fa[2];
    o->w = fa[3];
    Math::Vector4f tmp(fb[0], fb[1], fb[2], fb[3]);
    o->NormalizeW();
    tmp.NormalizeW();
    float m = (o->w > tmp.w) ? o->w : tmp.w;
    *(__m128 *)o = _mm_sub_ps(*(__m128 *)o, *(__m128 *)&tmp);
    o->w = m;
    return out;
}

// From src/Core/0x004D47E0_Vector3_DivideScalar.cpp
// FUNCTION: 0x004D47E0
void *Vector3::DivideScalar(void *out, void *v, float s)
{
    s = 1.0f / s;
    ((float *)out)[0] = ((float *)v)[0] * s;
    ((float *)out)[1] = ((float *)v)[1] * s;
    ((float *)out)[2] = ((float *)v)[2] * s;
    return out;
}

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

// From src/Core/0x004D4880_Math_VectorUA4f_EqualsHomogeneous.cpp
// FUNCTION: 0x004D4880
int __cdecl Math::VectorUA4f::EqualsHomogeneous(void *a, void *b)
{
    __declspec(align(16)) Vector4f v[2];
    v[0].x = ((float *)a)[0];
    v[0].y = ((float *)a)[1];
    v[0].z = ((float *)a)[2];
    v[0].w = ((float *)a)[3];
    v[1].x = ((float *)b)[0];
    v[1].y = ((float *)b)[1];
    v[1].z = ((float *)b)[2];
    v[1].w = ((float *)b)[3];
    v[0].NormalizeW();
    v[1].NormalizeW();
    if (v[0].x == v[1].x && v[0].y == v[1].y && v[0].z == v[1].z && v[0].w == v[1].w)
    {
        return 1;
    }
    return 0;
}

// From src/Core/0x004D4930_Math_VectorUA4f_NotEqualsHomogeneous.cpp
// FUNCTION: 0x004D4930
bool __cdecl Math::VectorUA4f::NotEqualsHomogeneous(void *a, void *b)
{
    bool r = (unsigned char)Math::VectorUA4f::EqualsHomogeneous(a, b);
    return !r;
}

// From src/Core/0x004D4950_Math_Vector4f_Dot4.cpp
// FUNCTION: 0x004D4950
float __cdecl Math::Vector4f::Dot4(const Vector4f &a, const Vector4f &b)
{
    __m128 m = _mm_mul_ps(a.v, b.v);
    return m.m128_f32[0] + m.m128_f32[1] + m.m128_f32[2] + m.m128_f32[3];
}

// From src/Core/0x004D4990_Vector3_FromSpherical.cpp
// FUNCTION: 0x004D4990
void *Vector3::FromSpherical(void *out, float r, float a, float b)
{
    __declspec(align(16)) float t[4];
    float cosA;
    float sinA;
    float sinB;
    float cosB;
    DAO_SinCos(a, &sinA, &cosA);
    DAO_SinCos(b, &sinB, &cosB);
    Vector3 *v = (Vector3 *)out;
    v->x = cosA * r * sinB;
    v->y = sinA * r * sinB;
    v->z = r * cosB;
    t[0] = 0.0f;
    return out;
}

// From src/Core/0x004D4A10_Vector3_FromSphericalVector.cpp
// FUNCTION: 0x004D4A10
void *Vector3::FromSphericalVector(void *out, void *v)
{
    Vector3 *src = (Vector3 *)v;
    FromSpherical(out, src->x, src->y, src->z);
    return out;
}

// FUNCTION: 0x004D4A40
Vector3f __cdecl Vector3::ToSpherical(const Math::Vector4f *v)
{
    volatile float arg;
    float x = v->x;
    float y = v->y;
    float z = v->z;
    Vector3f out(0.0f, 0.0f, 0.0f);

    out.x = sqrtf(x * x + y * y + z * z);
    out.y = atan2f(y, x);
    out.z = 0.0f;
    if (out.x > 0.0f)
    {
        // Keep the original float rounding before comparing in double precision.
        arg = z / out.x;
        double c = arg;
        float lo = -1.0 > c ? -1.0f : (float)c;
        if (1.0 < (volatile float &)lo)
        {
            arg = 1.0f;
            volatile float angle = (float)acos((double)arg);
            out.z = angle;
            return out;
        }
        if (-1.0 > c)
        {
            arg = -1.0f;
            volatile float angle = (float)acos((double)arg);
            out.z = angle;
            return out;
        }
        volatile float angle = (float)acos(c);
        out.z = angle;
    }
    return out;
}

// From src/Core/0x004D4B80_Vector3_AngleBetweenUnit.cpp
// FUNCTION: 0x004D4B80
float __cdecl Vector3::AngleBetweenUnit(void *a, void *b)
{
    Vector3 *va = (Vector3 *)a;
    Vector3 *vb = (Vector3 *)b;
    float dot = va->y * vb->y + va->x * vb->x + va->z * vb->z;
    float ad = fabsf(dot);
    if (ad >= 1.0f)
    {
        return dot < 0.0f ? 3.1415927f : 0.0f;
    }
    return (float)acos((double)dot);
}

// From src/Core/0x004D4BF0_Vector3_AngleBetweenUnitDegrees.cpp
// FUNCTION: 0x004D4BF0
float Vector3::AngleBetweenUnitDegrees(void *a, void *b)
{
    return (float)(AngleBetweenUnit(a, b) * 57.29582595825195);
}

// FUNCTION: 0x004D4C20
float __cdecl Vector3::AngleBetweenRadians(const void *a, const void *b)
{
    __declspec(align(16)) Vector3 va(((const float *)a)[0], ((const float *)a)[1], 0.0f);
    __declspec(align(16)) Vector3 vb(((const float *)b)[0], ((const float *)b)[1], 0.0f);
    __declspec(align(16)) Vector3 normalizedB;
    // VC8 passes the result buffer as the first argument and returns its address.
    typedef Vector3 (*NormalizeByValue)(const Vector3 &);
    typedef Vector3 *(*NormalizeInto)(Vector3 *, const Vector3 &);
    NormalizeInto normalize = reinterpret_cast<NormalizeInto>(static_cast<NormalizeByValue>(&Normalized));
    // Relies on right-to-left argument evaluation so normalize(&normalizedB, vb) reads vb before normalize(&vb, va)
    // reuses vb's storage for exact bytes.
    return AngleBetweenUnit(normalize(&vb, va), normalize(&normalizedB, vb));
}

// From src/Core/0x004D4C90_Vector3_AngleBetween.cpp
// FUNCTION: 0x004D4C90
float Vector3::AngleBetween(const Vector3 *a, const Vector3 *b)
{
    float r = AngleBetweenRadians(a, b);
    return (float)(r * 57.29582595825195);
}

// From src/Core/0x004D4CC0_Vector3_SignedAngleBetweenRadians.cpp
// FUNCTION: 0x004D4CC0
float Vector3::SignedAngleBetweenRadians(void *a, void *b)
{
    float result = AngleBetweenUnit(a, b);
    float *pa = (float *)a;
    float *pb = (float *)b;
    float r = (pb[1] * pa[0] - pa[1] * pb[0] < 0.0) ? -result : result;
    return r;
}

// From src/Core/0x004D4D10_Vector3_SignedAngleBetween.cpp
// FUNCTION: 0x004D4D10
float Vector3::SignedAngleBetween(void *a, void *b)
{
    float r = SignedAngleBetweenRadians(a, b);
    return r * 57.29582595825195;
}

class WideStringStream;

// FUNCTION: 0x004D4D40
WideStringStream &__cdecl operator<<(WideStringStream &stream, const Vector3 &vec)
{
    void *p = &stream ? (char *)&stream + 8 : 0;
    std::operator<<(*(std::wostream *)p, L"[");
    const float *v = &vec.x;
    void *esi = (char *)&stream + 8;
    std::operator<<(((std::wostream *)esi)->operator<<(v[0]), L" ");
    std::operator<<(((std::wostream *)esi)->operator<<(v[1]), L" ");
    ((std::wostream *)esi)->operator<<(v[2]);
    std::operator<<(*(std::wostream *)(&stream ? esi : 0), L"]");
    return stream;
}

// From src/Core/0x004D4DD0_Math_VectorUA4f_VectorUA4f.cpp
// FUNCTION: 0x004D4DD0
Math::VectorUA4f::VectorUA4f(float x, float y, float z, float w)
{
    this->x = x;
    this->y = y;
    this->z = z;
    this->w = w;
}

// From src/Core/0x004D4DF0_Math_VectorUA4f_Set.cpp
// FUNCTION: 0x004D4DF0
void Math::VectorUA4f::Set(float x, float y, float z, float w)
{
    this->x = x;
    this->y = y;
    this->z = z;
    this->w = w;
}

// From src/Core/0x004D4E10_Math_Vector4f_DivideByW.cpp
// FUNCTION: 0x004D4E10
Math::VectorUA4f *Math::VectorUA4f::DivideByW()
{
    if (w != 0.0f)
    {
        float r = 1.0f / w;
        x = r * x;
        y = y * r;
        z = r * z;
        w = 1.0f;
    }
    return this;
}

// From src/Core/0x004D4E50_Math_Vector4f_Zero.cpp
// FUNCTION: 0x004D4E50
const Math::Float4 *__cdecl Math::Float4::Zero()
{
    static Math::Float4 s_vector = MakeZero();
    return &s_vector;
}

Math::Float4::Float4(const Float4 &other)
{
    const int *p = (const int *)&other;
    *(int *)&x = p[0];
    *(int *)&y = p[1];
    *(int *)&z = p[2];
    *(int *)&w = p[3];
}

Math::Float4 &Math::Float4::operator=(const Float4 &other)
{
    const int *p = (const int *)&other;
    *(int *)&x = p[0];
    *(int *)&y = p[1];
    *(int *)&z = p[2];
    *(int *)&w = p[3];
    return *this;
}

// folded in the exe with Math::VectorUA4f::VectorUA4f (0x004D4DD0)
__declspec(noinline) Math::Float4::Float4(float x_, float y_, float z_, float w_)
{
    x = x_;
    y = y_;
    z = z_;
    w = w_;
}

// FUNCTION: 0x004D4E90
Math::VectorUA4f *Math::VectorUA4f::SetFromVector3W(const float *xyz, float w)
{
    x = xyz[0];
    y = xyz[1];
    z = xyz[2];
    this->w = w;
    return this;
}

// FUNCTION: 0x004D4EB0
bool Vector3::Equals(const Vector3 *a, const Vector3 *b)
{
    return a->x == b->x && a->y == b->y && a->z == b->z;
}

// From src/Core/0x004D4EF0_Vector3_NotEquals.cpp
// FUNCTION: 0x004D4EF0
bool Vector3::NotEquals(const Vector3 *a, const Vector3 *b)
{
    return !Equals(a, b);
}

// FUNCTION: 0x004D4F10
const Vector3 &Vector3::Zero()
{
    static Vector3 s_vector(0.0f, 0.0f, 0.0f);
    return s_vector;
}
