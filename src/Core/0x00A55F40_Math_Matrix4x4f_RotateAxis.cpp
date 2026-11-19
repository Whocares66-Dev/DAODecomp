#include <dao_x87.h>

namespace Math {
class Matrix4x4f {
public:
    float m[16];
    void RotateAxis(float angleDegrees, float x, float y, float z);
};
}

// FUNCTION: 0x00A55F40
void Math::Matrix4x4f::RotateAxis(float angleDegrees, float x, float y, float z)
{
    float c;
    DAO_SinCos((float)(angleDegrees / 57.295780181884766), &angleDegrees, &c);
    float s = angleDegrees;
    float t = (float)(1.0 - c);
    m[0] = t * x * x + c;
    m[1] = t * x * y + s * z;
    m[2] = t * x * z - s * y;
    m[3] = 0.0f;
    m[4] = t * x * y - s * z;
    m[5] = t * y * y + c;
    m[6] = t * y * z + s * x;
    m[7] = 0.0f;
    m[8] = t * x * z + s * y;
    m[9] = t * y * z - s * x;
    m[10] = t * z * z + c;
    m[11] = 0.0f;
    m[12] = 0.0f;
    m[13] = 0.0f;
    m[14] = 0.0f;
    m[15] = 1.0f;
}
