#include "Math/Matrix4x4f.h"
#include <xmmintrin.h>



namespace Physics {
void* __cdecl FromNxMat34(void* outMatrix, void* nxMat34);
}

// FUNCTION: 0x00837B70
void* __cdecl Physics::FromNxMat34(void* outMatrix, void* nxMat34)
{
    Math::Matrix4x4f* id = (Math::Matrix4x4f *)(Math::Matrix4x4f::GetIdentity());
    Math::Matrix4x4f* __restrict out = (Math::Matrix4x4f*)outMatrix;
    float* __restrict src = (float*)nxMat34;
    float* dst = (float*)outMatrix;
    out->row[0] = id->row[0];
    out->row[1] = id->row[1];
    out->row[2] = id->row[2];
    out->row[3] = id->row[3];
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
