#include <xmmintrin.h>

namespace Math {
class __declspec(align(16)) Vector4f {
public:
    union {
        __m128 v;
        struct { float x, y, z, w; };
    };
};

class __declspec(align(16)) Matrix4x4f {
public:
    Matrix4x4f() {}
    Matrix4x4f(const Matrix4x4f& src) { *this = src; }
    Matrix4x4f& operator=(const Matrix4x4f& src) {
        row0.v = src.row0.v;
        row1.v = src.row1.v;
        row2.v = src.row2.v;
        row3.v = src.row3.v;
        return *this;
    }
    static const Matrix4x4f& GetIdentity();
    static Matrix4x4f TranslationFromVector4(const Vector4f& v);
    Vector4f row0;
    Vector4f row1;
    Vector4f row2;
    Vector4f row3;
};
}

// FUNCTION: 0x004D3B80
Math::Matrix4x4f Math::Matrix4x4f::TranslationFromVector4(const Vector4f& v)
{
    Matrix4x4f m;
    m = GetIdentity();
    float* f = &m.row0.x;
    f[3] = v.x / v.w;
    f[7] = v.y / v.w;
    f[11] = v.z / v.w;
    return m;
}
