// The original translation unit of the object 0x00810E30..0x00811BD0 (tools/tu_map.py), functions in exe order
// (tools/tu_restore.py).

#include "PCH/AnimationPCH.h"
#define MIN(a, b) ((a) < (b) ? (a) : (b))
#define MAX(a, b) ((a) > (b) ? (a) : (b))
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

__forceinline Math::Vector4f *AsVec4(Math::Float4 *v)
{
    return reinterpret_cast<Math::Vector4f *>(v);
}

__forceinline Math::Vector4f *ScaleFloat4(const Math::Vector4f *v, Math::Float4 *out, const float &s)
{
    typedef Math::Vector4f *(Math::Vector4f::*ScaleVector)(Math::Vector4f *, float) const;
    const ScaleVector scaled = reinterpret_cast<ScaleVector>(&Math::Vector4f::Scaled);
    return (v->*scaled)(AsVec4(out), s);
}

} // namespace

#include "Math/Vector4f.h"
#include <xmmintrin.h>
#include <math.h>
#include "CRules.h"
#include "ECBase/ECDynArray.h"
#include "ECBase/ECString.h"
#include "Graphics/IRenderableNode.h"
#include <vector>
#include <algorithm>

extern float g_lookDistanceLimitsSquared[4];

namespace
{
__forceinline float InverseRoot(float value)
{
    float result;
    _mm_store_ss(&result, _mm_rsqrt_ss(_mm_load_ss(&value)));
    return result;
}

} // namespace

namespace Animation
{
extern const int g_rotationOrder[4][4] = {{0, 1, 2, 3}, {1, 0, 2, 3}, {1, 2, 0, 3}, {1, 2, 3}};

void InitializeLookAtThresholds();

void __stdcall AddScaledVector3(void *dest, void *vec, float scale);

void DecodeRotation32(unsigned int, float *);

void DecodeRotation48(unsigned short *, float *);

void DecodeRotation64(unsigned __int64, float *);

void __cdecl DecodeRotation32(unsigned int packed, float *out);

void __cdecl DecodeRotation48(unsigned short *packed, float *out);

void __cdecl DecodeRotation64(unsigned __int64 packed, float *out);

typedef Animation::KeyTrack KeyTrack;

} // namespace Animation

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

// From src/Core/0x00810EA0_Math_VectorUA4f_Add.cpp
// FUNCTION: 0x00810EA0
inline __declspec(noinline) void *Math::VectorUA4f::Add(void *out, void *other)
{
    float *o = (float *)out;
    float *b = (float *)other;
    o[0] = b[0] + x;
    o[1] = b[1] + y;
    o[2] = b[2] + z;
    o[3] = b[3] + w;
    return out;
}

// FUNCTION: 0x00810ED0
Math::Vector4f *Math::Vector4f::DividedByScalar(Vector4f *out, float divisor) const
{
    float inv = 1.0f / divisor;
    float *o = &out->x;
    o[0] = x * inv;
    o[1] = y * inv;
    o[2] = z * inv;
    o[3] = w * inv;
    return out;
}

// FUNCTION: 0x00810F10
Math::Vector4f *__cdecl Math::Vector4f::Scaled_cdecl(Vector4f *out, float scalar, const Vector4f *v)
{
    out->x = v->x * scalar;
    out->y = v->y * scalar;
    out->z = v->z * scalar;
    out->w = scalar * v->w;
    return out;
}

// FUNCTION: 0x00810F40
void AnimationController::AccumulateWeightedVector4(void *accum, void *sample, float *totalWeight, float weight)
{
    Math::Float4 a;
    Math::Float4 b;
    Math::Float4 c;
    float *tw = totalWeight;
    const Math::Vector4f *r = ScaleFloat4(static_cast<Math::Vector4f *>(accum), &a, *tw);
    memcpy(accum, r, sizeof(Math::Float4));
    float divisor = weight + *tw;
    *tw = divisor;
    void *d = Math::Vector4f::Scaled_cdecl(AsVec4(&b), weight, static_cast<Math::Vector4f *>(sample))
                  ->DividedByScalar(AsVec4(&a), divisor);
    void *t = static_cast<Math::VectorUA4f *>(accum)->Add(&c, d);
    memcpy(accum, t, sizeof(Math::Float4));
}

