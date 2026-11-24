#include "Math/Vector4f.h"
#include <xmmintrin.h>
#include <math.h>

// FUNCTION: 0x00462060
float* __cdecl Math::Vector4f::NormalizedXYZ(float* out, const float* v) {
    Math::Vector4f local(v[0], v[1], v[2], v[3]);
    local.NormalizeW();
    float d = Dot4(local, local);
    if (d <= 1e-06f) {
        static int s_guard;
        static float s_unitX;
        static float s_unitY;
        static float s_unitZ;
        static float s_unitW;
        if ((s_guard & 1) == 0) {
            s_guard |= 1;
            s_unitX = 1.0f;
            s_unitY = 0.0f;
            s_unitZ = 0.0f;
            s_unitW = 0.0f;
        }
        out[0] = s_unitX;
        out[1] = s_unitY;
        out[2] = s_unitZ;
        out[3] = s_unitW;
        return out;
    }
    float inv = 1.0f / sqrtf(d);
    out[0] = local.x;
    out[1] = local.y;
    out[2] = local.z;
    out[3] = local.w;
    __m128 a = *(__m128*)out;
    local.x = inv;
    local.y = inv;
    local.z = inv;
    local.w = 1.0f;
    __m128 b = *(__m128*)&local.x;
    *(__m128*)out = _mm_mul_ps(a, b);
    return out;
}
