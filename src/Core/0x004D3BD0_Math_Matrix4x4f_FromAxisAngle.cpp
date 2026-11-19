#include <dao_x87.h>

namespace Math {
class Matrix4x4f {
public:
    static float* __cdecl FromAxisAngle(float* out, float* axis, float angle);
};
}

// FUNCTION: 0x004D3BD0
float* __cdecl Math::Matrix4x4f::FromAxisAngle(float* out, float* axis, float angle)
{
    float s;
    float c;
    DAO_SinCos(angle, &s, &c);
    float t = 1.0f - c;
    float x = axis[0];
    float y = axis[1];
    float z = axis[2];
    out[0] = (float)(c + t * (float)(x * x));
    double xyt = (double)(y * (t * x));
    double zs = (double)(z * s);
    out[4] = (float)(xyt + zs);
    double xzt = (double)(z * (t * x));
    double ys = (double)(y * s);
    out[8] = (float)(xzt - ys);
    out[12] = 0.0f;
    out[1] = (float)(xyt - zs);
    out[5] = (float)(c + t * (float)(y * y));
    out[9] = (float)(x * s + y * t * z);
    out[13] = 0.0f;
    out[2] = (float)(xzt + ys);
    out[6] = (float)(y * t * z - x * s);
    out[10] = (float)(c + t * (float)(z * z));
    out[14] = 0.0f;
    out[3] = 0.0f;
    out[7] = 0.0f;
    out[11] = 0.0f;
    out[15] = 1.0f;
    return out;
}
