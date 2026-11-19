#include <xmmintrin.h>

namespace Math {
class __declspec(align(16)) Matrix4x4f {
public:
    __m128 row0;
    __m128 row1;
    __m128 row2;
    __m128 row3;
    static void __cdecl MultiplyVector4(float* out, float* matrix, float* v);
};
}

struct Lanes4 {
    float x, y, z, w;
};

// FUNCTION: 0x004D3730
void __cdecl Math::Matrix4x4f::MultiplyVector4(float* out, float* matrix, float* v)
{
    out[0] = 0.0f;
    out[1] = 0.0f;
    out[2] = 0.0f;
    out[3] = 1.0f;
    union { __m128 m; Lanes4 l; } p;
    p.m = _mm_mul_ps(_mm_load_ps(matrix), _mm_load_ps(v));
    out[0] = p.l.x + p.l.y + p.l.z + p.l.w;
    p.m = _mm_mul_ps(_mm_load_ps(matrix + 4), _mm_load_ps(v));
    out[1] = p.l.x + p.l.y + p.l.z + p.l.w;
    p.m = _mm_mul_ps(_mm_load_ps(matrix + 8), _mm_load_ps(v));
    out[2] = p.l.x + p.l.y + p.l.z + p.l.w;
    p.m = _mm_mul_ps(_mm_load_ps(matrix + 12), _mm_load_ps(v));
    out[3] = p.l.x + p.l.y + p.l.z + p.l.w;
}
