#include <xmmintrin.h>

namespace Math {
class Matrix4x4f {
public:
    void GetTranslationDivW(float* out);
    float v[16];
};
}

// FUNCTION: 0x0053CA70
void Math::Matrix4x4f::GetTranslationDivW(float* out)
{
    float w = v[15];
    float r;
    _mm_store_ss(&r, _mm_rcp_ss(_mm_load_ss(&w)));
    float f = (2.0 - r * w) * r;
    out[0] = f * v[3];
    out[1] = v[7] * f;
    out[2] = f * v[11];
}
