// Candidate for 0x006A3CD0 CCCreature::ClearRootMotionFlags.

#include "SEffectsHolder.h"  // verified class header (tools/adopt.py)
class AnimBase {
public:
    int pad0[0xE4 / 4];
    int unkE4;                   // 0xE4
    unsigned char unkE8;         // 0xE8
    unsigned char unkE9;         // 0xE9
    unsigned char unkEA;         // 0xEA
};

class CCCreature {
public:
    int pad0[0x70 / 4];      // 0x000 - 0x06F
    int effects[sizeof(SEffectsHolder) / sizeof(int)];  // 0x070
    void ClearRootMotionFlags();
};

// FUNCTION: 0x006A3CD0
void CCCreature::ClearRootMotionFlags()
{
    AnimBase* anim = reinterpret_cast<AnimBase*>(reinterpret_cast<SEffectsHolder*>(effects)->GetAnimation());
    if (anim != 0)
    {
        anim->unkE8 = 0;
        anim->unkE9 = 0;
        anim->unkEA = 0;
        anim->unkE4 = 0;
    }
}
