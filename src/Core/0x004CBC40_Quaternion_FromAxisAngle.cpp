#include <dao_x87.h>

class Quaternion {
public:
    float x;
    float y;
    float z;
    float w;
    Quaternion* FromAxisAngle(const float* axis, float angle);
};

// FUNCTION: 0x004CBC40
Quaternion* Quaternion::FromAxisAngle(const float* axis, float angle)
{
    float s;
    float* cp = &angle;
    float* sp = &s;
    DAO_SinCos(angle * 0.5, sp, cp);
    w = angle;
    x = axis[0] * s;
    y = axis[1] * s;
    z = axis[2] * s;
    return this;
}
