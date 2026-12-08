// The original translation unit of the object 0x004D4580..0x004D4DD0 (tools/tu_map.py), functions in exe order
// (tools/tu_restore.py).

#include "PCH/CorePCH.h"
#include "Math/MathEpsilon.h"
#include "Math/MathPi.h"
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

// From src/Core/0x004D4580_Vector3_CopyXYZ.cpp
// FUNCTION: 0x004D4580
float *Vector3::CopyXYZ(const void *src)
{
    const float *s = (const float *)src;
    x = s[0];
    y = s[1];
    z = s[2];
    return &x;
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
        Vector3f *v = (Vector3f *)p;
        do
        {
            ((Endian *)v)->SwapVector3();
            v += 1;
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
        Math::Vector4f *v = (Math::Vector4f *)p;
        do
        {
            ((Endian *)v)->SwapVector4();
            v += 1;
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
    o->v = _mm_sub_ps(o->v, tmp.v);
    o->w = m;
    return out;
}

// From src/Core/0x004D47E0_Vector3_DivideScalar.cpp
// FUNCTION: 0x004D47E0
Math::Vector4f *Vector3::DivideScalar(Math::Vector4f *out, const Math::Vector4f *v, float s)
{
    s = 1.0f / s;
    out->x = v->x * s;
    out->y = v->y * s;
    out->z = v->z * s;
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
    __declspec(align(16)) Vector4f v1;
    __declspec(align(16)) Vector4f v0;
    const VectorUA4f *va = static_cast<const VectorUA4f *>(a);
    const VectorUA4f *vb = static_cast<const VectorUA4f *>(b);
    v0.x = va->x;
    v0.y = va->y;
    v0.z = va->z;
    v0.w = va->w;
    v1.x = vb->x;
    v1.y = vb->y;
    v1.z = vb->z;
    v1.w = vb->w;
    v0.NormalizeW();
    v1.NormalizeW();
    if (v0.x == v1.x && v0.y == v1.y && v0.z == v1.z && v0.w == v1.w)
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
Math::Vector4f *Vector3::FromSpherical(Math::Vector4f *out, float r, float a, float b)
{
    __declspec(align(16)) float t[4];
    float cosA;
    float sinA;
    float sinB;
    float cosB;
    DAO_SinCos(a, &sinA, &cosA);
    DAO_SinCos(b, &sinB, &cosB);
    out->x = cosA * r * sinB;
    out->y = sinA * r * sinB;
    out->z = r * cosB;
    t[0] = 0.0f;
    return out;
}

// From src/Core/0x004D4A10_Vector3_FromSphericalVector.cpp
// FUNCTION: 0x004D4A10
Math::Vector4f *Vector3::FromSphericalVector(Math::Vector4f *out, const Math::Vector4f *v)
{
    FromSpherical(out, v->x, v->y, v->z);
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
        if (1.0 < lo)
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
    const Vector3 *pa = static_cast<const Vector3 *>(a);
    const Vector3 *pb = static_cast<const Vector3 *>(b);
    __declspec(align(16)) Vector3 va(pa->x, pa->y, 0.0f);
    __declspec(align(16)) Vector3 vb(pb->x, pb->y, 0.0f);
    __declspec(align(16)) Vector3 normalizedB;
    // VC8 passes the result buffer as the first argument and returns its address.
    typedef Vector3 (*NormalizeByValue)(const Vector3 &);
    typedef Vector3 *(*NormalizeInto)(Vector3 *, const Vector3 &);
    NormalizeInto normalize = reinterpret_cast<NormalizeInto>((&Normalized));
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
    const Vector3 *pa = static_cast<const Vector3 *>(a);
    const Vector3 *pb = static_cast<const Vector3 *>(b);
    float r = (pb->y * pa->x - pa->y * pb->x < 0.0) ? -result : result;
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

// Folded with 0x00933D70 in DAOrigins.exe (unaligned 4-dword copy constructor).
Math::VectorUA4f::VectorUA4f(const VectorUA4f &o)
{
    const int *p = (const int *)&o;
    *(int *)&x = p[0];
    *(int *)&y = p[1];
    *(int *)&z = p[2];
    *(int *)&w = p[3];
}

// Folded with 0x00933D70 in DAOrigins.exe (element assignment in MeshLightmapRecord,
// HeadPreset::MaterialVector, ClothAttachment).
Math::VectorUA4f &Math::VectorUA4f::operator=(const VectorUA4f &o)
{
    const int *p = (const int *)&o;
    *(int *)&x = p[0];
    *(int *)&y = p[1];
    *(int *)&z = p[2];
    *(int *)&w = p[3];
    return *this;
}

// FUNCTION: 0x00933D70
Math::VectorUA4f::VectorUA4f(const void *src)
{
    const int *p = (const int *)src;
    *(int *)&x = p[0];
    *(int *)&y = p[1];
    *(int *)&z = p[2];
    *(int *)&w = p[3];
}
