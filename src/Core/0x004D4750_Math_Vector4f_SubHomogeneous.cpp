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
    static void* __cdecl SubHomogeneous(void* out, void* a, void* b);
};
}

// callee body (0x004D4650, matched elsewhere)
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

// FUNCTION: 0x004D4750
void* __cdecl Math::Vector4f::SubHomogeneous(void* out, void* a, void* b) {
    Math::Vector4f* o = (Math::Vector4f*)out;
    float* fa = (float*)a;
    float* fb = (float*)b;
    o->x = fa[0];
    o->y = fa[1];
    o->z = fa[2];
    o->w = fa[3];
    __declspec(align(16)) Math::Vector4f tmp;
    tmp.x = fb[0];
    tmp.y = fb[1];
    tmp.z = fb[2];
    tmp.w = fb[3];
    o->NormalizeW();
    tmp.NormalizeW();
    float m = (o->w > tmp.w) ? o->w : tmp.w;
    *(__m128*)o = _mm_sub_ps(*(__m128*)o, *(__m128*)&tmp);
    o->w = m;
    return out;
}
