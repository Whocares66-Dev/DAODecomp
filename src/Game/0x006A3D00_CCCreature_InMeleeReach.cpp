#include <xmmintrin.h>
#include <math.h>

class CCCreature;

struct Vec4f {
    float x, y, z, w;
};

class CCObject {
public:
    static float PersonalSpaces(int* param_1, int* param_2);
};

class SubActions {
public:
    static bool WithinBand(Vec4f* a, Vec4f* b, float p3, float p4);
};

class CCCreature {
public:
    char pad0[0x120];
    float position[4];            // 0x120
    int InMeleeReach(CCCreature* other, Vec4f* param_2);
};

// FUNCTION: 0x006A3D00
int CCCreature::InMeleeReach(CCCreature* other, Vec4f* param_2)
{
    float fVar3 = (float)(CCObject::PersonalSpaces((int*)other, (int*)this) + (double)1.2f);
    __m128 d = _mm_sub_ps(_mm_load_ps(other->position), _mm_load_ps(position));
    float d2 = (d.m128_f32[1] * d.m128_f32[1] + d.m128_f32[0] * d.m128_f32[0]) + d.m128_f32[2] * d.m128_f32[2];
    float dist = sqrtf(d2);
    if (dist <= fVar3)
    {
        if (SubActions::WithinBand((Vec4f*)other->position, param_2, 1.2f, 0.0f))
        {
            return 1;
        }
    }
    return 0;
}
