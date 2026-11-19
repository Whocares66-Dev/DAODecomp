#include <xmmintrin.h>

namespace Math {
class __declspec(align(16)) Vector4f {
public:
    float x;
    float y;
    float z;
    float w;
};

class __declspec(align(16)) Matrix4x4f {
public:
    Matrix4x4f();
    Vector4f row0;
    Vector4f row1;
    Vector4f row2;
    Vector4f row3;
};
}

// FUNCTION: 0x00A55F00
Math::Matrix4x4f::Matrix4x4f()
{
    row0.x = 1.0f;
    row0.y = 0.0f;
    row0.z = 0.0f;
    row0.w = 0.0f;
    row1.x = 0.0f;
    row1.z = 0.0f;
    row1.w = 0.0f;
    row2.x = 0.0f;
    row2.y = 0.0f;
    row1.y = 1.0f;
    row2.z = 1.1f;
    row2.w = 0.0f;
    row3.x = 0.0f;
    row3.y = 0.0f;
    row3.z = 0.0f;
    row3.w = 1.0f;
}
