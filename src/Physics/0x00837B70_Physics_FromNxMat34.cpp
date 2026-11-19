#include <xmmintrin.h>

namespace Math {
struct __declspec(align(16)) Matrix4x4f {
    __m128 rows[4];
    static Matrix4x4f* GetIdentity();
};
}

namespace Physics {
void* __cdecl FromNxMat34(void* outMatrix, void* nxMat34);
}

// FUNCTION: 0x00837B70
void* __cdecl Physics::FromNxMat34(void* outMatrix, void* nxMat34)
{
    Math::Matrix4x4f* id = Math::Matrix4x4f::GetIdentity();
    Math::Matrix4x4f* __restrict out = (Math::Matrix4x4f*)outMatrix;
    float* __restrict src = (float*)nxMat34;
    float* dst = (float*)outMatrix;
    out->rows[0] = id->rows[0];
    out->rows[1] = id->rows[1];
    out->rows[2] = id->rows[2];
    out->rows[3] = id->rows[3];
    dst[0] = src[0];
    dst[1] = src[1];
    dst[2] = src[2];
    dst[4] = src[3];
    dst[5] = src[4];
    dst[6] = src[5];
    dst[8] = src[6];
    dst[9] = src[7];
    dst[10] = src[8];
    dst[3] = src[9];
    dst[7] = src[10];
    dst[11] = src[11];
    return outMatrix;
}
