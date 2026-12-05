#include "Math/Vector4f.h"
#include "Math/Float4.h"
#include <xmmintrin.h>
#include <math.h>

#define MIN(a, b) ((a) < (b) ? (a) : (b))
#define MAX(a, b) ((a) > (b) ? (a) : (b))

extern __declspec(selectany) float(__cdecl *const g_emit_Vector4f_Distance)(
    const Math::Vector4f &, const Math::Vector4f &) = &Math::Vector4f::Distance;

// From src/Core/0x004EADF0_Math_Vector4f_DistanceSquaredXY.cpp
// FUNCTION: 0x004EADF0
float __cdecl Math::Vector4f::DistanceSquaredXY(const float *a, const float *b)
{
    __m128 va = _mm_load_ps(a);
    __m128 vb = _mm_load_ps(b);
    __m128 d = _mm_sub_ps(va, vb);
    float zz = 0.0f;
    return d.m128_f32[0] * d.m128_f32[0] + d.m128_f32[1] * d.m128_f32[1] + zz * zz;
}
