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
    static void* __cdecl AddHomogeneous(void* out, void* a, void* b);
};
}

// (callee body, matched in src/Core/0x004D4650_Math_Vector4f_NormalizeW.cpp)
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

// FUNCTION: 0x004D46C0
void* __cdecl Math::Vector4f::AddHomogeneous(void* out, void* a, void* b) {
    Math::Vector4f* o = (Math::Vector4f*)out;
    Math::Vector4f* pa = (Math::Vector4f*)a;
    Math::Vector4f* pb = (Math::Vector4f*)b;
    __declspec(align(16)) Math::Vector4f tmp;
    o->x = pa->x;
    o->y = pa->y;
    o->z = pa->z;
    o->w = pa->w;
    tmp.x = pb->x;
    tmp.y = pb->y;
    tmp.z = pb->z;
    tmp.w = pb->w;
    o->NormalizeW();
    tmp.NormalizeW();
    float m = (o->w > tmp.w) ? o->w : tmp.w;
    __m128 v = _mm_add_ps(_mm_load_ps(&o->x), _mm_load_ps(&tmp.x));
    _mm_store_ps(&o->x, v);
    o->w = m;
    return out;
}
