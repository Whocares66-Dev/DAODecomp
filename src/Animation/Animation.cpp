// The original translation unit of the object 0x00810E30..0x00811BD0 (tools/tu_map.py), functions in exe order
// (tools/tu_restore.py).

#include "PCH/AnimationPCH.h"
#include "Animation/ModelAnimationNode.h"
#include "Math/PointUA4f.h"
#include "Math/Float4.h"
#include "Quaternion.h"
#include "GraphicsStructures/ExportValue.h"

namespace
{
inline void ScaleXYZ(Math::Vector4f &result, const Math::Vector4f &value, float scalar)
{
    result.x = value.x * scalar;
    result.y = value.y * scalar;
    result.z = value.z * scalar;
}

inline float InverseRoot(float value)
{
    float result;
    _mm_store_ss(&result, _mm_rsqrt_ss(_mm_load_ss(&value)));
    return result;
}

} // namespace

namespace Animation
{
extern const int g_rotationOrder[4][4] = {{0, 1, 2, 3}, {1, 0, 2, 3}, {1, 2, 0, 3}, {1, 2, 3}};

void __cdecl DecodeRotation32(unsigned int packed, float *out);

void __cdecl DecodeRotation48(unsigned short *packed, float *out);

void __cdecl DecodeRotation64(unsigned __int64 packed, float *out);

} // namespace Animation

// FUNCTION: 0x00810E30
void GraphicsStructures::ExportValue::AccumulateWeightedFloat(float *accum, float *value, float *totalWeight,
                                                              float weight)
{
    *accum = *accum * *totalWeight;
    float sum = weight + *totalWeight;
    *totalWeight = sum;
    *accum = (*accum + *value * weight) / sum;
}

// FUNCTION: 0x00810E70
void GraphicsStructures::ExportValue::AddScaledFloat(float *dest, float *src, float scale)
{
    *dest = *src * scale + *dest;
}

// FUNCTION: 0x00810E90
float *GraphicsStructures::ExportValue::GetNeutralFloat()
{
    static float s_value;
    return &s_value;
}

// FUNCTION: 0x00810EA0
inline __declspec(noinline) Math::PointUA4f Math::PointUA4f::Add(const PointUA4f &other) const
{
    PointUA4f result;
    result.x = other.x + x;
    result.y = other.y + y;
    result.z = other.z + z;
    result.w = other.w + w;
    return result;
}

// FUNCTION: 0x00810ED0
Math::PointUA4f Math::PointUA4f::DividedByScalar(float divisor) const
{
    float inv = 1.0f / divisor;
    PointUA4f result;
    result.x = x * inv;
    result.y = y * inv;
    result.z = z * inv;
    result.w = w * inv;
    return result;
}

// FUNCTION: 0x00810F10
Math::PointUA4f Math::PointUA4f::Scaled_cdecl(float scalar, const PointUA4f &v)
{
    PointUA4f result;
    result.x = v.x * scalar;
    result.y = v.y * scalar;
    result.z = v.z * scalar;
    result.w = scalar * v.w;
    return result;
}

// FUNCTION: 0x00810F40
void GraphicsStructures::ExportValue::AccumulateWeightedVector4(Math::PointUA4f *accum, const Math::PointUA4f *sample,
                                                                float *totalWeight, float weight)
{
    *accum = accum->Scaled(*totalWeight);
    float divisor = weight + *totalWeight;
    *totalWeight = divisor;
    *accum = accum->Add(Math::PointUA4f::Scaled_cdecl(weight, *sample).DividedByScalar(divisor));
}

// FUNCTION: 0x00810FE0
void GraphicsStructures::ExportValue::AddScaledVector4(Math::PointUA4f *dest, const Math::PointUA4f *vec, float scale)
{
    *dest = dest->Add(Math::PointUA4f::Scaled_cdecl(scale, *vec));
}

// FUNCTION: 0x00811030
void GraphicsStructures::ExportValue::AccumulateWeightedVector3(void *accum, void *sample, float *totalWeight,
                                                                float weight)
{
    Math::Vector4f *a = (Math::Vector4f *)accum;
    float *pw = totalWeight;
    Math::Vector4f *s = (Math::Vector4f *)sample;
    float tw = *pw;
    Math::Vector4f t;
    t.x = a->x * tw;
    t.y = a->y * tw;
    t.z = a->z * tw;
    a->v = t.v;
    float sum = *pw + weight;
    *pw = sum;
    Math::Vector4f t2;
    ScaleXYZ(t2, *s, weight);
    __m128 acc = _mm_add_ps(a->v, t2.v);
    Math::Vector4f t3;
    t3.v = acc;
    float r = 1.0f / sum;
    Math::Vector4f u;
    ScaleXYZ(u, t3, r);
    a->v = u.v;
}

