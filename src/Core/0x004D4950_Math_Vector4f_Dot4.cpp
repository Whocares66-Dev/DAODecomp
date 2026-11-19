#include <xmmintrin.h>

namespace Math {
class Vector4f {
public:
    float x;
    float y;
    float z;
    float w;
    static float __cdecl Dot4(void* a, void* b);
};
}

// FUNCTION: 0x004D4950
float __cdecl Math::Vector4f::Dot4(void* a, void* b)
{
    __m128 m = _mm_mul_ps(*(__m128*)a, *(__m128*)b);
    return m.m128_f32[0] + m.m128_f32[1] + m.m128_f32[2] + m.m128_f32[3];
}
