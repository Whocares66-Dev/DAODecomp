// Candidate for 0x004D3360 Math::Matrix4x4f::operator=. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

#include <string.h>

namespace Math {
class Matrix4x4f {
public:
    Matrix4x4f& operator=(const float* src);
    float v[16];
};
}

// FUNCTION: 0x004D3360
Math::Matrix4x4f& Math::Matrix4x4f::operator=(const float* src)
{
    struct Mat4 { float m[16]; };
    *reinterpret_cast<Mat4*>(this) = *reinterpret_cast<const Mat4*>(src);
    return *this;
}
