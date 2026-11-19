#include <math.h>
#include <xmmintrin.h>

namespace Math {
class Vector4f {
public:
    float x;
    float y;
    float z;
    float w;
    static float Distance2D(const Vector4f* a, const Vector4f* b);
};
}

// FUNCTION: 0x0067A000
float Math::Vector4f::Distance2D(const Vector4f* a, const Vector4f* b) {
    __m128 va = _mm_load_ps(&a->x);
    __m128 vb = _mm_load_ps(&b->x);
    __m128 d = _mm_sub_ps(va, vb);
    __declspec(align(16)) float r[4];
    _mm_store_ps(r, d);
    float zero = 0.0f;
    float s = (r[0] * r[0] + r[1] * r[1]) + zero * zero;
    return (float)sqrt(s);
}
