#include <dao_x87.h>

class Vector3 {
public:
    float x;
    float y;
    float z;
    static void FromAngle(float* out, float angle);
};

// FUNCTION: 0x004EAE30
void Vector3::FromAngle(float* out, float angle)
{
    float c;
    float t = -angle * 0.017453279346227646;
    DAO_SinCos(t, &angle, &c);
    out[0] = angle;
    out[1] = c;
    out[2] = 0.0f;
}
