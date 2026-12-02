// The original translation unit of the object 0x004CB340..0x004CC0A0 (tools/tu_map.py), functions in exe order
// (tools/tu_restore.py).

// The original translation unit of the object 0x004CB340..0x004CC0A0 (tools/tu_map.py), functions in exe order
// (tools/tu_restore.py).

#define MIN(a, b) ((a) < (b) ? (a) : (b))
#define MAX(a, b) ((a) > (b) ? (a) : (b))
#include "Math/VectorUA4f.h"
#include "Math/Vector4f.h"

namespace
{
class StaticVectorUA4f : public Math::VectorUA4f
{
  public:
    StaticVectorUA4f(const void *src) throw() : VectorUA4f(src)
    {
    }
    ~StaticVectorUA4f() throw()
    {
    }
};

} // namespace

#include "Quaternion.h"
#include "Math/Vector3f.h"
#include <xmmintrin.h>
#include <math.h>

static __forceinline float TwiceDiffTimes(float a, float b, float c)
{
    return (a - b) * 2.0 * c;
}

__forceinline void *operator new(unsigned int, Math::Vector4f *storage)
{
    return storage;
}

struct __declspec(align(16)) QuatCrossVec
{
    float x, y, z, w;
};

// From src/Core/0x004CB640_Quaternion_Multiply.cpp

#include "Endian.h"
#include "Angle.h"

namespace Math
{
float __cdecl ReciprocalNR(float x);

}

#include "Math/Vector3.h"
#include <ostream>
#include <dao_x87.h>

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

#include "Math/Float4.h"

// From src/Core/0x004CB340_Math_VectorUA4f_Equals4.cpp
// FUNCTION: 0x004CB340
int __cdecl Math::VectorUA4f::Equals4(float *a, float *b)
{
    if (a[0] == b[0] && a[1] == b[1] && a[2] == b[2] && a[3] == b[3])
    {
        return 1;
    }
    return 0;
}

// From src/Core/0x004CB390_Math_VectorUA4f_NotEquals4.cpp
// FUNCTION: 0x004CB390
bool __cdecl Math::VectorUA4f::NotEquals4(float *a, float *b)
{
    return !(unsigned char)Equals4(a, b);
}

// From src/Core/0x004CB3B0_Math_VectorUA4f_Dot4.cpp
// FUNCTION: 0x004CB3B0
float __cdecl Math::VectorUA4f::Dot4(float *a, float *b)
{
    return a[1] * b[1] + *a * *b + a[2] * b[2] + a[3] * b[3];
}

namespace Math
{
// FUNCTION: 0x004CB3E0
float __cdecl FastSin(float x)
{
    float a = x * x;
    float b = (float)(a * -2.3900000201138027e-08);
    b = (float)(b + 2.7526000394573202e-06);
    b = (float)(b * a);
    b = (float)(b - 0.00019840900495182723);
    b = (float)(b * a);
    b = (float)(b + 0.008333331905305386);
    b = (float)(b * a);
    b = (float)(b - 0.1666666716337204);
    b = (float)(a * b);
    b = (float)(b + 1.0);
    return x * b;
}

} // namespace Math

// From src/Core/0x004CB480_Endian_SwapVector4.cpp
// FUNCTION: 0x004CB480
void Endian::SwapVector4()
{
    SwapUInt32Array(this, 4);
}

// FUNCTION: 0x004CB490
float __cdecl Math::ReciprocalNR(float x)
{
    float r;
    _mm_store_ss(&r, _mm_rcp_ss(_mm_load_ss(&x)));
    r = (float)((2.0 - r * x) * r);
    return r;
}

namespace Math
{
int __cdecl IsWithinTolerance(float a, float b, float tol);

float __cdecl SineEaseLookup(float t);

float __cdecl FastSqrt(float x);

} // namespace Math

static __forceinline float Rsqrt(float x)
{
    float r;
    _mm_store_ss(&r, _mm_rsqrt_ss(_mm_load_ss(&x)));
    r = r * ((3.0 - r * r * x) * 0.5);
    return r;
}

namespace Math
{
float __cdecl FastSqrtNoRefine(float x);

}

static __forceinline float RsqrtEstimate(float x)
{
    float r;
    _mm_store_ss(&r, _mm_rsqrt_ss(_mm_load_ss(&x)));
    return r;
}

#include "Math/SineFade.h"

namespace Math
{
float __stdcall Lerp(float a, float b, float t);

float __stdcall InverseLerp(float a, float b, float c);

float __cdecl Clamp(float value, float maximum, float minimum);

} // namespace Math

#define MAXM(a, b) (((a) > (b)) ? (a) : (b))
#define MINM(a, b) (((a) < (b)) ? (a) : (b))

