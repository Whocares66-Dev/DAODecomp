#include "Math/Vector4f.h"
#include <xmmintrin.h>

// FUNCTION: 0x004D4820
Math::Vector4f* __cdecl Math::Vector4f::DivideXYZ(Vector4f* out, const Vector4f* v, float s) {
    float* o = &out->x;
    const float* p = &v->x;
    float r = 1.0f / s;
    o[0] = p[0];
    o[1] = p[1];
    o[2] = p[2];
    o[3] = p[3];
    __declspec(align(16)) float t[4];
    t[0] = r;
    t[1] = r;
    t[2] = r;
    t[3] = 1.0f;
    __m128 a = _mm_load_ps(o);
    a = _mm_mul_ps(a, _mm_load_ps(t));
    _mm_store_ps(o, a);
    return out;
}
