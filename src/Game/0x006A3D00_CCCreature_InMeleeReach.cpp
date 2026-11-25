#include "CCCreature.h"
#include <xmmintrin.h>
#include <math.h>

namespace SubActions {
bool WithinBand(const Math::Vector4f* a, const Math::Vector4f* b, float p3, float p4);  // 0x007A3090 (no header yet; the caller tests al)
}

// FUNCTION: 0x006A3D00
int CCCreature::InMeleeReach(CCCreature *other, Math::Vector4f *param_2)
{
    float fVar3 = (float)(CCObject::PersonalSpaces((int*)other, (int*)this) + (double)1.2f);
    __m128 d = _mm_sub_ps(other->position.v, position.v);
    float d2 = (d.m128_f32[1] * d.m128_f32[1] + d.m128_f32[0] * d.m128_f32[0]) + d.m128_f32[2] * d.m128_f32[2];
    float dist = sqrtf(d2);
    if (dist <= fVar3)
    {
        if (SubActions::WithinBand(&other->position, param_2, 1.2f, 0.0f))
        {
            return 1;
        }
    }
    return 0;
}