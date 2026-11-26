#include "Math/VectorUA4f.h"  // verified class header (tools/adopt.py)
#include <xmmintrin.h>
#include <stdlib.h>
#include <math.h>

namespace Animation {
void __stdcall AccumulateWeightedFloat(float *accum, float *value, float *totalWeight, float weight);
}

namespace Animation {
void __stdcall AddScaledFloat(float *dest, float *src, float scale);
}

namespace Math {
struct V4f { float x, y, z, w; };
class Vector4f {
public:
    void* Scaled(void* out, float s);
    void* DividedByScalar(void* out, float divisor);
    static void* __cdecl Scaled_cdecl(void* out, float scalar, void* vec);
};

}

namespace Animation {
void __stdcall AccumulateWeightedVector4(void* accum, void* sample, float* totalWeight, float weight);
}

namespace Animation {
void __stdcall AccumulateWeightedVector3(void* accum, void* sample, float* totalWeight, float weight);
}

struct __declspec(align(16)) Vec4f {
    float x;
    float y;
    float z;
    float w;
};

__forceinline void scaleVec(Vec4f& r, const Vec4f& a, float f) {
    r.x = a.x * f;
    r.y = a.y * f;
    r.z = a.z * f;
}

namespace Animation {
void __stdcall AddScaledVector3(void* dest, void* vec, float scale);
}

struct Vec4 {
    __declspec(align(16)) float v[4];
};

namespace Animation {
float* GetNeutralVector3();
}

class Vector4 {
public:
    Vector4() : x(0.0f), y(0.0f), z(0.0f), w(0.0f) {}
    ~Vector4() {}
    float x, y, z, w;
};

namespace Animation {
float* GetNeutralVector4();
}

namespace Animation {
float* GetNeutralRotation();
}

void __cdecl FUN_00AD8980(void);

__forceinline float invRoot(float v) { float r; _mm_store_ss(&r, _mm_rsqrt_ss(_mm_load_ss(&v))); return r; }
namespace Animation {
void __cdecl DecodeRotation32(unsigned int packed, float* out);
extern int g_rotationOrder[4][4];
}

static __forceinline float inverseRoot(float value)
{
    float inverse;
    _mm_store_ss(&inverse, _mm_rsqrt_ss(_mm_load_ss(&value)));
    return inverse;
}

namespace Animation {
extern int g_rotationOrder[4][4];
void DecodeRotation64(unsigned __int64 q, float* out);
}

namespace Animation {
namespace ModelAnimationTree {
class Entry {
public:
    char pad0[0x2e];
    unsigned short unk2E;
    unsigned short GetPlayhead();
};
}
}

// From src/Animation/0x00810E30_Animation_AccumulateWeightedFloat.cpp
// FUNCTION: 0x00810E30
void __stdcall Animation::AccumulateWeightedFloat(float *accum, float *value, float *totalWeight, float weight)
{
    *accum = *accum * *totalWeight;
    float sum = weight + *totalWeight;
    *totalWeight = sum;
    *accum = (*accum + *value * weight) / sum;
}

// From src/Animation/0x00810E70_Animation_AddScaledFloat.cpp
// FUNCTION: 0x00810E70
void __stdcall Animation::AddScaledFloat(float *dest, float *src, float scale)
{
    *dest = *src * scale + *dest;
}

// From src/Animation/0x00810F40_Animation_AccumulateWeightedVector4.cpp
// FUNCTION: 0x00810F40
void __stdcall Animation::AccumulateWeightedVector4(void* accum, void* sample, float* totalWeight, float weight)
{
    Math::V4f a;
    Math::V4f b;
    Math::V4f c;
    float* tw = totalWeight;
    void* r = ((Math::Vector4f*)accum)->Scaled(&a, *tw);
    *(Math::V4f*)accum = *(Math::V4f*)r;
    float divisor = weight + *tw;
    *tw = divisor;
    void* d = ((Math::Vector4f*)Math::Vector4f::Scaled_cdecl(&b, weight, sample))->DividedByScalar(&a, divisor);
    void* t = ((Math::VectorUA4f*)accum)->Add(&c, d);
    *(Math::V4f*)accum = *(Math::V4f*)t;
}

