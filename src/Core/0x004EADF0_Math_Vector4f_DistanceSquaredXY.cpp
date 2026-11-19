#include <xmmintrin.h>

namespace Math {
class __declspec(align(16)) Vector4f {
public:
    float x;
    float y;
    float z;
    float w;
    static float __cdecl DistanceSquaredXY(float *a, float *b);
};
}

// FUNCTION: 0x004EADF0
float __cdecl Math::Vector4f::DistanceSquaredXY(float *a, float *b)
{
    __m128 va = _mm_load_ps(a);
    __m128 vb = _mm_load_ps(b);
    __m128 d = _mm_sub_ps(va, vb);
    Math::Vector4f t;
    _mm_store_ps(&t.x, d);
    float zz = 0.0f;
    return t.x * t.x + t.y * t.y + zz * zz;
}
