#include <xmmintrin.h>

namespace Math {
struct Matrix4x4f {
    __m128 row0;
    __m128 row1;
    __m128 row2;
    __m128 row3;
};
}

namespace Renderer {
struct ICameraInternal {
    int pad0[0x30 / 4];
    unsigned char projectionDirty;
    unsigned char pad31;
    unsigned char pad32;
    unsigned char pad33;
    int pad34[(0x80 - 0x34) / 4];
    Math::Matrix4x4f view;
    float *GetViewMatrix(float *out);
};
}
// FUNCTION: 0x00465AF0
float *Renderer::ICameraInternal::GetViewMatrix(float *out)
{
    __m128 *o = (__m128 *)out;
    __declspec(align(16)) __m128 tmp;
    tmp = view.row0;
    o[0] = tmp;
    tmp = view.row1;
    o[1] = tmp;
    tmp = view.row2;
    o[2] = tmp;
    tmp = view.row3;
    o[3] = tmp;
    return out;
}
