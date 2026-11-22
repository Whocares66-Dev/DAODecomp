#include <xmmintrin.h>
#include "Math/Matrix4x4f.h"  // verified class header (tools/adopt.py)

namespace Math {

}

extern float g_shadowRangeOverrideSq;
extern int DAT_00c1e790[0x10];

namespace Renderer {
namespace ShadowMaps {

extern int s_shaderBuffer[0x10];
extern float s_farReachSquared;
extern float s_overrideReach;
extern float s_reachWhenOverridden;

struct __declspec(align(16)) Mat4 {
    float m[16];
};

// FUNCTION: 0x00452CB0
void __cdecl ResetMatrices()
{
    Mat4 t;
    __m128* id = (__m128*)Math::Matrix4x4f::GetIdentity();
    *(__m128*)&t.m[0] = id[0];
    *(__m128*)&t.m[4] = id[1];
    *(__m128*)&t.m[8] = id[2];
    float zero = 0.0f;
    t.m[10] = zero;
    *(__m128*)&t.m[12] = id[3];
    *(Mat4*)s_shaderBuffer = t;
    *(Mat4*)DAT_00c1e790 = t;
    if (g_shadowRangeOverrideSq > zero) {
        s_farReachSquared = g_shadowRangeOverrideSq;
        s_reachWhenOverridden = s_overrideReach;
    }
}

}
}
