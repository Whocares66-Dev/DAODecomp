#include <xmmintrin.h>
#include <math.h>

namespace Math {
struct Vec4 {
    float x, y, z, w;
};
struct N3 {
    float v[3];
    N3() { v[0] = 0; v[1] = 0; v[2] = 0; }
};
class Plane {
public:
    virtual ~Plane() {}
    int pad0[3];
    N3 n;
    float distance;
    void SetFromNormalDistance(const void* normal, float d, bool normalise);
};
}

// FUNCTION: 0x004D44A0
void Math::Plane::SetFromNormalDistance(const void* normal, float d, bool normalise)
{
    const float* src = (const float*)normal;
    Vec4 n4;
    n4.x = src[0];
    n4.y = src[1];
    n4.z = src[2];
    volatile float r = d;
    if (normalise) {
        float len = sqrtf(src[0] * src[0] + src[1] * src[1] + src[2] * src[2]);
        if (len >= 0.000001f) {
            float inv = 1.0f / len;
            Vec4 s;
            s.x = inv;
            s.y = inv;
            s.z = inv;
            *(__m128*)n.v = _mm_mul_ps(*(__m128*)&n4, *(__m128*)&s);
            r = d / len;
            distance = r;
            return;
        }
    }
    *(__m128*)n.v = *(__m128*)&n4;
    distance = r;
}
