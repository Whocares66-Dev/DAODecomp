#include <xmmintrin.h>

namespace Math {
class __declspec(align(16)) Vector4f {
public:
    __m128 v;
};

class __declspec(align(16)) Matrix4x4f {
public:
    Matrix4x4f* Transpose(Matrix4x4f* out);
    Vector4f row0;
    Vector4f row1;
    Vector4f row2;
    Vector4f row3;
};
}

struct __declspec(align(16)) V3 { float x, y, z; };
// FUNCTION: 0x004D37E0
Math::Matrix4x4f* Math::Matrix4x4f::Transpose(Matrix4x4f* out)
{
    float* s = (float*)this + 8;
    float* d = (float*)out + 2;
    int i = 4;
    V3 t;
    volatile float* pt = &t.x;
    (void)pt;
    while (i != 0) {
        d[-2] = s[-8];
        d[-1] = s[-4];
        d[0] = s[0];
        d[1] = s[4];
        d += 4;
        s += 1;
        --i;
    }
    return out;
}