namespace Math
{
unsigned short *__cdecl FloatsToHalfFloats(unsigned short *dest, const float *source, unsigned int count);

float SphereVolume(float radius);

float __cdecl BoxVolume(float *extents);

float __cdecl SphereVolume(float radius);

float __cdecl CapsuleVolume(float length, float radius);

} // namespace Math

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

// From src/Core/0x004CB510_Math_Vector4f_Cross.cpp
// FUNCTION: 0x004CB510
Math::Vector4f *__cdecl Math::Vector4f::Cross(Vector4f *out, const Vector4f *a, const Vector4f *b)
{
    Math::Vector4f la;
    Math::Vector4f lb;
    la.x = ((const float *)a)[0];
    la.y = ((const float *)a)[1];
    la.z = ((const float *)a)[2];
    la.w = ((const float *)a)[3];
    lb.x = ((const float *)b)[0];
    lb.y = ((const float *)b)[1];
    lb.z = ((const float *)b)[2];
    lb.w = ((const float *)b)[3];
    la.NormalizeW();
    lb.NormalizeW();
    __declspec(align(16)) Math::Vector4f t;
    float inv = lb.w != 0.0f ? 1.0f / lb.w : 1.0f;
    t.x = lb.x * inv;
    t.y = *(volatile float *)&lb.y * inv;
    t.z = lb.z * inv;
    t.w = 0.0f;
    inv = la.w != 0.0f ? 1.0f / la.w : 1.0f;
    Math::Vector4f u;
    u.x = la.x * inv;
    u.y = la.y * inv;
    u.z = la.z * inv;
    float *o = (float *)out;
    o[0] = t.z * u.y - t.y * u.z;
    o[1] = t.x * u.z - t.z * u.x;
    o[2] = t.y * u.x - t.x * u.y;
    return out;
}

// FUNCTION: 0x004CB640
Quaternion *Quaternion::Multiply(Quaternion *out, const Quaternion &a, const Quaternion &b)
{
    out->x = a.w * b.x + a.x * b.w + a.y * b.z - a.z * b.y;
    out->y = a.w * b.y - a.x * b.z + a.y * b.w + a.z * b.x;
    out->z = a.w * b.z + a.x * b.y - a.y * b.x + a.z * b.w;
    out->w = a.w * b.w - a.x * b.x - a.y * b.y - a.z * b.z;
    return out;
}

// From src/Core/0x004CB6D0_Quaternion_RotateVector.cpp
// FUNCTION: 0x004CB6D0
Vector3 *Quaternion::RotateVector(Vector3 *out, const Quaternion *q, const Vector3 *v)
{
    float xx = q->x * q->x;
    float yy = q->y * q->y;
    float zz = q->z * q->z;
    float yx = q->y * q->x;
    float zx = q->z * q->x;
    float wx = q->w * q->x;
    float zy = q->z * q->y;
    float wy = q->w * q->y;
    float zw = q->z * q->w;
    Vector3 r;
    r.x = v->x * (1.0 - (zz + yy) * 2.0) + (yx - zw) * 2.0 * v->y + (wy + zx) * 2.0 * v->z;
    r.y = (1.0 - (zz + xx) * 2.0) * v->y + (yx + zw) * 2.0 * v->x + (zy - wx) * 2.0 * v->z;
    r.z = v->x * ((zx - wy) * 2.0) + (wx + zy) * 2.0 * v->y + (1.0 - (xx + yy) * 2.0) * v->z;
    *out = r;
    return out;
}

// From src/Core/0x004CB800_Quaternion_RotateVector4.cpp
// FUNCTION: 0x004CB800
Math::Float4 *Quaternion::RotateVector4(Math::Float4 *out, const Quaternion *q, const Math::Float4 *v)
{
    float xx = q->x * q->x;
    float yy = q->y * q->y;
    float zz = q->z * q->z;
    float yx = q->y * q->x;
    float zx = q->z * q->x;
    float wx = q->w * q->x;
    float zy = q->z * q->y;
    float wy = q->w * q->y;
    float zw = q->z * q->w;
    Math::Float4 r;
    r.x = v->x * (1.0 - (zz + yy) * 2.0) + (yx - zw) * 2.0 * v->y + (wy + zx) * 2.0 * v->z;
    r.y = (1.0 - (zz + xx) * 2.0) * v->y + (yx + zw) * 2.0 * v->x + (zy - wx) * 2.0 * v->z;
    r.z = v->x * ((zx - wy) * 2.0) + (wx + zy) * 2.0 * v->y + (1.0 - (xx + yy) * 2.0) * v->z;
    r.w = v->w;
    *out = r;
    return out;
}

