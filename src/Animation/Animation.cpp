#include "Animation/KeyTrack.h"
#include "Math/Float4.h"
#include "Math/VectorUA4f.h"
#include "Math/PointUA4f.h"
#include "Quaternion.h"
#include <stdlib.h>

void __cdecl FUN_00AD8980(void);

namespace
{
__forceinline void ScaleXYZ(Math::Vector4f &result, const Math::Vector4f &value, float scalar)
{
    result.x = value.x * scalar;
    result.y = value.y * scalar;
    result.z = value.z * scalar;
}

} // namespace

// FUNCTION: 0x00544270
bool Animation::AnyTrackHasKey(void *base, unsigned int count, int stride, int start)
{
    bool result = false;
    unsigned int i = 0;
    if (0 < count)
    {
        int step = stride * 8;
        char *p = (char *)base + start * 8;
        do
        {
            if (*(int *)p != 0)
            {
                result = true;
                break;
            }
            ++i;
            p += step;
        } while (i < count);
    }
    return result;
}

// FUNCTION: 0x00545020
void Animation::UpdateRotationController(void *p1, unsigned int p2, void *p3, unsigned int p4, void *p5,
                                         unsigned int p6, void *p7, unsigned int p8, int p9, int p10, unsigned int p11)
{
    Math::Float4 a;
    Math::Float4 b;
    if (AnyTrackHasKey(p7, p8, p9, p11) == 1)
    {
        float *n = GetNeutralRotation();
        a.x = n[0];
        a.y = n[1];
        a.z = n[2];
        a.w = n[3];
        n = GetNeutralRotation();
        b.x = n[0];
        b.y = n[1];
        b.z = n[2];
        b.w = n[3];
        float w = BlendRotations(&a, p3, p4, p7, p11);
        if (w < 1.0f)
        {
            BlendTreeRotation(&b, p1, p2, p7, p11);
            if (w > 0.0f)
            {
                float weight = w;
                float total = 1.0f - w;
                AccumulateWeightedRotation(&b, &a, &total, weight);
            }
        }
        else
        {
            b.x = a.x;
            b.y = a.y;
            b.z = a.z;
            b.w = a.w;
        }
        ApplyAdditiveRotation(&b, p5, p6, p7, p11);
        Math::Float4 *o = static_cast<Math::Float4 *>(output);
        o->x = b.x;
        o->y = b.y;
        o->z = b.z;
        o->w = b.w;
    }
}

// FUNCTION: 0x00545170
void Animation::UpdateVector4Controller(void *p1, unsigned int p2, void *p3, unsigned int p4, void *p5, unsigned int p6,
                                        void *p7, unsigned int p8, int p9, int p10, unsigned int p11)
{
    unsigned int b[4];
    unsigned int a[4];
    if (AnyTrackHasKey(p7, p8, p9, p11) == 1)
    {
        unsigned int *n = reinterpret_cast<unsigned int *>(GetNeutralVector4());
        a[0] = n[0];
        a[1] = n[1];
        a[2] = n[2];
        a[3] = n[3];
        n = reinterpret_cast<unsigned int *>(GetNeutralVector4());
        b[0] = n[0];
        b[1] = n[1];
        b[2] = n[2];
        b[3] = n[3];
        float w = AccumulateOverrideVector4(&a, p3, p4, p7, p11);
        if (w < 1.0f)
        {
            BlendTreeVector4(&b, p1, p2, p7, p11);
            if (w > 0.0f)
            {
                float weight = w;
                float total = 1.0f - w;
                AccumulateWeightedVector4(&b, &a, &total, weight);
            }
        }
        else
        {
            b[0] = a[0];
            b[1] = a[1];
            b[2] = a[2];
            b[3] = a[3];
        }
        ApplyAdditiveVector4(&b, p5, p6, p7, p11);
        unsigned int *o = static_cast<unsigned int *>(output);
        o[0] = b[0];
        o[1] = b[1];
        o[2] = b[2];
        o[3] = b[3];
    }
}

// FUNCTION: 0x00810E30
void Animation::AccumulateWeightedFloat(float *accum, float *value, float *totalWeight, float weight)
{
    *accum = *accum * *totalWeight;
    float sum = weight + *totalWeight;
    *totalWeight = sum;
    *accum = (*accum + *value * weight) / sum;
}

// FUNCTION: 0x00810E70
void Animation::AddScaledFloat(float *dest, float *src, float scale)
{
    *dest = *src * scale + *dest;
}

// FUNCTION: 0x00810E90
float *Animation::GetNeutralFloat()
{
    static float s_value;
    return &s_value;
}

// FUNCTION: 0x00810F40
void Animation::AccumulateWeightedVector4(void *accum, void *sample, float *totalWeight, float weight)
{
    Math::Float4 a;
    Math::Float4 b;
    Math::Float4 c;
    float *tw = totalWeight;
    // The x86 Scaled implementation returns its output pointer in EAX.
    typedef Math::Vector4f *(Math::Vector4f::*ScaleVector)(Math::Vector4f *, float) const;
    const ScaleVector scaled = reinterpret_cast<ScaleVector>(&Math::Vector4f::Scaled);
    const Math::Vector4f *r =
        (static_cast<Math::Vector4f *>(accum)->*scaled)(reinterpret_cast<Math::Vector4f *>(&a), *tw);
    memcpy(accum, r, sizeof(Math::Float4));
    float divisor = weight + *tw;
    *tw = divisor;
    void *d = ((Math::Vector4f *)Math::Vector4f::Scaled_cdecl(reinterpret_cast<Math::Vector4f *>(&b), weight,
                                                              static_cast<Math::Vector4f *>(sample)))
                  ->DividedByScalar(reinterpret_cast<Math::Vector4f *>(&a), divisor);
    void *t = ((Math::VectorUA4f *)accum)->Add(&c, d);
    memcpy(accum, t, sizeof(Math::Float4));
}

