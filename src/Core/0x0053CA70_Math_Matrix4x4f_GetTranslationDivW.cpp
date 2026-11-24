#include "../../include/Math/Matrix4x4f.h"

// FUNCTION: 0x0053CA70
void Math::Matrix4x4f::GetTranslationDivW(float* out)
{
    float w = Floats()[15];
    float r;
    _mm_store_ss(&r, _mm_rcp_ss(_mm_load_ss(&w)));
    float f = (2.0 - r * w) * r;
    out[0] = f * Floats()[3];
    out[1] = Floats()[7] * f;
    out[2] = f * Floats()[11];
}