namespace Math
{
// FUNCTION: 0x004CB930
float __cdecl FastAtan2(float a, float b)
{
    float r;
    float off;
    if (a > b)
    {
        float y;
        _mm_store_ss(&y, _mm_rcp_ss(_mm_load_ss(&a)));
        y = (float)((2.0 - a * y) * y);
        r = -b * y;
        off = 1.5707950592041016f;
    }
    else
    {
        float y;
        _mm_store_ss(&y, _mm_rcp_ss(_mm_load_ss(&b)));
        y = (float)((2.0 - b * y) * y);
        r = a * y;
        off = 0.0f;
    }
    float s = r * r;
    float t = (float)(s * 0.0028662257827818394);
    t = (float)(t - 0.016165737062692642);
    t = (float)(t * s);
    t = (float)(t + 0.042909614741802216);
    t = (float)(t * s);
    t = (float)(t - 0.07528963685035706);
    t = (float)(t * s);
    t = (float)(t + 0.10656263679265976);
    t = (float)(t * s);
    t = (float)(t - 0.14208899438381195);
    t = (float)(t * s);
    t = (float)(t + 0.19993551075458527);
    t = (float)(t * s);
    t = (float)(t - 0.33333146572113037);
    t = (float)(t * s);
    t = (float)(t + 1.0);
    t = (float)(r * t);
    return (float)(t + off);
}

} // namespace Math

static __forceinline float RotationDot(const Quaternion &a, const Quaternion &b)
{
    const double ax = a.x;
    const double bw = b.w;
    return ax * b.x + a.y * b.y + a.z * b.z + a.w * bw;
}

static __forceinline void BlendRotations(Quaternion *out, const Quaternion *a, const Quaternion *b, float fromWeight,
                                         float toWeight)
{
    const double aX = fromWeight * a->x;
    const double bX = b->x * toWeight;
    out->x = bX + aX;
    out->y = fromWeight * a->y + toWeight * b->y;

    const double bZ = toWeight * b->z;
    out->z = a->z * fromWeight + bZ;

    const float &aW = a->w;
    const double bW = toWeight * b->w;
    out->w = bW + fromWeight * aW;
}

// FUNCTION: 0x004CBAA0
static void SlerpImpl(Quaternion *out, const Quaternion *a, const Quaternion *b, float t)
{
    float dot = RotationDot(*a, *b);
    float absDot = (float)fabs(dot);

    float fromWeight;
    float toWeight;
    if (1.0 - absDot > 1.0e-6f)
    {
        float sineSquared = 1.0 - absDot * absDot;
        float estimate;
        __m128 squaredInput = _mm_load_ss(&sineSquared);
        _mm_store_ss(&estimate, _mm_rsqrt_ss(squaredInput));
        float inverseSine = (3.0 - estimate * estimate * sineSquared) * 0.5 * estimate;
        float theta = Math::FastAtan2(sineSquared * inverseSine, absDot);
        fromWeight = Math::FastSin((1.0 - t) * theta) * inverseSine;
        toWeight = Math::FastSin(theta * t) * inverseSine;
    }
    else
    {
        fromWeight = 1.0 - t;
        toWeight = t;
    }

    bool flipDestination = !(dot >= 0.0f);
    if (flipDestination)
    {
        toWeight = -toWeight;
    }
    BlendRotations(out, a, b, fromWeight, toWeight);
}

// From src/Core/0x004CBC10_Quaternion_Slerp.cpp
// FUNCTION: 0x004CBC10
Quaternion *__cdecl Quaternion::Slerp(Quaternion *out, const Quaternion *a, const Quaternion *b, float t)
{
    out->x = 0.0f;
    out->y = 0.0f;
    out->z = 0.0f;
    out->w = 1.0f;
    SlerpImpl(out, a, b, t);
    return out;
}

// From src/Core/0x004CBC40_Quaternion_FromAxisAngle.cpp
// FUNCTION: 0x004CBC40
Quaternion *Quaternion::FromAxisAngle(const float *axis, float angle)
{
    float s;
    float *cp = &angle;
    float *sp = &s;
    DAO_SinCos(angle * 0.5, sp, cp);
    w = angle;
    x = axis[0] * s;
    y = axis[1] * s;
    z = axis[2] * s;
    return this;
}

// From src/Core/0x004CBCB0_Quaternion_Conjugate.cpp
// FUNCTION: 0x004CBCB0
Quaternion *Quaternion::Conjugate(Quaternion *__restrict out)
{
    out->x = -x;
    out->y = -y;
    out->z = -z;
    out->w = w;
    return out;
}

// From src/Core/0x004CBCE0_Quaternion_GetXAxis.cpp
// FUNCTION: 0x004CBCE0
void Quaternion::GetXAxis(float *out)
{
    out[0] = 1.0 - (y * y + z * z) * 2.0;
    out[1] = (w * z + y * x) * 2.0;
    out[2] = (x * z - y * w) * 2.0;
}

