#include <dao_x87.h>

namespace Math {
class Matrix4x4f {
public:
    Matrix4x4f();
    Matrix4x4f Multiply3x3(const Matrix4x4f& other) const;
    void RotateY(float degrees);
    float v[16];
};
}

// FUNCTION: 0x00A569B0
void Math::Matrix4x4f::RotateY(float degrees)
{
    Matrix4x4f m;
    float s, c;
    DAO_SinCos(degrees / 57.295780181884766, &s, &c);
    m.v[0] = c;
    m.v[1] = 0.0f;
    m.v[2] = -s;
    m.v[4] = 0.0f;
    m.v[5] = 1.0f;
    m.v[6] = 0.0f;
    m.v[8] = s;
    m.v[9] = 0.0f;
    m.v[10] = c;
    *this = m.Multiply3x3(*this);
}
