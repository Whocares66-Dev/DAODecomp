#include "Animation/KeyTrack.h"
#include "Math/Vector4f.h"
#include "Math/VectorUA4f.h"
#include "CRules.h"
#include <math.h>
#include <stdlib.h>
#include <xmmintrin.h>
#include "ECBase/ECDynArray.h"
#include "ECBase/ECString.h"
#include "Graphics/IRenderableNode.h"
#include <vector>
#include <algorithm>

float g_lookDistanceLimitsSquared[4];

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
} // namespace Animation

// FUNCTION: 0x00466F10
template <> void *ECBase::ECDynArray<Graphics::IRenderableNode *>::GetAt(unsigned int index)
{
    if (index < size())
        return &std::vector<Graphics::IRenderableNode *>::operator[](index);
    return &s_default;
}

// FUNCTION: 0x00569410 ECBase::ECDynArray<Math::VectorUA4f>::GetAt
template <> inline __declspec(noinline) void *ECBase::ECDynArray<Math::VectorUA4f>::GetAt(unsigned int index)
{
    return index < size() ? &(*this)[index] : &s_default;
}

void *EmitVectorUA4fGetAt(ECBase::ECDynArray<Math::VectorUA4f> *arr, unsigned int index)
{
    return arr->GetAt(index);
}

// FUNCTION: 0x006C9E80
void __cdecl Animation::InitializeLookAtThresholds(void)
{
    g_lookDistanceLimitsSquared[0] = 65505.0f;
    g_lookDistanceLimitsSquared[1] = 65505.0f;
    g_lookDistanceLimitsSquared[2] = 65505.0f;
    g_lookDistanceLimitsSquared[3] = 65505.0f;
    float a = CRules::GetGlobalFloat(9, 0x3fc13de1, 0.0f);
    g_lookDistanceLimitsSquared[2] = a * a;
    float b = CRules::GetGlobalFloat(10, 0x3fc13de1, 0.0f);
    g_lookDistanceLimitsSquared[3] = b * b;
}

// FUNCTION: 0x006EEB10
void __fastcall Vector_RemoveValue(std::vector<ECBase::ECString> *self, int, const ECBase::ECString *value)
{
    self->erase(std::remove(self->begin(), self->end(), *value), self->end());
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

// Member-function wrapper used by Animation_unit_02.cpp (folded in the exe with 0x008110F0).
void Animation::Animation::AddScaledVector3(void *dest, void *vec, float scale)
{
    ::Animation::AddScaledVector3(dest, vec, scale);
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
