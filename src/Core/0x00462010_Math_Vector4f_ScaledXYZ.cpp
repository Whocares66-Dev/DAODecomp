#include <xmmintrin.h>

namespace Math {
class Vector4f {
public:
    float x;
    float y;
    float z;
    float w;
    static float* __cdecl ScaledXYZ(float* out, float* v, float s);
};
}

// FUNCTION: 0x00462010
float* __cdecl Math::Vector4f::ScaledXYZ(float* out, float* v, float s) {
    out[0] = v[0];
    out[1] = v[1];
    out[2] = v[2];
    out[3] = v[3];
    __declspec(align(16)) float t[4];
    t[0] = s;
    t[1] = s;
    t[2] = s;
    t[3] = 1.0f;
    *(__m128*)out = _mm_mul_ps(*(__m128*)out, *(__m128*)t);
    return out;
}
