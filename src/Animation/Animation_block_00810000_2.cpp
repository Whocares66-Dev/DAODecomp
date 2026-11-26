#include "Math/VectorUA4f.h"  // verified class header (tools/adopt.py)
#include <xmmintrin.h>
#include <math.h>

namespace Math {
class Vector4f {
public:
    static void* __cdecl Scaled_cdecl(void* out, float scalar, void* vec);
};

}

namespace Animation {
void __stdcall AddScaledVector4(void* dest, void* vec, float scale);
}

namespace Math {
struct V4f { float x, y, z, w; };
}

namespace Quaternion {
void* __cdecl Slerp(void* out, void* a, void* b, float t);
}

namespace Animation {
void* __stdcall AccumulateWeightedRotation(void* accum, void* quat, float* totalWeight, float weight);
}

__forceinline float invRoot(float v) { float r; _mm_store_ss(&r, _mm_rsqrt_ss(_mm_load_ss(&v))); return r; }
namespace Animation {
extern int g_rotationOrder[][4];
void DecodeRotation48(unsigned short* packed, float* out);
}

struct __declspec(align(16)) Comp4 {
    float x, y, z, w;
};

namespace Stub {
int GetDword_0x0();
}

namespace Animation {
class ModelAnimation {
public:
	void Load();
	int pad0[2];
	float clipLength;
};

class ModelAnimationTree {
public:
	class Entry {
	public:
		Entry(bool exposed, float weight);
		Entry(const Entry& o);
		~Entry();
		float GetClipLength();
		int pad0[13];
	};
};
}

using namespace Animation;

// From src/Animation/0x00810FE0_Animation_AddScaledVector4.cpp
// FUNCTION: 0x00810FE0
void __stdcall Animation::AddScaledVector4(void* dest, void* vec, float scale)
{
    int local_20[4];
    int local_10[4];
    void* other = Math::Vector4f::Scaled_cdecl(local_20, scale, vec);
    int* puVar1 = (int*)((Math::VectorUA4f*)dest)->Add(local_10, other);
    int* d = (int*)dest;
    d[0] = puVar1[0];
    d[1] = puVar1[1];
    d[2] = puVar1[2];
    d[3] = puVar1[3];
}

// From src/Animation/0x00811130_Animation_AccumulateWeightedRotation.cpp
// FUNCTION: 0x00811130
void* __stdcall Animation::AccumulateWeightedRotation(void* accum, void* quat, float* totalWeight, float weight)
{
    float sum = weight + *totalWeight;
    *totalWeight = sum;
    Math::V4f buf;
    float d;
    *(volatile float*)&d = sum;
    _mm_store_ss(&buf.x, _mm_rcp_ss(_mm_load_ss((float*)&d)));
    buf.x = (float)((2.0 - d * buf.x) * buf.x);
    float y = (float)(buf.x * (2.0 - buf.x * d));
    float t = weight * y;
    Math::V4f* s = (Math::V4f*)Quaternion::Slerp(&buf, accum, quat, t);
    ((float*)accum)[0] = s->x;
    ((float*)accum)[1] = s->y;
    ((float*)accum)[2] = s->z;
    ((float*)accum)[3] = s->w;
    return s;
}

// From src/Animation/0x00811500_Animation_DecodeRotation48.cpp
// FUNCTION: 0x00811500
void Animation::DecodeRotation48(unsigned short* packed, float* out)
{
    static unsigned s_guard;
    static float s_scale;
    static float s_center;
    static const float s_componentCenter = 32767.5f;

    unsigned short* src = packed;
    float* dst = out;
    unsigned flags = s_guard;
    if ((flags & 1) == 0) {
        flags |= 1;
        s_guard = flags;
        s_scale = (float)(2.0 / (sqrt(2.0) * 65535.0));
    }
    if ((flags & 2) == 0) {
        flags |= 2;
        s_center = s_componentCenter;
        s_guard = flags;
    }

    Comp4 q;
    int p1 = src[1];
    int p0 = src[0];
    int idx = ((p0 & 1) << 1) | (p1 & 1);
    q.y = s_scale * ((float)(p0 & 0xfffe) - s_center);
    q.z = ((float)(p1 & 0xfffe) - s_center) * s_scale;
    q.w = src[2]; q.w = (q.w - s_center) * s_scale;
    float x = 1.0f - ((q.y * q.y + q.z * q.z) + q.w * q.w);
    q.x = x <= 0.0f ? 0.0f : x * invRoot(x);

    float* c = &q.x;
    dst[0] = c[g_rotationOrder[idx][0]];
    dst[1] = c[g_rotationOrder[idx][1]];
    dst[2] = c[g_rotationOrder[idx][2]];
    dst[3] = c[g_rotationOrder[idx][3]];
}

// From src/Animation/0x00811CE0_Animation_ModelAnimationTree_Entry_GetClipLength.cpp
// FUNCTION: 0x00811CE0
float ModelAnimationTree::Entry::GetClipLength()
{
	float result = -1.0f;
	if (pad0[0] != 0) {
		ModelAnimation* anim = (ModelAnimation*)Stub::GetDword_0x0();
		anim->Load();
		result = anim->clipLength;
	}
	return result;
}
