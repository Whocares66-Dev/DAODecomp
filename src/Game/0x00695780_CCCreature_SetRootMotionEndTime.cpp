// Candidate for 0x00695780 CCCreature::SetRootMotionEndTime.

#include "SEffectsHolder.h"  // verified class header (tools/adopt.py)
class AnimBase;

class AnimBase {
public:
    int pad0[0xE4 / 4];
    int rootMotionEndTime;  // 0xE4
};

class CCCreature {
public:
    int pad0[0x70 / 4];      // 0x000 - 0x06F
    int effects[sizeof(SEffectsHolder) / sizeof(int)];  // SEffectsHolder subobject at 0x070
    void SetRootMotionEndTime(int value);
};

// FUNCTION: 0x00695780
void CCCreature::SetRootMotionEndTime(int value)
{
    AnimBase* anim = reinterpret_cast<AnimBase*>(reinterpret_cast<SEffectsHolder*>(effects)->GetAnimation());
    if (anim != 0)
    {
        anim->rootMotionEndTime = value;
    }
}


