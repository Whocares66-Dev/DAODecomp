#include <xmmintrin.h>

namespace Math {
class __declspec(align(16)) Vector4f {
public:
    __m128 v;
};

class __declspec(align(16)) Matrix4x4f {
public:
    Matrix4x4f& operator=(const Matrix4x4f& src);
    Vector4f row0;
    Vector4f row1;
    Vector4f row2;
    Vector4f row3;
};
}

// FUNCTION: 0x00451B30
Math::Matrix4x4f& Math::Matrix4x4f::operator=(const Matrix4x4f& src)
{
    row0.v = src.row0.v;
    row1.v = src.row1.v;
    row2.v = src.row2.v;
    row3.v = src.row3.v;
    return *this;
}
