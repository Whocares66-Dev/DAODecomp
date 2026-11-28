#include "Animation/KeyTrack.h"
#include "Animation/BlendNode.h"
#include "OutTrack.h"
#include "Animation/ModelAnimationNode.h"
#include "Math/Float4.h"
#include "Math/VectorUA4f.h"
#include "Math/PointUA4f.h"
#include "Quaternion.h"
#include <stdlib.h>

typedef Animation::Animation AnimationController;

void __cdecl FUN_00AD8980(void);

namespace
{
__forceinline void ScaleXYZ(Math::Vector4f &result, const Math::Vector4f &value, float scalar)
{
    result.x = value.x * scalar;
    result.y = value.y * scalar;
    result.z = value.z * scalar;
}

struct SampleWork
{
    Math::Float4 b;
    Math::Float4 a;
    Math::Float4 tmp;
};

__forceinline void CopyRotation(Math::Float4 &dest, const float *src)
{
    dest.x = src[0];
    dest.y = src[1];
    dest.z = src[2];
    dest.w = src[3];
}

__forceinline void CopyRotation(float *dest, const float *src)
{
    dest[0] = src[0];
    dest[1] = src[1];
    dest[2] = src[2];
    dest[3] = src[3];
}

__forceinline void CopyRotation(float *dest, const Math::Float4 &src)
{
    dest[0] = src.x;
    dest[1] = src.y;
    dest[2] = src.z;
    dest[3] = src.w;
}

} // namespace

// FUNCTION: 0x00810E30
void AnimationController::AccumulateWeightedFloat(float *accum, float *value, float *totalWeight, float weight)
{
    *accum = *accum * *totalWeight;
    float sum = weight + *totalWeight;
    *totalWeight = sum;
    *accum = (*accum + *value * weight) / sum;
}

// FUNCTION: 0x00810E70
void AnimationController::AddScaledFloat(float *dest, float *src, float scale)
{
    *dest = *src * scale + *dest;
}

// FUNCTION: 0x00810E90
float *AnimationController::GetNeutralFloat()
{
    static float s_value;
    return &s_value;
}

// FUNCTION: 0x00810F40
void AnimationController::AccumulateWeightedVector4(void *accum, void *sample, float *totalWeight, float weight)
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
void AnimationController::AddScaledVector4(void *dest, void *vec, float scale)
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
void AnimationController::AccumulateWeightedVector3(void *accum, void *sample, float *totalWeight, float weight)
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
void *AnimationController::AccumulateWeightedRotation(void *accum, void *quat, float *totalWeight, float weight)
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
void AnimationController::ComposeAdditiveRotation(void *dest, void *quat, float weight)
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
float *AnimationController::GetNeutralVector3()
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
float *AnimationController::GetNeutralVector4()
{
    static Math::PointUA4f s_zero(0.0f, 0.0f, 0.0f, 0.0f);
    return (float *)&s_zero;
}

// FUNCTION: 0x008112E0
float *AnimationController::GetNeutralRotation()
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

// From src/Animation/0x00811330_Animation_SampleFloatTrack.cpp
// FUNCTION: 0x00811330
float AnimationController::SampleFloatTrack(unsigned int time, unsigned short *cache, void *entry)
{
    float local;
    reinterpret_cast<AnimationController::KeyTrack *>(this)->FindKeyPair((unsigned int *)&time, &local, (float *)&cache,
                                                                         time, cache);
    float x = *(float *)&cache;
    float t = *(float *)&time;
    return (1.0f - x) * t + local * x;
}

// From src/Animation/0x00811A60_Animation_SampleVector3Track.cpp
// FUNCTION: 0x00811A60
void *AnimationController::SampleVector3Track(void *out, unsigned int time, unsigned short *cache, void *entry)
{
    Math::Vector4f key0;
    Math::Vector4f key1;
    float blend;
    AnimationController::KeyTrack *track = (AnimationController::KeyTrack *)this;
    track->FindKeyPair(&key0, &key1, &blend, (unsigned short)time, cache);
    float *o = (float *)out;
    const float *e = (const float *)entry;
    o[0] = key0.x;
    o[1] = key0.y;
    o[2] = key0.z;
    Math::Vector4f t1;
    Math::Vector4f t2;
    t1.x = blend * key1.x;
    t1.y = blend * key1.y;
    t1.z = blend * key1.z;
    float nb = 1.0f - blend;
    t2.x = nb * key0.x;
    t2.y = nb * key0.y;
    t2.z = nb * key0.z;
    *(__m128 *)out = _mm_add_ps(t2.v, t1.v);
    double oldx = o[0];
    o[0] = e[0];
    o[0] *= oldx;
    o[1] = e[1] * o[1];
    o[2] = e[2] * o[2];
    return out;
}