// From src/Core/0x004CBD30_Quaternion_GetYAxis.cpp
// FUNCTION: 0x004CBD30
void Quaternion::GetYAxis(float *out)
{
    out[0] = (x * y - w * z) * 2.0;
    out[1] = 1.0 - (x * x + z * z) * 2.0;
    out[2] = (z * y + x * w) * 2.0;
}

// From src/Core/0x004CBD80_Quaternion_GetZAxis.cpp
// FUNCTION: 0x004CBD80
void Quaternion::GetZAxis(float *out)
{
    out[0] = (w * y + z * x) * 2.0;
    out[1] = (z * y - x * w) * 2.0;
    out[2] = 1.0 - (x * x + y * y) * 2.0;
}

// From src/Core/0x004CBDD0_Quaternion_FromDirectionZUp.cpp
// FUNCTION: 0x004CBDD0
Quaternion *__cdecl Quaternion::FromDirectionZUp(Quaternion *out, const Math::Vector4f *dir)
{
    Quaternion *q = out;
    __declspec(align(16)) Math::Vector4f cross;
    __declspec(align(16)) Math::Vector4f zdown;
    zdown.x = 0.0f;
    zdown.y = 0.0f;
    zdown.z = -1.0f;
    zdown.w = 0.0f;
    Math::Vector4f::Cross(&cross, &zdown, dir);
    Vector3::Normalized((Vector3 *)&zdown, (Vector3 *)&cross);
    volatile float dot = -dir->z;
    float ang = (float)acos((double)dot);
    q->FromAxisAngle(&zdown.x, ang);
    Vector3 *ny = Vector3::Normalized((Vector3 *)&zdown, (Vector3 *)q->GetYAxis((Vector3 *)&cross));
    __declspec(align(16)) Math::Vector4f yaxis;
    yaxis.x = ny->x;
    yaxis.y = ny->y;
    yaxis.z = ny->z;
    yaxis.w = 1.0f;
    Vector3 *nz = Vector3::Normalized((Vector3 *)&zdown, (Vector3 *)q->GetZAxis((Vector3 *)&cross));
    Math::Vector4f zaxis;
    zaxis.x = nz->x;
    zaxis.y = nz->y;
    zaxis.z = nz->z;
    zaxis.w = 1.0f;
    zdown.x = zaxis.x;
    zdown.y = zaxis.y;
    zdown.z = zaxis.z;
    zdown.w = zaxis.w;
    cross.x = zaxis.z;
    cross.y = zaxis.z;
    cross.z = zaxis.z;
    cross.w = 1.0f;
    *(__m128 *)&zdown = _mm_mul_ps(*(__m128 *)&zdown, *(__m128 *)&cross);
    cross.x = -0.0f;
    cross.y = -0.0f;
    cross.z = 1.0f;
    cross.w = 0.0f;
    __declspec(align(16)) struct
    {
        Math::Vector4f nrm, diff;
    } temps;
    Math::Vector4f &nrm = temps.nrm, &diff = temps.diff;
    Math::Vector4f *sub = Math::Vector4f::SubHomogeneous(&diff, &cross, &zdown);
    Math::Vector4f::NormalizedXYZ(&nrm.x, &sub->x);
    float d = Math::Vector4f::Dot4(yaxis, nrm);
    d = 1.0 < (0.0f > d ? 0.0f : d) ? 1.0f : (0.0f > d ? 0.0f : d);
    Quaternion *qa = (Quaternion *)&cross;
    float angle2 = (float)acos((double)d);
    volatile float angle3 = angle2;
    qa->FromAxisAngle(&zaxis.x, angle3);
    Quaternion *result = Quaternion::Multiply((Quaternion *)&diff, *qa, *q);
    q->x = result->x;
    q->y = result->y;
    q->z = result->z;
    q->w = result->w;
    return out;
}

// FUNCTION: 0x004CBFE0
const Math::VectorUA4f *__cdecl Math::VectorUA4f::Zero()
{
    static float s_zeroSource[4];
    static StaticVectorUA4f s_vector(s_zeroSource);
    return &s_vector;
}

// From src/Core/0x004CC020_Math_Vector4f_UnitW.cpp
// FUNCTION: 0x004CC020
const Math::VectorUA4f *__cdecl Math::VectorUA4f::UnitW()
{
    static const float s_components[4] = {0.0f, 0.0f, 0.0f, 1.0f};
    static StaticVectorUA4f s_vector(s_components);
    return &s_vector;
}

// From src/Core/0x004CC060_Math_Vector4f_Vector4f.cpp
// FUNCTION: 0x004CC060
Math::VectorUA4f::VectorUA4f(bool unitW)
{
    float *p;
    if (unitW)
    {
        p = (float *)UnitW();
    }
    else
    {
        p = (float *)Zero();
    }
    x = p[0];
    y = p[1];
    z = p[2];
    w = p[3];
}
