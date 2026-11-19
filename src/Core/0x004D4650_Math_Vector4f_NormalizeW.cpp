#include <xmmintrin.h>
#include <math.h>

namespace Math {
class Vector4f {
public:
    float x;
    float y;
    float z;
    float w;
    Vector4f* NormalizeW();
};
}

// FUNCTION: 0x004D4650
Math::Vector4f* Math::Vector4f::NormalizeW() {
    float s = (-fabsf(w) >= 0.0f) ? 1.0f : w;
    float r = 1.0f / s;
    __declspec(align(16)) float t[4];
    t[0] = r;
    t[1] = r;
    t[2] = r;
    t[3] = r;
    __m128 b = _mm_load_ps(t);
    __m128 v = _mm_load_ps(&x);
    v = _mm_mul_ps(v, b);
    _mm_store_ps(&x, v);
    return this;
}