// FUNCTION: 0x00810FE0
void Animation::AddScaledVector4(void *dest, void *vec, float scale)
{
    int local_20[4];
    int local_10[4];
    void *other = Math::Vector4f::Scaled_cdecl(reinterpret_cast<Math::Vector4f *>(local_20), scale,
                                               static_cast<Math::Vector4f *>(vec));
    int *puVar1 = (int *)((Math::VectorUA4f *)dest)->Add(local_10, other);
    int *d = (int *)dest;
    d[0] = puVar1[0];
    d[1] = puVar1[1];
    d[2] = puVar1[2];
    d[3] = puVar1[3];
}

// FUNCTION: 0x00811030
void Animation::AccumulateWeightedVector3(void *accum, void *sample, float *totalWeight, float weight)
{
    Math::Vector4f *a = (Math::Vector4f *)accum;
    float *pw = totalWeight;
    Math::Vector4f *s = (Math::Vector4f *)sample;
    float tw = *pw;
    Math::Vector4f t;
    t.x = a->x * tw;
    t.y = a->y * tw;
    t.z = a->z * tw;
    *(__m128 *)a = *(__m128 *)&t;
    float sum = *pw + weight;
    *pw = sum;
    Math::Vector4f t2;
    ScaleXYZ(t2, *s, weight);
    __m128 acc = _mm_add_ps(*(__m128 *)a, *(__m128 *)&t2);
    Math::Vector4f t3;
    *(__m128 *)&t3 = acc;
    float r = 1.0f / sum;
    Math::Vector4f u;
    ScaleXYZ(u, t3, r);
    *(__m128 *)a = *(__m128 *)&u;
}

// FUNCTION: 0x00811130
void *Animation::AccumulateWeightedRotation(void *accum, void *quat, float *totalWeight, float weight)
{
    float sum = weight + *totalWeight;
    *totalWeight = sum;
    Math::Float4 buf;
    float d;
    *(volatile float *)&d = sum;
    _mm_store_ss(&buf.x, _mm_rcp_ss(_mm_load_ss((float *)&d)));
    buf.x = (float)((2.0 - d * buf.x) * buf.x);
    float y = (float)(buf.x * (2.0 - buf.x * d));
    float t = weight * y;
    Math::Float4 *s =
        (Math::Float4 *)Quaternion::Slerp(reinterpret_cast<Quaternion *>(&buf), static_cast<const Quaternion *>(accum),
                                          static_cast<const Quaternion *>(quat), t);
    ((float *)accum)[0] = s->x;
    ((float *)accum)[1] = s->y;
    ((float *)accum)[2] = s->z;
    ((float *)accum)[3] = s->w;
    return s;
}

// FUNCTION: 0x008111E0
void Animation::ComposeAdditiveRotation(void *dest, void *quat, float weight)
{
    float local_20[4];
    float local_10[4];
    local_20[0] = 0.0f;
    local_20[1] = 0.0f;
    local_20[2] = 0.0f;
    local_20[3] = 1.0f;
    float *p = (float *)Quaternion::Slerp(reinterpret_cast<Quaternion *>(local_10),
                                          reinterpret_cast<const Quaternion *>(local_20),
                                          static_cast<const Quaternion *>(quat), weight);
    local_20[0] = p[0];
    local_20[1] = p[1];
    local_20[2] = p[2];
    local_20[3] = p[3];
    float *r = (float *)Quaternion::Multiply(reinterpret_cast<Quaternion *>(local_10),
                                             *reinterpret_cast<const Quaternion *>(local_20),
                                             *static_cast<const Quaternion *>(dest));
    float *d = (float *)dest;
    d[0] = r[0];
    d[1] = r[1];
    d[2] = r[2];
    d[3] = r[3];
}

// FUNCTION: 0x00811270
float *Animation::GetNeutralVector3()
{
    static float s_zero[3];
    static unsigned int s_guard;
    if ((s_guard & 1) == 0)
    {
        s_guard = s_guard | 1;
        s_zero[0] = 0.0f;
        s_zero[1] = 0.0f;
        s_zero[2] = 0.0f;
    }
    return s_zero;
}

// FUNCTION: 0x008112A0
float *Animation::GetNeutralVector4()
{
    static Math::PointUA4f s_zero(0.0f, 0.0f, 0.0f, 0.0f);
    return (float *)&s_zero;
}

// FUNCTION: 0x008112E0
float *Animation::GetNeutralRotation()
{
    static unsigned int s_guard;
    static float s_identity[4];
    if ((s_guard & 1) == 0)
    {
        s_guard = s_guard | 1;
        s_identity[0] = 0.0f;
        s_identity[1] = 0.0f;
        s_identity[2] = 0.0f;
        s_identity[3] = 1.0f;
        atexit(FUN_00AD8980);
    }
    return s_identity;
}