// From src/Animation/0x00811030_Animation_AccumulateWeightedVector3.cpp
// FUNCTION: 0x00811030
void __stdcall Animation::AccumulateWeightedVector3(void* accum, void* sample, float* totalWeight, float weight)
{
    Vec4f* a = (Vec4f*)accum;
    float* pw = totalWeight;
    Vec4f* s = (Vec4f*)sample;
    float tw = *pw;
    Vec4f t;
    t.x = a->x * tw;
    t.y = a->y * tw;
    t.z = a->z * tw;
    *(__m128*)a = *(__m128*)&t;
    float sum = *pw + weight;
    *pw = sum;
    Vec4f t2;
    scaleVec(t2, *s, weight);
    __m128 acc = _mm_add_ps(*(__m128*)a, *(__m128*)&t2);
    Vec4f t3;
    *(__m128*)&t3 = acc;
    float r = 1.0f / sum;
    Vec4f u;
    scaleVec(u, t3, r);
    *(__m128*)a = *(__m128*)&u;
}

// From src/Animation/0x008110F0_Animation_AddScaledVector3.cpp
// FUNCTION: 0x008110F0
void __stdcall Animation::AddScaledVector3(void* dest, void* vec, float scale)
{
    Vec4 t;
    float* s = (float*)vec;
    float* d = (float*)dest;
    t.v[0] = scale * s[0];
    t.v[1] = s[1] * scale;
    t.v[2] = scale * s[2];
    _mm_store_ps(d, _mm_add_ps(_mm_load_ps(d), _mm_load_ps(t.v)));
}

// From src/Animation/0x008111E0_Animation_ComposeAdditiveRotation.cpp
// FUNCTION: 0x008111E0
class Quaternion {
public:
    static void* __cdecl Slerp(void* out, void* a, void* b, float t);
    static void* __cdecl Multiply(void* out, void* a, void* b);
};

namespace Animation {
void __stdcall ComposeAdditiveRotation(void* dest, void* quat, float weight);
}

void __stdcall Animation::ComposeAdditiveRotation(void* dest, void* quat, float weight)
{
    float local_20[4];
    float local_10[4];
    local_20[0] = 0.0f;
    local_20[1] = 0.0f;
    local_20[2] = 0.0f;
    local_20[3] = 1.0f;
    float* p = (float*)Quaternion::Slerp(local_10, local_20, quat, weight);
    local_20[0] = p[0];
    local_20[1] = p[1];
    local_20[2] = p[2];
    local_20[3] = p[3];
    float* r = (float*)Quaternion::Multiply(local_10, local_20, dest);
    float* d = (float*)dest;
    d[0] = r[0];
    d[1] = r[1];
    d[2] = r[2];
    d[3] = r[3];
}

// From src/Animation/0x00811270_Animation_GetNeutralVector3.cpp
// FUNCTION: 0x00811270
float* Animation::GetNeutralVector3()
{
    static float s_zero[3];
    static unsigned int s_guard;
    if ((s_guard & 1) == 0) {
        s_guard = s_guard | 1;
        s_zero[0] = 0.0f;
        s_zero[1] = 0.0f;
        s_zero[2] = 0.0f;
    }
    return s_zero;
}

// From src/Animation/0x008112A0_Animation_GetNeutralVector4.cpp
// FUNCTION: 0x008112A0
float* Animation::GetNeutralVector4()
{
    static Vector4 s_zero;
    return (float*)&s_zero;
}

// From src/Animation/0x008112E0_Animation_GetNeutralRotation.cpp
// FUNCTION: 0x008112E0
float* __cdecl Animation::GetNeutralRotation()
{
    static unsigned int s_guard;
    static float s_identity[4];
    if ((s_guard & 1) == 0) {
        s_guard = s_guard | 1;
        s_identity[0] = 0.0f;
        s_identity[1] = 0.0f;
        s_identity[2] = 0.0f;
        s_identity[3] = 1.0f;
        atexit(FUN_00AD8980);
    }
    return s_identity;
}

