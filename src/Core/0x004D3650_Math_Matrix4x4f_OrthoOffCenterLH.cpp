#include <string.h>

namespace Math {
class Matrix4x4f {
public:
    static float* __cdecl OrthoOffCenterLH(float* out, float l, float r, float b, float t, float zn, float zf);
    float v[16];
};
}

// FUNCTION: 0x004D3650
float* __cdecl Math::Matrix4x4f::OrthoOffCenterLH(float* out, float l, float r, float b, float t, float zn, float zf)
{
    memset(out, 0, 0x40);
    out[0] = 2.0 / (r - l);
    out[5] = 2.0 / (t - b);
    out[10] = 1.0 / (zf - zn);
    out[3] = -((l + r) / (r - l));
    out[7] = -((b + t) / (b - t));
    out[11] = -zn / (zf - zn);
    out[15] = 1.0;
    return out;
}
