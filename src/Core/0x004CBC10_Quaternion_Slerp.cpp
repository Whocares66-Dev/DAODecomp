#include "Quaternion.h"

namespace Math {
__declspec(noinline) float __cdecl FastAtan2(float y, float x) { return y + x; }
__declspec(noinline) float __cdecl FastSin(float x) { return x; }
}

static void SlerpImpl(Quaternion* out, const Quaternion* a, const Quaternion* b, float t)
{
    float dot = b->x * a->x + a->y * b->y + a->z * b->z + a->w * b->w;
    float absDot = (float)fabs(dot);
    float scale0, scale1;
    if (1.0 - absDot > 1.0e-4) {
        float sinSq = 1.0f - absDot * absDot;
        float rsqrt;
        _mm_store_ss(&rsqrt, _mm_rsqrt_ss(_mm_load_ss(&sinSq)));
        float invSin = (float)((3.0 - rsqrt * rsqrt * sinSq) * 0.5 * rsqrt);
        float angle = Math::FastAtan2(sinSq * invSin, absDot);
        scale0 = Math::FastSin((1.0f - t) * angle) * invSin;
        scale1 = Math::FastSin(t * angle) * invSin;
    } else {
        scale0 = 1.0f - t;
        scale1 = t;
    }
    if (dot < 0.0f) {
        scale1 = -scale1;
    }
    out->x = scale1 * b->x + scale0 * a->x;
    out->y = scale1 * b->y + scale0 * a->y;
    out->z = scale1 * b->z + scale0 * a->z;
    out->w = scale1 * b->w + scale0 * a->w;
}

// FUNCTION: 0x004CBC10
Quaternion* __cdecl Quaternion::Slerp(Quaternion* out, const Quaternion* a, const Quaternion* b, float t)
{
    out->x = 0.0f;
    out->y = 0.0f;
    out->z = 0.0f;
    out->w = 1.0f;
    SlerpImpl(out, a, b, t);
    return out;
}
