#include <xmmintrin.h>

extern __m128 g_fogOverrideColor;
extern float g_fogOverrideIntensity;
extern float g_fogOverrideCap;
extern float g_fogOverrideZenith;

namespace Graphics {
    extern bool g_fogOverrideEnabled;

    void SetFogOverride(const void* fog_or_null);
}

// FUNCTION: 0x005389B0
void Graphics::SetFogOverride(const void* fog_or_null)
{
    if (fog_or_null == 0) {
        g_fogOverrideEnabled = false;
        return;
    }
    g_fogOverrideEnabled = true;
    g_fogOverrideColor = *(const __m128*)fog_or_null;
    g_fogOverrideIntensity = ((const float*)fog_or_null)[4];
    g_fogOverrideCap = ((const float*)fog_or_null)[5];
    g_fogOverrideZenith = ((const float*)fog_or_null)[6];
}