// FUNCTION: 0x00810FE0
void AnimationController::AddScaledVector4(void *dest, void *vec, float scale)
{
    Math::Float4 local_20;
    int local_10[4];
    void *other = Math::Vector4f::Scaled_cdecl(AsVec4(&local_20), scale, static_cast<Math::Vector4f *>(vec));
    int *puVar1 = static_cast<int *>(static_cast<Math::VectorUA4f *>(dest)->Add(local_10, other));
    int *d = static_cast<int *>(dest);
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

// FUNCTION: 0x008110F0
void __stdcall Animation::AddScaledVector3(void *dest, void *vec, float scale)
{
    struct ScaledVector
    {
        __declspec(align(16)) float components[4];
    } scaled;
    const float *source = static_cast<const float *>(vec);
    float *destination = static_cast<float *>(dest);
    scaled.components[0] = scale * source[0];
    scaled.components[1] = source[1] * scale;
    scaled.components[2] = scale * source[2];
    _mm_store_ps(destination, _mm_add_ps(_mm_load_ps(destination), _mm_load_ps(scaled.components)));
}

// FUNCTION: 0x00811130
void *AnimationController::AccumulateWeightedRotation(void *accum, void *quat, float *totalWeight, float weight)
{
    float sum = weight + *totalWeight;
    *totalWeight = sum;
    Quaternion buf;
    float d;
    *(volatile float *)&d = sum;
    _mm_store_ss(&buf.x, _mm_rcp_ss(_mm_load_ss((float *)&d)));
    buf.x = (float)((2.0 - d * buf.x) * buf.x);
    float y = (float)(buf.x * (2.0 - buf.x * d));
    float t = weight * y;
    Quaternion *s =
        Quaternion::Slerp(&buf, static_cast<const Quaternion *>(accum), static_cast<const Quaternion *>(quat), t);
    float *out = static_cast<float *>(accum);
    out[0] = s->x;
    out[1] = s->y;
    out[2] = s->z;
    out[3] = s->w;
    return s;
}

// FUNCTION: 0x008111E0
void AnimationController::ComposeAdditiveRotation(void *dest, void *quat, float weight)
{
    Quaternion local_20;
    Quaternion local_10;
    local_20.x = 0.0f;
    local_20.y = 0.0f;
    local_20.z = 0.0f;
    local_20.w = 1.0f;
    Quaternion *p = Quaternion::Slerp(&local_10, &local_20, static_cast<const Quaternion *>(quat), weight);
    local_20.x = p->x;
    local_20.y = p->y;
    local_20.z = p->z;
    local_20.w = p->w;
    Quaternion *r = Quaternion::Multiply(&local_10, local_20, *static_cast<const Quaternion *>(dest));
    float *d = static_cast<float *>(dest);
    d[0] = r->x;
    d[1] = r->y;
    d[2] = r->z;
    d[3] = r->w;
}

// FUNCTION: 0x00811270
float *AnimationController::GetNeutralVector3()
{
    static Math::Vector4f s_zero(0.0f, 0.0f, 0.0f);
    return &s_zero.x;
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
    static Quaternion s_identity(0.0f, 0.0f, 0.0f, 1.0f);
    return &s_identity.x;
}

// From src/Animation/0x00811330_Animation_SampleFloatTrack.cpp
// FUNCTION: 0x00811330
float AnimationController::SampleFloatTrack(unsigned int time, unsigned short *cache, void *entry)
{
    float local;
    reinterpret_cast<AnimationController::KeyTrack *>(this)->FindKeyPair(
        static_cast<void *>(&time), static_cast<void *>(&local), (float *)&cache, (unsigned short)time, cache);
    float x = *(float *)&cache;
    float t = *(float *)&time;
    return (1.0f - x) * t + local * x;
}

// FUNCTION: 0x00811370
void __cdecl Animation::DecodeRotation32(unsigned int packed, float *out)
{
    static unsigned int s_guard;
    static float s_max;
    static float s_scale;
    static float s_center;
    static const float s_componentRange = 1023.0f;

    unsigned int g = s_guard;
    if ((g & 1) == 0)
    {
        s_max = s_componentRange;
        g = g | 1;
        s_guard = g;
    }
    if ((g & 2) == 0)
    {
        g = g | 2;
        s_guard = g;
        s_scale = (float)(2.0 / (sqrt(2.0) * s_max));
    }
    if ((g & 4) == 0)
    {
        s_guard = g | 4;
        s_center = (float)(s_max * 0.5);
    }

    unsigned int idx = packed & 3;
    float l[4];
    l[1] = s_scale * ((float)(packed >> 22) - s_center);
    l[2] = ((float)((packed >> 12) & 0x3ff) - s_center) * s_scale;
    l[3] = ((float)((packed >> 2) & 0x3ff) - s_center) * s_scale;
    float v = 1.0f - (l[2] * l[2] + l[1] * l[1] + l[3] * l[3]);
    l[0] = v <= 0.0f ? 0.0f : v * InverseRoot(v);

    out[0] = l[::Animation::g_rotationOrder[idx][0]];
    out[1] = l[::Animation::g_rotationOrder[idx][1]];
    out[2] = l[::Animation::g_rotationOrder[idx][2]];
    out[3] = l[::Animation::g_rotationOrder[idx][3]];
}

// FUNCTION: 0x00811500
void Animation::DecodeRotation48(unsigned short *packed, float *out)
{
    static unsigned s_guard;
    static float s_scale;
    static float s_center;
    static const float s_componentCenter = 32767.5f;

    unsigned short *src = packed;
    float *dst = out;
    unsigned flags = s_guard;
    if ((flags & 1) == 0)
    {
        flags |= 1;
        s_guard = flags;
        s_scale = (float)(2.0 / (sqrt(2.0) * 65535.0));
    }
    if ((flags & 2) == 0)
    {
        flags |= 2;
        s_center = s_componentCenter;
        s_guard = flags;
    }

    Math::Vector4f q;
    int p1 = src[1];
    int p0 = src[0];
    int idx = ((p0 & 1) << 1) | (p1 & 1);
    q.y = s_scale * ((float)(p0 & 0xfffe) - s_center);
    q.z = ((float)(p1 & 0xfffe) - s_center) * s_scale;
    q.w = src[2];
    q.w = (q.w - s_center) * s_scale;
    float x = 1.0f - ((q.y * q.y + q.z * q.z) + q.w * q.w);
    q.x = x <= 0.0f ? 0.0f : x * InverseRoot(x);

    float *c = &q.x;
    dst[0] = c[g_rotationOrder[idx][0]];
    dst[1] = c[g_rotationOrder[idx][1]];
    dst[2] = c[g_rotationOrder[idx][2]];
    dst[3] = c[g_rotationOrder[idx][3]];
}

// FUNCTION: 0x00811660
void Animation::DecodeRotation64(unsigned __int64 q, float *out)
{
    static unsigned int s_guard;
    static float s_max20;
    static float s_max21;
    static float s_scale20;
    static float s_center20;
    static float s_scale21;
    static float s_center21;
    float component[4];

    if (!(s_guard & 1))
    {
        s_guard |= 1;
        s_max20 = 1048575.0f;
    }
    if (!(s_guard & 2))
    {
        s_guard |= 2;
        s_max21 = 2097151.0f;
    }
    if (!(s_guard & 4))
    {
        s_guard |= 4;
        s_scale20 = (float)(2.0 / (sqrt(2.0) * s_max20));
    }
    if (!(s_guard & 8))
    {
        s_guard |= 8;
        s_center20 = (float)(s_max20 * 0.5);
    }
    if (!(s_guard & 0x10))
    {
        s_guard |= 0x10;
        s_scale21 = (float)(2.0 / (sqrt(2.0) * s_max21));
    }
    if (!(s_guard & 0x20))
    {
        s_guard |= 0x20;
        s_center21 = (float)(s_max21 * 0.5);
    }

    unsigned index = (unsigned)(q & 3);
    component[1] = (float)(s_scale21 * ((double)(q >> 43) - s_center21));
    component[2] = (float)(((double)((q >> 22) & 0x1fffff) - s_center21) * s_scale21);
    component[3] = (float)(((double)((q >> 2) & 0xfffff) - s_center20) * s_scale20);
    float t = 1.0f - (component[1] * component[1] + component[2] * component[2] + component[3] * component[3]);
    component[0] = t <= 0.0f ? 0.0f : t * InverseRoot(t);

    float *res = out;
    res[0] = component[g_rotationOrder[index][0]];
    res[1] = component[g_rotationOrder[index][1]];
    res[2] = component[g_rotationOrder[index][2]];
    res[3] = component[g_rotationOrder[index][3]];
}

// From src/Animation/0x008118D0_Animation_ModelAnimationNode_SampleRotation.cpp
// FUNCTION: 0x008118D0
void *Animation::ModelAnimationNode::SampleRotation(void *out, unsigned short time, unsigned short *cache,
                                                    const void *entry)
{
    float local_38;
    float local_34[8];
    unsigned char keys[2][8];

    local_34[0] = 0.0f;
    local_34[1] = 0.0f;
    local_34[2] = 0.0f;
    local_34[3] = 1.0f;
    local_34[7] = 1.0f;
    local_34[4] = 0.0f;
    local_34[5] = 0.0f;
    local_34[6] = 0.0f;
    if (keyType == 0x12)
    {
        ((KeyTrack *)this)->FindKeyPair(local_34, local_34 + 4, &local_38, time, cache);
    }
    else if (keyType == 10)
    {
        ((KeyTrack *)this)->FindKeyPair(keys[0], keys[1], &local_38, time, cache);
        ::Animation::DecodeRotation64(*reinterpret_cast<const unsigned __int64 *>(keys[0]), local_34);
        ::Animation::DecodeRotation64(*reinterpret_cast<const unsigned __int64 *>(keys[1]), local_34 + 4);
    }
    else if (keyType == 8)
    {
        ((KeyTrack *)this)->FindKeyPair(keys[0], keys[1], &local_38, time, cache);
        ::Animation::DecodeRotation48((unsigned short *)keys[0], local_34);
        ::Animation::DecodeRotation48((unsigned short *)keys[1], local_34 + 4);
    }
    else if (keyType == 6)
    {
        ((KeyTrack *)this)->FindKeyPair(keys[1], keys[0], &local_38, time, cache);
        ::Animation::DecodeRotation32(*(unsigned int *)keys[1], local_34);
        ::Animation::DecodeRotation32(*(unsigned int *)keys[0], local_34 + 4);
    }
    else
    {
        ((float *)out)[0] = local_34[0];
        ((float *)out)[1] = local_34[1];
        ((float *)out)[2] = local_34[2];
        ((float *)out)[3] = local_34[3];
        return out;
    }
    Quaternion::Slerp(static_cast<Quaternion *>(out), reinterpret_cast<Quaternion *>(local_34),
                      reinterpret_cast<Quaternion *>(local_34 + 4), local_38);
    return out;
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
    reinterpret_cast<AnimationController::KeyTrack *>(this)->FindKeyPair(
        static_cast<void *>(&key0), static_cast<void *>(&key1), (float *)&cache, (unsigned short)time, cache);
    w.a.x = key0.x;
    w.a.y = key0.y;
    w.a.z = key0.z;
    w.a.w = key0.w;
    w.b.x = key1.x;
    w.b.y = key1.y;
    w.b.z = key1.z;
    w.b.w = key1.w;
    void *other = ScaleFloat4(AsVec4(&w.b), &w.tmp, *(float *)&cache);
    reinterpret_cast<Math::VectorUA4f *>(ScaleFloat4(AsVec4(&w.a), &w.b, 1.0f - *(float *)&cache))->Add(out, other);
    return out;
}
