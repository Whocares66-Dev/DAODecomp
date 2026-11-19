// Candidate for 0x004D4210 Math::Vector4f::DivideInPlace.
#include <xmmintrin.h>

namespace Math {
class __declspec(align(16)) Vector4f {
public:
    float x;
    float y;
    float z;
    float w;
    void DivideInPlace(float s);
};
}

// FUNCTION: 0x004D4210
void Math::Vector4f::DivideInPlace(float s) {
    __m128 v = _mm_load_ps(&x);
    float r = 1.0f / s;
    float t[3];
    t[0] = r;
    t[1] = r;
    t[2] = r;
    _mm_store_ps(&x, _mm_mul_ps(v, _mm_load_ps(t)));
}