// From src/Animation/0x00811370_Animation_DecodeRotation32.cpp
// FUNCTION: 0x00811370
void __cdecl Animation::DecodeRotation32(unsigned int packed, float* out)
{
    static unsigned int s_guard;
    static float s_max;
    static float s_scale;
    static float s_center;
    static const float s_componentRange = 1023.0f;

    unsigned int g = s_guard;
    if ((g & 1) == 0) {
        s_max = s_componentRange;
        g = g | 1;
        s_guard = g;
    }
    if ((g & 2) == 0) {
        g = g | 2;
        s_guard = g;
        s_scale = (float)(2.0 / (sqrt(2.0) * s_max));
    }
    if ((g & 4) == 0) {
        s_guard = g | 4;
        s_center = (float)(s_max * 0.5);
    }

    unsigned int idx = packed & 3;
    float l[4];
    l[1] = s_scale * ((float)(packed >> 22) - s_center);
    l[2] = ((float)((packed >> 12) & 0x3ff) - s_center) * s_scale;
    l[3] = ((float)((packed >> 2) & 0x3ff) - s_center) * s_scale;
    float v = 1.0f - (l[2] * l[2] + l[1] * l[1] + l[3] * l[3]);
    l[0] = v <= 0.0f ? 0.0f : v * invRoot(v);

    out[0] = l[Animation::g_rotationOrder[idx][0]];
    out[1] = l[Animation::g_rotationOrder[idx][1]];
    out[2] = l[Animation::g_rotationOrder[idx][2]];
    out[3] = l[Animation::g_rotationOrder[idx][3]];
}

// From src/Animation/0x00811660_Animation_DecodeRotation64.cpp
// FUNCTION: 0x00811660
void Animation::DecodeRotation64(unsigned __int64 q, float* out)
{
    static unsigned int s_guard;
    static float s_max20;
    static float s_max21;
    static float s_scale20;
    static float s_center20;
    static float s_scale21;
    static float s_center21;
    float component[4];

    if (!(s_guard & 1)) {
        s_guard |= 1;
        s_max20 = 1048575.0f;
    }
    if (!(s_guard & 2)) {
        s_guard |= 2;
        s_max21 = 2097151.0f;
    }
    if (!(s_guard & 4)) {
        s_guard |= 4;
        s_scale20 = (float)(2.0 / (sqrt(2.0) * s_max20));
    }
    if (!(s_guard & 8)) {
        s_guard |= 8;
        s_center20 = (float)(s_max20 * 0.5);
    }
    if (!(s_guard & 0x10)) {
        s_guard |= 0x10;
        s_scale21 = (float)(2.0 / (sqrt(2.0) * s_max21));
    }
    if (!(s_guard & 0x20)) {
        s_guard |= 0x20;
        s_center21 = (float)(s_max21 * 0.5);
    }

    unsigned index = (unsigned)(q & 3);
    component[1] = (float)(s_scale21 * ((double)(q >> 43) - s_center21));
    component[2] = (float)(((double)((q >> 22) & 0x1fffff) - s_center21) * s_scale21);
    component[3] = (float)(((double)((q >> 2) & 0xfffff) - s_center20) * s_scale20);
    float t = 1.0f - (component[1] * component[1] +
                      component[2] * component[2] +
                      component[3] * component[3]);
    component[0] = t <= 0.0f ? 0.0f : t * inverseRoot(t);

    float* res = out;
    res[0] = component[g_rotationOrder[index][0]];
    res[1] = component[g_rotationOrder[index][1]];
    res[2] = component[g_rotationOrder[index][2]];
    res[3] = component[g_rotationOrder[index][3]];
}

// From src/Animation/0x00811BD0_Animation_ModelAnimationTree_Entry_GetPlayhead.cpp
// FUNCTION: 0x00811BD0
unsigned short Animation::ModelAnimationTree::Entry::GetPlayhead()
{
    return unk2E;
}
