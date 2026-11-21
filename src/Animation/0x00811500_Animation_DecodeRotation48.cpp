#include <math.h>
#include <xmmintrin.h>

__forceinline float invRoot(float v) { float r; _mm_store_ss(&r, _mm_rsqrt_ss(_mm_load_ss(&v))); return r; }
class Animation {
public:
    static int g_rotationOrder[][4];
    static void DecodeRotation48(unsigned short* packed, float* out);
};

struct __declspec(align(16)) Comp4 {
    float x, y, z, w;
};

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