// From src/Animation/0x00811B20_Animation_SampleVector4Track.cpp
// FUNCTION: 0x00811B20
void *AnimationController::SampleVector4Track(void *out, unsigned int time, unsigned short *cache, void *entry)
{
    Math::Float4 key0;
    Math::Float4 key1;
    SampleWork w;
    // The x86 Scaled implementation returns its output pointer in EAX.
    typedef Math::Vector4f *(Math::Vector4f::*ScaleVector)(Math::Vector4f *, float) const;
    const ScaleVector scaled = reinterpret_cast<ScaleVector>(&Math::Vector4f::Scaled);
    reinterpret_cast<AnimationController::KeyTrack *>(this)->FindKeyPair((unsigned int *)&key0, (float *)&key1,
                                                                         (float *)&cache, time, cache);
    w.a.x = key0.x;
    w.a.y = key0.y;
    w.a.z = key0.z;
    w.a.w = key0.w;
    w.b.x = key1.x;
    w.b.y = key1.y;
    w.b.z = key1.z;
    w.b.w = key1.w;
    void *other = (reinterpret_cast<Math::Vector4f *>(&w.b)->*scaled)(reinterpret_cast<Math::Vector4f *>(&w.tmp),
                                                                      *(float *)&cache);
    reinterpret_cast<Math::VectorUA4f *>((reinterpret_cast<Math::Vector4f *>(&w.a)->*scaled)(
                                             reinterpret_cast<Math::Vector4f *>(&w.b), 1.0f - *(float *)&cache))
        ->Add(out, other);
    return out;
}

// FUNCTION: 0x00544700
void AnimationController::BlendTreeRotation(void *output, void *entries, unsigned int count, void *tracks,
                                            unsigned int base)
{
    Math::Float4 sample;
    Math::Float4 accum;
    float total;
    Math::Float4 &out = *static_cast<Math::Float4 *>(output);
    CopyRotation(out, neutral);
    accum.x = 0.0f;
    accum.y = 0.0f;
    accum.z = 0.0f;
    accum.w = 1.0f;
    sample.x = 0.0f;
    sample.y = 0.0f;
    sample.z = 0.0f;
    sample.w = 1.0f;
    *static_cast<volatile float *>(&total) = 0.0f;
    ::Animation::BlendNode *nodes = static_cast< ::Animation::BlendNode *>(entries);
    {
        ::Animation::BlendNode *node = nodes;
        for (unsigned int i = 0; i < count; ++i)
        {
            if (node->childCount == 0)
            {
                OutTrack *track = &static_cast<OutTrack *>(tracks)[node->track + base];
                if (track->keys != 0)
                {
                    Math::Float4 buffer;
                    const Math::Float4 *rotation = static_cast<const Math::Float4 *>(
                        track->keys->SampleRotation(&buffer, node->time, &track->cache, node->sample));
                    CopyRotation(node->rotation, *rotation);
                }
                else
                {
                    CopyRotation(node->rotation, neutral);
                }
            }
            else
            {
                ::Animation::BlendNode *first = &nodes[node->firstChild];
                CopyRotation(accum, first->rotation);
                total = first->weight;
                unsigned int j = 1;
                if (1 < static_cast<unsigned int>(node->childCount))
                {
                    do
                    {
                        CopyRotation(sample, nodes[node->firstChild + j].rotation);
                        AccumulateWeightedRotation(&accum, &sample, &total, nodes[node->firstChild + j].weight);
                        ++j;
                    } while (j < static_cast<unsigned int>(node->childCount));
                }
                CopyRotation(node->rotation, accum);
            }
            ++node;
        }
    }
    if (count > 0)
        CopyRotation(out, nodes[count - 1].rotation);
}
