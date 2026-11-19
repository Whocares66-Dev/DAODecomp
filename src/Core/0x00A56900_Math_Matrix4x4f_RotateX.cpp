#include <dao_x87.h>

namespace Math {
class Matrix4x4f {
public:
    Matrix4x4f();
    Matrix4x4f Multiply3x3(const Matrix4x4f& other) const;
    void RotateX(float degrees);
    float v[16];
};
}

// FUNCTION: 0x00A56900
void Math::Matrix4x4f::RotateX(float degrees)
{
    Matrix4x4f m;
    float s, c;
    DAO_SinCos(degrees / 57.295780181884766, &s, &c);
    m.v[0] = 1.0f;
    m.v[1] = 0.0f;
    m.v[2] = 0.0f;
    m.v[4] = 0.0f;
    m.v[5] = c;
    m.v[6] = s;
    m.v[8] = 0.0f;
    m.v[9] = -s;
    m.v[10] = c;
    *this = m.Multiply3x3(*this);
}
