#include <math.h>
#include <xmmintrin.h>

namespace Math {
class VectorUA4f {
public:
    void Set(float x, float y, float z, float w);
};
}

struct __declspec(align(16)) Vec4 {
    float x, y, z, w;
};

struct __declspec(align(16)) Vec3Pad {
    float x, y, z;
    int pad;
};

class Vector3 {
public:
    static Vec4* Normalized(Vec3Pad* out, Vec3Pad* in);
};

namespace SpeedTree {
extern Math::VectorUA4f LightDirection;
extern float LightAzimuth;
extern float LightElevation;
extern float DAT_00C31718;
extern float DAT_00C3171C;
extern float DAT_00C31720;

// FUNCTION: 0x0052D6D0
void SetLightDirection(float* param_1)
{
    Vec3Pad in;
    in.x = param_1[0];
    in.y = param_1[1];
    in.z = param_1[2];
    Vec3Pad out;
    Vec4* n = Vector3::Normalized(&out, &in);
    *(__m128*)&in = *(__m128*)n;
    LightDirection.Set(in.x, in.y, in.z, 1.0f);
    float az = (float)atan2((double)DAT_00C3171C, (double)DAT_00C31718);
    LightAzimuth = az * 57.29582595825195;
    float el = (float)asin((double)DAT_00C31720);
    LightElevation = -el * 57.29582595825195;
}
}
