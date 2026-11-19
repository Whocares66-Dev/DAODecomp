#include <xmmintrin.h>

namespace Math {
class Vector4f {
public:
    float x;
    float y;
    float z;
    float w;
    static float DistanceSquared(const Vector4f* a, const Vector4f* b);
};
}

// FUNCTION: 0x0045B080
float Math::Vector4f::DistanceSquared(const Vector4f* a, const Vector4f* b) {
    __m128 va = _mm_load_ps(&a->x);
    __m128 vb = _mm_load_ps(&b->x);
    __m128 d = _mm_sub_ps(va, vb);
    __declspec(align(16)) float r[4];
    _mm_store_ps(r, d);
    float s = (r[1] * r[1] + r[0] * r[0]) + r[2] * r[2];
    return s;
}
