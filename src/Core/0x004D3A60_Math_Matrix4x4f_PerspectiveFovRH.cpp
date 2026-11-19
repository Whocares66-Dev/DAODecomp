#include <string.h>
#include <math.h>

namespace Math {
class Matrix4x4f {
public:
    static float* __cdecl PerspectiveFovRH(float* out, float fovY, float aspect, float zn, float zf);
    float v[16];
};
}

// FUNCTION: 0x004D3A60
float* __cdecl Math::Matrix4x4f::PerspectiveFovRH(float* out, float fovY, float aspect, float zn, float zf)
{
    fovY = (float)(fovY * 0.5);
    fovY = (float)tan(fovY);
    float cot = 1.0f / fovY;
    memset(out, 0, 0x40);
    out[0] = cot / aspect;
    out[5] = cot;
    out[10] = zf / (zn - zf);
    out[14] = -1.0f;
    out[11] = (zn * zf) / (zn - zf);
    return out;
}
