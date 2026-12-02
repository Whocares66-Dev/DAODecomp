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
