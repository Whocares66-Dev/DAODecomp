#include <xmmintrin.h>

namespace Math {
class __declspec(align(16)) Matrix4x4f {
public:
    static Matrix4x4f* __cdecl Multiply(Matrix4x4f* out, Matrix4x4f* a, Matrix4x4f* b);
    __m128 row0;
    __m128 row1;
    __m128 row2;
    __m128 row3;
};
}

// FUNCTION: 0x00451B60
Math::Matrix4x4f* __cdecl Math::Matrix4x4f::Multiply(Matrix4x4f* out, Matrix4x4f* a, Matrix4x4f* b)
{
    int d = (int)out - (int)a;
    const __m128* pa = (const __m128*)a;
    const __m128* pb = (const __m128*)b;
    for (int i = 0; i < 4; ++i) {
        __m128* po = (__m128*)((char*)out + ((char*)pa - (char*)a));
        *po = _mm_mul_ps(_mm_shuffle_ps(*pa, *pa, 0x00), pb[0]);
        *po = _mm_add_ps(_mm_mul_ps(_mm_shuffle_ps(*pa, *pa, 0x55), pb[1]), *po);
        *po = _mm_add_ps(_mm_mul_ps(_mm_shuffle_ps(*pa, *pa, 0xaa), pb[2]), *po);
        *po = _mm_add_ps(_mm_mul_ps(_mm_shuffle_ps(*pa, *pa, 0xff), pb[3]), *po);
        pa = pa + 1;
    }
    return out;
}