// FUNCTION: 0x008110F0
void GraphicsStructures::ExportValue::AddScaledVector3(void *dest, void *vec, float scale)
{
    const Math::Vector4f &source = *static_cast<const Math::Vector4f *>(vec);
    Math::Vector4f scaled(source.x * scale, source.y * scale, source.z * scale);
    Math::Vector4f *destination = static_cast<Math::Vector4f *>(dest);
    destination->v = _mm_add_ps(destination->v, scaled.v);
}

// FUNCTION: 0x00811130
void *GraphicsStructures::ExportValue::AccumulateWeightedRotation(void *accum, void *quat, float *totalWeight,
                                                                  float weight)
{
    *totalWeight = weight + *totalWeight;
    Quaternion buf;
    float d = *totalWeight;
    _mm_store_ss(&buf.x, _mm_rcp_ss(_mm_load_ss(&d)));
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
void GraphicsStructures::ExportValue::ComposeAdditiveRotation(void *dest, void *quat, float weight)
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
float *GraphicsStructures::ExportValue::GetNeutralVector3()
{
    static Math::Vector4f s_zero(0.0f, 0.0f, 0.0f);
    return &s_zero.x;
}

// FUNCTION: 0x008112A0
const Math::PointUA4f &GraphicsStructures::ExportValue::GetNeutralVector4()
{
    static Math::PointUA4f s_zero(0.0f, 0.0f, 0.0f, 0.0f);
    return s_zero;
}

// FUNCTION: 0x008112E0
float *GraphicsStructures::ExportValue::GetNeutralRotation()
{
    static Quaternion s_identity(0.0f, 0.0f, 0.0f, 1.0f);
    return &s_identity.x;
}

// FUNCTION: 0x00811330
float Animation::KeyTrack::SampleFloatTrack(unsigned int time, unsigned short *cache, void *entry)
{
    float key0;
    float key1;
    float blend;
    FindKeyPair(&key0, &key1, &blend, static_cast<unsigned short>(time), cache);
    return (1.0f - blend) * key0 + key1 * blend;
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

// FUNCTION: 0x008118D0
float *Animation::KeyTrack::SampleRotation(float *out, unsigned short time, unsigned short *cache, const void *entry)
{
    float blend;
    Quaternion key0;
    Quaternion key1;

    key0.x = 0.0f;
    key0.y = 0.0f;
    key0.z = 0.0f;
    key0.w = 1.0f;
    key1.w = 1.0f;
    key1.x = 0.0f;
    key1.y = 0.0f;
    key1.z = 0.0f;
    if (stride == 0x12)
    {
        FindKeyPair(&key0, &key1, &blend, time, cache);
    }
    else if (stride == 10)
    {
        unsigned __int64 first, second;
        FindKeyPair(&first, &second, &blend, time, cache);
        DecodeRotation64(first, &key0.x);
        DecodeRotation64(second, &key1.x);
    }
    else if (stride == 8)
    {
        unsigned short first[3], second[3];
        FindKeyPair(first, second, &blend, time, cache);
        DecodeRotation48(first, &key0.x);
        DecodeRotation48(second, &key1.x);
    }
    else if (stride == 6)
    {
        unsigned int first, second;
        FindKeyPair(&first, &second, &blend, time, cache);
        DecodeRotation32(first, &key0.x);
        DecodeRotation32(second, &key1.x);
    }
    else
    {
        out[0] = key0.x;
        out[1] = key0.y;
        out[2] = key0.z;
        out[3] = key0.w;
        return out;
    }
    Quaternion::Slerp((Quaternion *)out, &key0, &key1, blend);
    return out;
}

// FUNCTION: 0x00811A60
void *Animation::KeyTrack::SampleVector3Track(void *out, unsigned int time, unsigned short *cache, void *entry)
{
    Math::Vector4f key0;
    Math::Vector4f key1;
    float blend;
    FindKeyPair(&key0, &key1, &blend, (unsigned short)time, cache);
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

// FUNCTION: 0x00811B20
Math::PointUA4f Animation::KeyTrack::SampleVector4Track(unsigned int time, unsigned short *cache, void *entry)
{
    Math::Float4 key0;
    Math::Float4 key1;
    float blend;
    FindKeyPair(&key0, &key1, &blend, static_cast<unsigned short>(time), cache);
    Math::PointUA4f a(key0.x, key0.y, key0.z, key0.w);
    Math::PointUA4f b(key1.x, key1.y, key1.z, key1.w);
    return a.Scaled(1.0f - blend).Add(b.Scaled(blend));
}
