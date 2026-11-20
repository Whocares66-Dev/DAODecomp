#include <xmmintrin.h>

namespace Math {
class __declspec(align(16)) Matrix4x4f {
public:
    float m[16];
    Matrix4x4f() {}
    __forceinline Matrix4x4f& operator=(const Matrix4x4f& o) {
        *(__m128*)&m[0] = *(const __m128*)&o.m[0];
        *(__m128*)&m[4] = *(const __m128*)&o.m[4];
        *(__m128*)&m[8] = *(const __m128*)&o.m[8];
        *(__m128*)&m[12] = *(const __m128*)&o.m[12];
        return *this;
    }
    static void* __cdecl GetIdentity();
    static float* __cdecl FromScale(float* out, float* scale);
};
}

// FUNCTION: 0x004D3AE0
float* __cdecl Math::Matrix4x4f::FromScale(float* out, float* scale)
{
    Matrix4x4f* id = (Matrix4x4f*)GetIdentity();
    *(Matrix4x4f*)out = *id;
    out[0] = scale[0];
    out[5] = scale[1];
    out[10] = scale[2];
    return out;
}
