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
    Matrix4x4f& operator=(const Matrix4x4f& src) {
        row0.v = src.row0.v;
        row1.v = src.row1.v;
        row2.v = src.row2.v;
        row3.v = src.row3.v;
        return *this;
    }
    static const Matrix4x4f& GetIdentity();
    static float* __cdecl FromTranslation(float* out, float* translation);
    Vector4f row0;
    Vector4f row1;
    Vector4f row2;
    Vector4f row3;
};
}

// FUNCTION: 0x004D3B30
float* __cdecl Math::Matrix4x4f::FromTranslation(float* out, float* translation)
{
    Matrix4x4f* m = (Matrix4x4f*)out;
    *m = GetIdentity();
    out[3] = translation[0];
    out[7] = translation[1];
    out[11] = translation[2];
    return out;
}
