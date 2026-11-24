#include "Math/Vector4f.h"
#include <xmmintrin.h>

// FUNCTION: 0x004D4950
float __cdecl Math::Vector4f::Dot4(const Vector4f& a, const Vector4f& b)
{
    __m128 m = _mm_mul_ps(a.v, b.v);
    return m.m128_f32[0] + m.m128_f32[1] + m.m128_f32[2] + m.m128_f32[3];
}
