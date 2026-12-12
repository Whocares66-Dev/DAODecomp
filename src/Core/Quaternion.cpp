// Quaternion and vector operations, GOG 0x004CB340..0x004CC0A0.
#include "PCH/CorePCH.h"
#include "Math/VectorUA4f.h"
#include "Math/Vector4f.h"
#include "Math/Point4f.h"
#include "Quaternion.h"
#include <xmmintrin.h>
#include <math.h>
#include <string.h>
#include "Endian.h"
#include "Math/Vector3.h"
#include "Math/Vector3f.h"
#include <dao_x87.h>
#include "Math/Float4.h"
#include "Math/Math.h"

// FUNCTION: 0x004CB340
int __cdecl Math::VectorUA4f::Equals4(const float *a, const float *b)
{
    if (a[0] == b[0] && a[1] == b[1] && a[2] == b[2] && a[3] == b[3])
    {
        return 1;
    }
    return 0;
}

// FUNCTION: 0x004CB390
bool __cdecl Math::VectorUA4f::NotEquals4(const float *a, const float *b)
{
    return !static_cast<unsigned char>(Equals4(a, b));
}

// FUNCTION: 0x004CB3B0
float __cdecl Math::VectorUA4f::Dot4(float *a, float *b)
{
    return a[1] * b[1] + a[0] * b[0] + a[2] * b[2] + a[3] * b[3];
}

namespace Math
{
// FUNCTION: 0x004CB3E0
float __cdecl FastSin(float x)
{
    float a = x * x;
    float b = (float)(a * -2.3900000201138027e-08);
    b = (float)(b + 2.7526000394573202e-06);
    b = (b * a);
    b = (float)(b - 0.00019840900495182723);
    b = (b * a);
    b = (float)(b + 0.008333331905305386);
    b = (b * a);
    b = (float)(b - 0.1666666716337204);
    b = (a * b);
    b = (float)(b + 1.0);
    return x * b;
}

} // namespace Math

// FUNCTION: 0x004CB480
void __fastcall Endian::SwapVector4(void *value)
{
    SwapDWordArray(value, 4);
}

// FUNCTION: 0x004CB490
float __cdecl Math::ReciprocalNR(float x)
{
    float r;
    _mm_store_ss(&r, _mm_rcp_ss(_mm_load_ss(&x)));
    r = (float)((2.0 - r * x) * r);
    return r;
}

// This divide writes xyz only. In the aligned form (e.g. 0x006A30F4)
// the caller consumes the result with a single movaps.
template <class V> static inline V *FromHomogeneousXYZ(V *out, const Math::Vector4f *v)
{
    float inv = v->w != 0.0f ? 1.0f / v->w : 1.0f;
    out->x = inv * v->x;
    out->y = v->y * inv;
    out->z = inv * v->z;
    return out;
}

// FUNCTION: 0x004CB4D0
Vector3 *Vector3::FromHomogeneous(const Math::Vector4f *v)
{
    return FromHomogeneousXYZ(this, v);
}

Math::Vector4f *Math::Vector4f::FromHomogeneous(const Math::Vector4f *v)
{
    return FromHomogeneousXYZ(this, v);
}

// FUNCTION: 0x004CB510
Math::Vector4f *__cdecl Math::Vector4f::Cross(Vector4f *out, const Vector4f *a, const Vector4f *b)
{
    Math::Vector4f la(*a);
    Math::Vector4f lb(*b);
    la.NormalizeW();
    lb.NormalizeW();
    Math::Vector4f t = Math::FromHomogeneous(lb);
    Math::Vector4f u = Math::FromHomogeneous(la);
    out->x = t.z * u.y - t.y * u.z;
    out->y = t.x * u.z - t.z * u.x;
    out->z = t.y * u.x - t.x * u.y;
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

// FUNCTION: 0x004CB6D0
template <class V> V *Quaternion::RotateVector(V *out, const Quaternion *q, const V *v)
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
    memcpy(out, &r, sizeof(r));
    return out;
}

template Vector3 *Quaternion::RotateVector(Vector3 *, const Quaternion *, const Vector3 *);
template Vector3f *Quaternion::RotateVector(Vector3f *, const Quaternion *, const Vector3f *);
template Math::Vector4f *Quaternion::RotateVector(Math::Vector4f *, const Quaternion *, const Math::Vector4f *);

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
    memcpy(out, &r, sizeof(r));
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
    t = (t * s);
    t = (float)(t + 0.042909614741802216);
    t = (t * s);
    t = (float)(t - 0.07528963685035706);
    t = (t * s);
    t = (float)(t + 0.10656263679265976);
    t = (t * s);
    t = (float)(t - 0.14208899438381195);
    t = (t * s);
    t = (float)(t + 0.19993551075458527);
    t = (t * s);
    t = (float)(t - 0.33333146572113037);
    t = (t * s);
    t = (float)(t + 1.0);
    t = (r * t);
    return (t + off);
}

} // namespace Math

static inline float RotationDot(const Quaternion &a, const Quaternion &b)
{
    const double ax = a.x;
    const double bw = b.w;
    return ax * b.x + a.y * b.y + a.z * b.z + a.w * bw;
}

