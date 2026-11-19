#include <dao_x87.h>

namespace Math {
class Matrix4x4f {
public:
    Matrix4x4f();
    Matrix4x4f Multiply3x3(const Matrix4x4f& other) const;
    void RotateZ(float degrees);
    float v[16];
};
}

// FUNCTION: 0x00A56A60
void Math::Matrix4x4f::RotateZ(float degrees)
{
    Matrix4x4f m;
    float rad = degrees / 57.295780181884766;
    float s, c;
    DAO_SinCos(rad, &s, &c);
    m.v[0] = c;
    m.v[1] = s;
    m.v[2] = 0.0f;
    m.v[4] = -s;
    m.v[5] = c;
    m.v[6] = 0.0f;
    m.v[8] = 0.0f;
    m.v[9] = 0.0f;
    m.v[10] = 1.0f;
    *this = m.Multiply3x3(*this);
}
