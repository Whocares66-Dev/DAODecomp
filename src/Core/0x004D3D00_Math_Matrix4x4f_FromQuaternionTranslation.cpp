#include <xmmintrin.h>

namespace Math {
class __declspec(align(16)) Matrix4x4f {
public:
    static void __cdecl FromQuaternionTranslation(float* out, float* q, float* t);
    __m128 row0;
    __m128 row1;
    __m128 row2;
    __m128 row3;
};
}

// FUNCTION: 0x004D3D00
void __cdecl Math::Matrix4x4f::FromQuaternionTranslation(float* out, float* q, float* t)
{
    float x = q[0];
    float y = q[1];
    float z = q[2];
    float w = q[3];
    float sw = w * w;
    float sx = x * x;
    float sy = y * y;
    float sz = z * z;
    out[0] = (float)(((sx + sw) - sy) - sz);
    double xy2 = x * 2.0 * y;
    double w2 = w * 2.0;
    out[1] = (float)(xy2 - z * w2);
    double yw2 = y * w2;
    double zx2 = x * 2.0 * z;
    out[2] = (float)(zx2 + yw2);
    out[4] = (float)(z * w2 + xy2);
    double wwxx = sw - sx;
    out[5] = (float)((wwxx + sy) - sz);
    double yz2 = (y * 2.0f) * z;
    double xw2 = x * w2;
    out[6] = (float)(yz2 - xw2);
    out[8] = (float)(zx2 - yw2);
    out[9] = (float)(xw2 + yz2);
    out[10] = (float)((wwxx - sy) + sz);
    out[12] = 0.0f;
    out[13] = 0.0f;
    out[14] = 0.0f;
    out[3] = t[0];
    out[7] = t[1];
    out[11] = t[2];
    out[15] = 1.0f;
}
