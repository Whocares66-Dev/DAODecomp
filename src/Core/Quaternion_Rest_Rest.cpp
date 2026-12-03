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
