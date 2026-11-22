// Candidate for 0x006A3C50 CCCreature::StartRootMotionLunge.

#include <xmmintrin.h>
#include "EffectsHolder.h"

// This header bundles a second set of base declarations.
namespace effects_interface {
#include "SEffectsHolder.h"
}
class AnimBase {
public:
    int pad0[0xD0 / 4];
    __m128 rootMotionTargetPosition;  // 0xD0
    int unkE0;                        // 0xE0
    int unkE4;                        // 0xE4
    unsigned char unkE8;              // 0xE8
    unsigned char unkE9;              // 0xE9
    unsigned char unkEA;              // 0xEA
};

class CCCreature {
public:
    int pad0[0x70 / 4];      // 0x000 - 0x06F
    EffectsHolder effects;  // 0x070
    void StartRootMotionLunge(__m128* pos);
};

// FUNCTION: 0x006A3C50
void CCCreature::StartRootMotionLunge(__m128* pos)
{
    if ((effects.GetEffectsFlags() & 1) == 0)
    {
        AnimBase* anim = reinterpret_cast<AnimBase*>(reinterpret_cast<effects_interface::SEffectsHolder*>(&effects)->GetAnimation());
        if (anim != 0)
        {
            anim->unkE8 = 0;
            anim->unkE9 = 0;
            anim->unkEA = 1;
            anim->rootMotionTargetPosition = *pos;
            anim->unkE8 = 1;
            anim->unkE4 = 0x1f4;
        }
    }
}


