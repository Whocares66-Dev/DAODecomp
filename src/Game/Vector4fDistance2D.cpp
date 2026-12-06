// Vector3::Length2D (0x00679FB0) and Math::Vector4f::Distance2D (0x0067A000),
// split from src/Game/CProjectileManager.cpp (GOG boundary: immediately after
// CProjectileManager.obj at 0x00679EA0, immediately before CCArea.obj at 0x0067A050).

#include "PCH/GamePCH.h"
#include "Math/Vector3.h"
#include "Math/Vector4f.h"
#include <math.h>
#include <xmmintrin.h>

// FUNCTION: 0x00679FB0
float Vector3::Length2D(float *v)
{
    __declspec(align(16)) Vector3 t(v[0], v[1], 0.0f);
    return sqrtf(t.Dot(t));
}

// FUNCTION: 0x0067A000
float Math::Vector4f::Distance2D(const Vector4f *a, const Vector4f *b)
{
    __m128 va = _mm_load_ps(&a->x);
    __m128 vb = _mm_load_ps(&b->x);
    __m128 d = _mm_sub_ps(va, vb);
    __declspec(align(16)) float r[4];
    _mm_store_ps(r, d);
    float zero = 0.0f;
    float s = (r[0] * r[0] + r[1] * r[1]) + zero * zero;
    return (float)sqrt(s);
}