static inline void BlendRotations(Quaternion *out, const Quaternion *a, const Quaternion *b, float fromWeight,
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
    float absDot = fabs(dot);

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

// FUNCTION: 0x004CBC10
Quaternion *__cdecl Quaternion::Slerp(Quaternion *out, const Quaternion *a, const Quaternion *b, float t)
{
    *out = Quaternion(0.0f, 0.0f, 0.0f, 1.0f);
    SlerpImpl(out, a, b, t);
    return out;
}

// FUNCTION: 0x004CBC40
Quaternion *Quaternion::FromAxisAngle(const float *axis, float angle)
{
    float s;
    DAO_SinCos(angle * 0.5, &s, &angle);
    w = angle;
    x = axis[0] * s;
    y = axis[1] * s;
    z = axis[2] * s;
    return this;
}

// FUNCTION: 0x004CBCB0
Quaternion *Quaternion::Conjugate(Quaternion *__restrict out)
{
    out->x = -x;
    out->y = -y;
    out->z = -z;
    out->w = w;
    return out;
}

// FUNCTION: 0x004CBCE0
template <class V> V *Quaternion::GetXAxis(V *out) const
{
    out->x = 1.0 - (y * y + z * z) * 2.0;
    out->y = (w * z + y * x) * 2.0;
    out->z = (x * z - y * w) * 2.0;
    return out;
}

template Vector3 *Quaternion::GetXAxis(Vector3 *) const;
template Math::Vector4f *Quaternion::GetXAxis(Math::Vector4f *) const;
template AxisVector3 *Quaternion::GetXAxis(AxisVector3 *) const;

// FUNCTION: 0x004CBD30
template <class V> V *Quaternion::GetYAxis(V *out) const
{
    out->x = (x * y - w * z) * 2.0;
    out->y = 1.0 - (x * x + z * z) * 2.0;
    out->z = (z * y + x * w) * 2.0;
    return out;
}

template Vector3 *Quaternion::GetYAxis(Vector3 *) const;
template Math::Vector4f *Quaternion::GetYAxis(Math::Vector4f *) const;
template AxisVector3 *Quaternion::GetYAxis(AxisVector3 *) const;

// FUNCTION: 0x004CBD80
template <class V> V *Quaternion::GetZAxis(V *out) const
{
    out->x = (w * y + z * x) * 2.0;
    out->y = (z * y - x * w) * 2.0;
    out->z = 1.0 - (x * x + y * y) * 2.0;
    return out;
}

template Vector3 *Quaternion::GetZAxis(Vector3 *) const;
template Math::Vector4f *Quaternion::GetZAxis(Math::Vector4f *) const;

// FUNCTION: 0x004CBDD0
Quaternion *__cdecl Quaternion::FromDirectionZUp(Quaternion *out, const Math::Vector4f *dir)
{
    Math::Vector4f yAxis, zAxis;
    Math::Vector4f projectedUp;
    {
        Math::Vector4f axis;
        Math::Vector4f down(0.0f, 0.0f, -1.0f, 0.0f);
        Math::Vector4f::Cross(&axis, &down, dir);
        Vector3::Normalized(&down, &axis);
        // The float references preserve the single-precision rounding at each acosf boundary.
        const float &dot = -dir->z;
        out->FromAxisAngle(&down.x, acosf(dot));

        Math::Vector4f *y = Vector3::Normalized(&down, out->GetYAxis(&axis));
        yAxis.x = y->x;
        yAxis.y = y->y;
        yAxis.z = y->z;
        yAxis.w = 1.0f;
        Math::Vector4f *z = Vector3::Normalized(&down, out->GetZAxis(&axis));
        zAxis.x = z->x;
        zAxis.y = z->y;
        zAxis.z = z->z;
        zAxis.w = 1.0f;
    }

    float alignment;
    {
        Math::Vector4f projection(zAxis);
        {
            Math::Vector4f scale(zAxis.z, zAxis.z, zAxis.z, 1.0f);
            projection.v = _mm_mul_ps(projection.v, scale.v);
        }
        Math::Vector4f up(-0.0f, -0.0f, 1.0f, 0.0f);
        Math::Vector4f difference;
        Math::Vector4f *sub = Math::Vector4f::SubHomogeneous(&difference, &up, &projection);
        Math::Vector4f::NormalizedXYZ(&projectedUp.x, &sub->x);
        alignment = Math::Vector4f::Dot4(yAxis, projectedUp);
        alignment = 1.0 < (0.0f > alignment ? 0.0f : alignment) ? 1.0f : (0.0f > alignment ? 0.0f : alignment);
    }
    {
        Quaternion correction;
        const float &angle = acosf(alignment);
        correction.FromAxisAngle(&zAxis.x, angle);
        Quaternion product;
        *out = *Quaternion::Multiply(&product, correction, *out);
    }
    return out;
}

// FUNCTION: 0x004CBFE0
const Quaternion *__cdecl Quaternion::Zero()
{
    static float s_zeroSource[4];
    static Quaternion s_vector(s_zeroSource);
    return &s_vector;
}

// FUNCTION: 0x004CC020
const Quaternion *__cdecl Quaternion::UnitW()
{
    static float s_components[4] = {0.0f, 0.0f, 0.0f, 1.0f};
    static Quaternion s_vector(s_components);
    return &s_vector;
}

// FUNCTION: 0x004CC060
Quaternion::Quaternion(bool unitW)
{
    *this = unitW ? *UnitW() : *Zero();
}
