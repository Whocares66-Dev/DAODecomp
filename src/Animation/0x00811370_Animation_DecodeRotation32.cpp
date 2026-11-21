#include <xmmintrin.h>
#include <math.h>

__forceinline float invRoot(float v) { float r; _mm_store_ss(&r, _mm_rsqrt_ss(_mm_load_ss(&v))); return r; }
class Animation {
public:
    static void __cdecl DecodeRotation32(unsigned int packed, float* out);
    static int g_rotationOrder[4][4];
};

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






