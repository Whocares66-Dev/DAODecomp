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

namespace Math
{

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

// From src/Core/0x004EDF80_Quaternion_FromTo.cpp
// FUNCTION: 0x004EDF80
Quaternion Quaternion::FromTo(const Vector3 *from, const Vector3 *to)
{
    static __declspec(align(16)) Vector3 s_cross(0.0f, 0.0f, 0.0f);
    static __declspec(align(16)) Vector3 s_from(0.0f, 0.0f, 0.0f);
    static __declspec(align(16)) Vector3 s_to(0.0f, 0.0f, 0.0f);
    __declspec(align(16)) Vector3 normalized;
    *(__m128 *)&s_from = *(__m128 *)Vector3::NormalizedOrXAxis(&normalized, from);
    *(__m128 *)&s_to = *(__m128 *)Vector3::NormalizedOrXAxis(&normalized, to);

    const float fromX = s_from.x;
    const float toX = s_to.x;
    const float fromZ = s_from.z;
    float dot = (fromX * toX + s_from.y * s_to.y) + fromZ * s_to.z;
    const double epsilon = 1.0e-6f;
    if (dot + epsilon < -1.0 || !(dot - epsilon <= -1.0))
    {
        float twiceOnePlusDot = (dot + 1.0) * 2.0;
        QuatCrossVec cross;
        float &estimate = normalized.x;
        _mm_store_ss(&estimate, _mm_rsqrt_ss(_mm_load_ss(&twiceOnePlusDot)));
        float scale = (3.0 - estimate * estimate * twiceOnePlusDot) * 0.5 * estimate;

        cross.x = s_to.z * s_from.y - s_to.y * fromZ;
        cross.y = fromZ * toX - fromX * s_to.z;
        cross.z = s_to.y * fromX - s_from.y * toX;
        *(__m128 *)&s_cross = *(__m128 *)&cross;

        float &reciprocal = normalized.x;
        _mm_store_ss(&reciprocal, _mm_rcp_ss(_mm_load_ss(&scale)));
        QuatCrossVec &result = cross;
        result.x = scale * s_cross.x;
        result.y = scale * s_cross.y;
        result.z = scale * s_cross.z;
        reciprocal = reciprocal * (2.0 - reciprocal * scale);
        result.w = reciprocal * 0.5;
        return Quaternion(result.x, result.y, result.z, result.w);
    }

    if ((char)Vector3::Equals(from, Vector3::UnitY()))
        return Quaternion(0.0f, 0.0f, 1.0f, 0.0f);
    return Quaternion(0.0f, 1.0f, 0.0f, 0.0f);
}

// From src/Core/0x004EE200_Quaternion_FromYawPitchRoll.cpp
// FUNCTION: 0x004EE200
Quaternion Quaternion::FromYawPitchRoll(float yaw, float pitch, float roll)
{
    roll = roll * 0.017453279346227646;
    yaw = yaw * 0.017453279346227646;
    pitch = pitch * 0.017453279346227646;
    const float *ay = (const float *)Vector3::UnitY();
    const float *ax = (const float *)Vector3::UnitX();
    const float *az = (const float *)(Vector3 *)&Vector3f::UnitZ();
    Quaternion qY;
    Quaternion qX;
    Quaternion qZ;
    Quaternion zx;
    Quaternion result;
    Quaternion::Multiply(&result, *Quaternion::Multiply(&zx, *qZ.FromAxisAngle(az, yaw), *qX.FromAxisAngle(ax, pitch)),
                         *qY.FromAxisAngle(ay, roll));
    return result;
}

// From src/Core/0x004EE310_Quaternion_Yaw.cpp
// FUNCTION: 0x004EE310
float Quaternion::Yaw(Quaternion *q)
{
    float t = (float)((q->x * q->y - q->w * q->z) * -2.0);
    float a = (float)(1.0 - (q->x * q->x + q->z * q->z) * 2.0);
    double r = atan2((double)t, (double)a);
    return (float)((float)r * 57.29582595825195);
}

// From src/Core/0x004EE370_Quaternion_Pitch.cpp
// FUNCTION: 0x004EE370
float Quaternion::Pitch(Quaternion *q)
{
    static __declspec(align(16)) float s_yAxis[4];
    static unsigned s_guard;
    if ((s_guard & 1) == 0)
    {
        s_guard = s_guard | 1;
        s_yAxis[0] = 0.0f;
        s_yAxis[1] = 0.0f;
        s_yAxis[2] = 0.0f;
    }
    __declspec(align(16)) Quaternion axis;
    float *p = (float *)q->GetYAxis((Vector3 *)&axis);
    *(__m128 *)s_yAxis = *(__m128 *)p;
    float y = s_yAxis[1];
    float x = s_yAxis[0];
    double z = s_yAxis[2];
    float yy = y * y;
    float xx = x * x;
    float s = yy + xx;
    float len = (float)sqrt((double)s);
    double r = atan2(z, (double)len);
    return (float)((float)r * 57.29582595825195);
}

// From src/Core/0x004EE420_Quaternion_Roll.cpp
// FUNCTION: 0x004EE420
float Quaternion::Roll(Quaternion q)
{
    {
        Quaternion product;
        q = *Multiply(&product,
                      *Quaternion().FromAxisAngle((float *)(Vector3 *)&Vector3f::UnitZ(),
                                                  (float)(-Yaw(&q) * 0.017453279346227646)),
                      q);
    }
    {
        Quaternion product;
        q = *Multiply(
            &product,
            *Quaternion().FromAxisAngle((float *)Vector3::UnitX(), (float)(-Pitch(&q) * 0.017453279346227646)), q);
    }
    float r = (float)atan2((double)-q.GetXAxis().z, (double)q.GetXAxis().x);
    return (float)(r * 57.29582595825195);
}

// From src/Core/0x0052E6D0_Quaternion_FromYawPitchRoll.cpp
// FUNCTION: 0x0052E6D0
Quaternion *Quaternion::FromYawPitchRoll(Quaternion *__restrict out, float x, float y, float z)
{
    static unsigned s_guard2;
    static float s_axisX2[3];
    static float s_axisY2[3];
    static float s_axisZ2[3];
    if ((s_guard2 & 1) == 0)
    {
        s_axisX2[0] = 1.0f;
        s_guard2 |= 1;
        s_axisX2[1] = 0.0f;
        s_axisX2[2] = 0.0f;
    }
    if ((s_guard2 & 2) == 0)
    {
        s_axisY2[0] = 0.0f;
        s_axisY2[2] = 0.0f;
        s_guard2 |= 2;
        s_axisY2[1] = 1.0f;
    }
    if ((s_guard2 & 4) == 0)
    {
        s_axisZ2[0] = 0.0f;
        s_axisZ2[1] = 0.0f;
        s_guard2 |= 4;
        s_axisZ2[2] = 1.0f;
    }
    out->FromAxisAngle(s_axisX2, x);
    Quaternion qY;
    qY.FromAxisAngle(s_axisY2, y);
    Quaternion qZ;
    qZ.FromAxisAngle(s_axisZ2, z);
    Quaternion *result = out;
    Quaternion product;
    *result = *Quaternion::Multiply(&product, *result, qY);
    *result = *Quaternion::Multiply(&product, *result, qZ);
    return result;
}

// From src/Core/0x0057BB50_Quaternion_RotateTwoVectors.cpp
// FUNCTION: 0x0057BB50
void Quaternion::RotateTwoVectors(const Vector3 &in0, const Vector3 &in1, Vector3 &out0, Vector3 &out1)
{
    float xx = x * x;
    float yy = y * y;
    float zz = z * z;
    float yx = y * x;
    float zx = z * x;
    float wx = w * x;
    float zy = z * y;
    float wy = w * y;
    float zw = z * w;
    __declspec(align(16)) Vector3 a, b;
    __declspec(align(16)) Vector3 r0(1.0 - (yy + zz) * 2.0, (yx - zw) * 2.0, (wy + zx) * 2.0);
    __declspec(align(16)) Vector3 r1;
    r1.SetX((zw + yx) * 2.0);
    r1.y = 1.0 - (xx + zz) * 2.0;
    r1.z = (zy - wx) * 2.0;
    __declspec(align(16)) Vector3 r2((zx - wy) * 2.0, (wx + zy) * 2.0, 1.0 - (yy + xx) * 2.0);

    a.x = in0.x;
    a.SetYZ(in0.y, in0.z);
    b.x = in1.x;
    b.SetYZ(in1.y, in1.z);

    out0.x = r0.y * a.y + r0.x * a.x + r0.z * a.z;
    const double yProduct0 = static_cast<double>(a.y) * r1.y;
    out0.y = yProduct0 + r1.x * a.x + r1.z * a.z;
    out0.z = r2.y * a.y + r2.x * a.x + r2.z * a.z;
    out1.x = r0.y * b.y + r0.x * b.x + r0.z * b.z;
    const double yProduct1 = static_cast<double>(b.y) * r1.y;
    out1.y = yProduct1 + r1.x * b.x + r1.z * b.z;
    out1.z = r2.y * b.y + r2.x * b.x + r2.z * b.z;
}

// From src/Core/0x0068CB00_Quaternion_Normalize.cpp
// FUNCTION: 0x0068CB00
void Quaternion::Normalize()
{
    float *p = &x;
    float fVar1 = 0.0f;
    for (int i = 0; i < 4; ++i)
    {
        fVar1 += p[i] * p[i];
    }
    if (fVar1 < 1e-06f)
    {
        x = 0.0f;
        y = 0.0f;
        z = 0.0f;
        w = 1.0f;
        return;
    }
    float inv;
    _mm_store_ss(&inv, _mm_rsqrt_ss(_mm_load_ss(&fVar1)));
    float scale = (float)((3.0 - inv * inv * fVar1) * 0.5 * inv);
    x *= scale;
    y = y * scale;
    z = z * scale;
    w = scale * w;
}

// From src/Core/0x00A38B80_Quaternion_Negate.cpp
// FUNCTION: 0x00A38B80
Quaternion Quaternion::Negate()
{
    Quaternion q;
    q.x = -x;
    q.y = -y;
    q.z = -z;
    q.w = -w;
    return q;
}
