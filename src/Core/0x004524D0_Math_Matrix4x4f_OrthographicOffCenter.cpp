#include <xmmintrin.h>

namespace Math {
class __declspec(align(16)) Matrix4x4f {
public:
    static void* __cdecl GetIdentity();
    static void __cdecl OrthographicOffCenter(float* out, float left, float right, float bottom, float top, float zNear, float zFar);
    __m128 row0;
    __m128 row1;
    __m128 row2;
    __m128 row3;
};
}

// FUNCTION: 0x004524D0
void __cdecl Math::Matrix4x4f::OrthographicOffCenter(float* out, float left, float right, float bottom, float top, float zNear, float zFar)
{
    float* id = (float*)GetIdentity();
    *(__m128*)&out[0] = *(__m128*)&id[0];
    *(__m128*)&out[4] = *(__m128*)&id[4];
    *(__m128*)&out[8] = *(__m128*)&id[8];
    *(__m128*)&out[12] = *(__m128*)&id[12];
    out[0] = (float)(2.0 / (right - left));
    out[5] = (float)(2.0 / (bottom - top));
    out[10] = (float)(1.0 / (zFar - zNear));
    out[3] = (float)-((left + right) / (right - left));
    out[7] = (float)-((top + bottom) / (bottom - top));
    out[11] = (float)(-zNear / (zFar - zNear));
    out[15] = 1.0f;
}
