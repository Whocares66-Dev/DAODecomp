#include <xmmintrin.h>

namespace Math {
class Vector4f {
public:
    float x;
    float y;
    float z;
    float w;
    static void* DivideXYZ(void* out, void* v, float s);
};
}

// FUNCTION: 0x004D4820
void* __cdecl Math::Vector4f::DivideXYZ(void* out, void* v, float s) {
    float* o = (float*)out;
    float* p = (float*)v;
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
