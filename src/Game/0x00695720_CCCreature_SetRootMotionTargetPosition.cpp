// Candidate for 0x00695720 CCCreature::SetRootMotionTargetPosition.

#include <xmmintrin.h>
#include "SEffectsHolder.h"  // verified class header (tools/adopt.py)

class AnimBase {
public:
    int pad0[0xD0 / 4];
    __m128 rootMotionTargetPosition;  // 0xD0
    int unkE0;                        // 0xE0
    int unkE4;                        // 0xE4
    unsigned char easePositionFlag;   // 0xE8
};

class CCCreature {
public:
    int pad0[0x70 / 4];      // 0x000 - 0x06F
    int effects;            // 0x070: SEffectsHolder subobject vptr
    void SetRootMotionTargetPosition(__m128* pos);
};

// FUNCTION: 0x00695720
void CCCreature::SetRootMotionTargetPosition(__m128* pos)
{
    AnimBase* anim = reinterpret_cast<AnimBase*>(reinterpret_cast<SEffectsHolder*>(&effects)->GetAnimation());
    if (anim != 0)
    {
        anim->rootMotionTargetPosition = *pos;
        anim->easePositionFlag = 1;
    }
}
