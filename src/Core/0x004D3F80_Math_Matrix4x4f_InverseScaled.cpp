#include <xmmintrin.h>

namespace Math {
class __declspec(align(16)) Vector4f {
public:
    __m128 v;
};

class __declspec(align(16)) Matrix4x4f {
public:
    __forceinline Matrix4x4f& operator=(const Matrix4x4f& src) {
        row0.v = src.row0.v;
        row1.v = src.row1.v;
        row2.v = src.row2.v;
        row3.v = src.row3.v;
        return *this;
    }
    Matrix4x4f* InverseRigid(Matrix4x4f* out);
    float* InverseScaled(float* out, float* scale);
    Vector4f row0;
    Vector4f row1;
    Vector4f row2;
    Vector4f row3;
};
}

// FUNCTION: 0x004D3F80
float* Math::Matrix4x4f::InverseScaled(float* out, float* scale)
{
    int tmp[16];
    float sx = 1.0f / scale[0];
    float sy = 1.0f / scale[1];
    float sz = 1.0f / scale[2];
    for (int i = 0; i < 4; ++i)
        ((__m128*)out)[i] = ((const __m128*)this)[i];
    out[0] = out[0] * sx;
    out[5] = out[5] * sy;
    out[10] = sz * out[10];
    Matrix4x4f* r = ((Matrix4x4f*)out)->InverseRigid((Matrix4x4f*)tmp);
    for (int i = 0; i < 4; ++i)
        ((__m128*)out)[i] = ((const __m128*)r)[i];
    out[0] = out[0] * sx;
    out[5] = out[5] * sy;
    out[10] = out[10] * sz;
    out[3] = out[3] * sx;
    out[7] = out[7] * sy;
    out[11] = out[11] * sz;
    return out;
}
