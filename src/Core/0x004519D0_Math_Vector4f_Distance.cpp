#include "Math/Vector4f.h"
#include <xmmintrin.h>
#include <math.h>

// FUNCTION: 0x004519D0
float __cdecl Math::Vector4f::Distance(const Vector4f& a, const Vector4f& b) {
    __m128 d = _mm_sub_ps(a.v, b.v);
    float s = (d.m128_f32[1] * d.m128_f32[1] + d.m128_f32[0] * d.m128_f32[0]) + d.m128_f32[2] * d.m128_f32[2];
    return sqrtf(s);
}
