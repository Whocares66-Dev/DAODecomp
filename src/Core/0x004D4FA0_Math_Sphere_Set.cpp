#include <xmmintrin.h>

namespace Math {
class Sphere {
public:
    char pad0[0x10];
    float center[4];
    float radius;
    void Set(const __m128* c, const float* r);
};
}

// FUNCTION: 0x004D4FA0
void Math::Sphere::Set(const __m128* c, const float* r) {
    radius = *r;
    _mm_store_ps(center, *c);
}
