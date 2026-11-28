#include "Math/Vector3.h"
#include "Math/Vector3f.h"
#include <math.h>
#include <ostream>
#include "Math/Vector4f.h"
#include "Math/VectorUA4f.h" // verified class header (tools/adopt.py)
#include <dao_x87.h>
#include <xmmintrin.h>

template <> std::wostream &std::operator<<(std::wostream &, const wchar_t *);
template <> std::wostream &std::wostream::operator<<(float);

extern const wchar_t DAT_00af0c94[];
extern const wchar_t DAT_00af0ca0[];
extern const wchar_t DAT_00af0ca4[];

static __forceinline float Len2(Vector3 v)
{
    return v.y * v.y + v.x * v.x + v.z * v.z;
}

__forceinline void Multiply(volatile float &out, const volatile float &a, float b)
{
    out = a * b;
}

// The inline accessor's COMDAT is emitted by NormalizedOrXAxis.
// FUNCTION: 0x00451960 Vector3::UnitX

// From src/Core/0x00451990_Vector3_Magnitude.cpp
// FUNCTION: 0x00451990
float Vector3::Magnitude(const Vector3 &v)
{
    return sqrt(v.x * v.x + v.y * v.y + v.z * v.z);
}

// FUNCTION: 0x00451A30
Vector3 Vector3::Normalized(const Vector3 &v)
{
    Vector3 out;
    float lenSq = v.x * v.x + v.y * v.y + v.z * v.z;
    if (lenSq <= 0.000001f)
    {
        const Vector3 *u = UnitX();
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

// Take the address of the inline accessor to emit its COMDAT.
// FUNCTION: 0x00465770 Vector3::Zero
extern __declspec(selectany) const Vector3 &(*const g_vector3ZeroEntry)() = &Vector3::Zero;

// From src/Core/0x004CB4D0_Vector3_FromHomogeneous.cpp
// FUNCTION: 0x004CB4D0
void *Vector3::FromHomogeneous(void *v)
{
    float *p = (float *)v;
    float inv;
    if (p[3] != 0.0f)
    {
        inv = 1.0f / p[3];
    }
    else
    {
        inv = 1.0f;
    }
    x = inv * p[0];
    y = p[1] * inv;
    z = inv * p[2];
    return this;
}

// From src/Core/0x004D4580_Vector3_CopyXYZ.cpp
// FUNCTION: 0x004D4580
void *Vector3::CopyXYZ(void *src)
{
    x = *(float *)src;
    y = *(float *)((char *)src + 4);
    z = *(float *)((char *)src + 8);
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

// FUNCTION: 0x004D4D40
void *__cdecl operator<<(void *stream, Vector3 &vec)
{
    void *p = stream ? (char *)stream + 8 : 0;
    std::operator<<(*(std::wostream *)p, DAT_00af0ca0);
    float *v = &vec.x;
    void *esi = (char *)stream + 8;
    std::operator<<(((std::wostream *)esi)->operator<<(v[0]), DAT_00af0ca4);
    std::operator<<(((std::wostream *)esi)->operator<<(v[1]), DAT_00af0ca4);
    ((std::wostream *)esi)->operator<<(v[2]);
    std::operator<<(*(std::wostream *)(stream ? esi : 0), DAT_00af0c94);
    return stream;
}

// From src/Core/0x004D4EF0_Vector3_NotEquals.cpp
// FUNCTION: 0x004D4EF0
bool Vector3::NotEquals(const Vector3 *a, const Vector3 *b)
{
    return !Equals(a, b);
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

// FUNCTION: 0x004EDE20 Vector3::UnitY
extern __declspec(selectany) Vector3 *(*const g_vector3UnitYEntry)() = &Vector3::UnitY;

// From src/Core/0x004EDE50_Vector3_NormalizedOrXAxis.cpp
// FUNCTION: 0x004EDE50
Vector3 *__cdecl Vector3::NormalizedOrXAxis(Vector3 *out, const Vector3 *in)
{
    const Vector3 *v = (const Vector3 *)in;
    Vector3 *o = (Vector3 *)out;
    float len2 = v->x * v->x + v->y * v->y + v->z * v->z;
    if (len2 <= 1e-06f)
    {
        const Vector3 *u = UnitX();
        o->x = u->x;
        o->y = u->y;
        o->z = u->z;
    }
    else
    {
        float r;
        _mm_store_ss(&r, _mm_rsqrt_ss(_mm_load_ss(&len2)));
        float f = (3.0 - r * r * len2) * 0.5 * r;
        float fy = f * v->y;
        float fz;
        Multiply(fz, v->z, f);
        o->x = f * v->x;
        o->y = fy;
        o->z = fz;
    }
    return out;
}

// From src/Core/0x004EE570_Vector3_ToAngle.cpp
// FUNCTION: 0x004EE570
float Vector3::ToAngle(const Vector3 &v)
{
    float a = (float)atan2(-v.x, v.y);
    return (float)(a * 57.29582595825195);
}

// From src/Core/0x004EE5A0_Vector3_Elevation.cpp
// FUNCTION: 0x004EE5A0
float __cdecl Vector3::Elevation(const Vector3 *v)
{
    float x = v->x;
    float y = v->y;
    double z = v->z;
    float xx = x * x;
    float yy = y * y;
    float s = yy + xx;
    float r = (float)sqrt((double)s);
    float a = (float)atan2(z, (double)r);
    return (float)(a * 57.29582595825195);
}

// From src/Core/0x0053DFA0_Vector3_RotateAboutAxis.cpp
// FUNCTION: 0x0053DFA0
Vector3 *Vector3::RotateAboutAxis(Vector3 *__restrict out, const Vector3 *v, const Vector3 *axis, float angle)
{
    float c;
    float s;
    DAO_SinCos(angle, &s, &c);
    float t = 1.0f - c;
    double xyt = (double)(axis->y * (t * axis->x));
    double zs = (double)(axis->z * s);
    double x = axis->x;
    double xzt = (double)(axis->z * (t * axis->x));
    double ys = (double)(axis->y * s);
    Vector3 r;
    r.x = ((x * x - 1.0f) * t + 1.0f) * v->x + (xyt - zs) * v->y + (ys + xzt) * v->z;
    r.y = (xyt + zs) * v->x + ((axis->y * axis->y - 1.0f) * t + 1.0f) * v->y +
          (axis->y * t * axis->z - axis->x * s) * v->z;
    double zy = (axis->y * t * axis->z + axis->x * s) * v->y;
    r.z = zy + (xzt - ys) * v->x + ((axis->z * axis->z - 1.0f) * t + 1.0f) * v->z;
    *out = r;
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
Vector3 *__cdecl Vector3::Normalized(Vector3 *out, const Vector3 *in)
{
    float len2 = in->x * in->x + in->y * in->y + in->z * in->z;
    float r;
    _mm_store_ss(&r, _mm_rsqrt_ss(_mm_load_ss(&len2)));
    float ty = in->y * r;
    float tz = in->z * r;
    out->x = in->x * r;
    out->y = ty;
    out->z = tz;
    return out;
}

// FUNCTION: 0x0057C4F0 Vector3::UnitZ
extern __declspec(selectany) Vector3 *(*const g_vector3UnitZEntry)() = &Vector3::UnitZ;

// From src/Core/0x005B0DB0_Vector3_Lerp.cpp
// FUNCTION: 0x005B0DB0
float *__cdecl Vector3::Lerp(float *out, float *a, float *b, float t)
{
    __declspec(align(16)) float s1[4];
    __declspec(align(16)) float s2[4];
    s1[0] = b[0] * t;
    s1[1] = b[1] * t;
    s1[2] = b[2] * t;
    float omt = 1.0f - t;
    s2[0] = a[0] * omt;
    s2[1] = a[1] * omt;
    s2[2] = a[2] * omt;
    __m128 r = _mm_add_ps(_mm_load_ps(s2), _mm_load_ps(s1));
    _mm_store_ps(out, r);
    return out;
}

// From src/Core/0x00679FB0_Vector3_Length2D.cpp
// FUNCTION: 0x00679FB0
float Vector3::Length2D(float *v)
{
    __declspec(align(16)) Vector3 t(v[0], v[1], 0.0f);
    return sqrtf(t.Dot(t));
}

// From src/Core/0x00764500_Vector3_NotEquals3.cpp
// FUNCTION: 0x00764500
bool Vector3::NotEquals3(void *other)
{
    Vector3 *o = (Vector3 *)other;
    int eq;
    if (x == o->x && y == o->y && z == o->z)
        eq = 1;
    else
        eq = 0;
    return !(unsigned char)eq;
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
