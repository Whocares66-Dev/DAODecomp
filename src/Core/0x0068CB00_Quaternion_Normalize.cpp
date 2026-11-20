#include <xmmintrin.h>

class Quaternion {
public:
    float x;
    float y;
    float z;
    float w;
    void Normalize();
};

// FUNCTION: 0x0068CB00
void Quaternion::Normalize()
{
    float* p = &x;
    float fVar1 = 0.0f;
    for (int i = 0; i < 4; ++i) {
        fVar1 += p[i] * p[i];
    }
    if (fVar1 < 1e-06f) {
        x = 0.0f;
        y = 0.0f;
        z = 0.0f;
        w = 1.0f;
        return;
    }
    float inv;
    _mm_store_ss(&inv, _mm_rsqrt_ss(_mm_load_ss(&fVar1)));
    float scale = (float)((3.0 - inv * inv * fVar1) * 0.5 * inv);
    x *= scale;
    y = y * scale;
    z = z * scale;
    w = scale * w;
}
