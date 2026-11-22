#include <math.h>
#include <xmmintrin.h>

static __forceinline float inverseRoot(float value)
{
    float inverse;
    _mm_store_ss(&inverse, _mm_rsqrt_ss(_mm_load_ss(&value)));
    return inverse;
}

class Animation {
public:
    static int g_rotationOrder[4][4];
    static void DecodeRotation64(unsigned __int64 q, float* out);
};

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
