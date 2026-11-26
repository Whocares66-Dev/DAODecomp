#include <xmmintrin.h>

namespace Math {
struct V4f { float x, y, z, w; };
}

namespace Quaternion {
void* __cdecl Slerp(void* out, void* a, void* b, float t);
}

namespace Animation {
void* __stdcall AccumulateWeightedRotation(void* accum, void* quat, float* totalWeight, float weight);
}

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
