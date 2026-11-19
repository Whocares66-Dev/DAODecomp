#include <math.h>

class Quaternion {
public:
    float x;
    float y;
    float z;
    float w;
    static float Yaw(Quaternion* q);
};

// FUNCTION: 0x004EE310
float Quaternion::Yaw(Quaternion* q)
{
    float t = (float)((q->x * q->y - q->w * q->z) * -2.0);
    float a = (float)(1.0 - (q->x * q->x + q->z * q->z) * 2.0);
    double r = atan2((double)t, (double)a);
    return (float)((float)r * 57.29582595825195);
}
