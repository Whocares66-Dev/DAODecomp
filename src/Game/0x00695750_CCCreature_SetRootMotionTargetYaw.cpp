// Candidate for 0x00695750 CCCreature::SetRootMotionTargetYaw.

#include "SEffectsHolder.h"  // verified class header (tools/adopt.py)
class AnimBase {
public:
    int pad0[0xE0 / 4];
    float rootMotionTargetYaw;   // 0xE0
    int unkE4;                   // 0xE4
    unsigned char unkE8;         // 0xE8
    unsigned char easeYawFlag;   // 0xE9
};

class CCCreature {
public:
    int pad0[0x70 / 4];      // 0x000 - 0x06F
    int effects[sizeof(SEffectsHolder) / sizeof(int)];  // 0x070, abstract interface storage
    void SetRootMotionTargetYaw(float yaw);
};

// FUNCTION: 0x00695750
void CCCreature::SetRootMotionTargetYaw(float yaw)
{
    AnimBase* anim = (AnimBase*)((SEffectsHolder*)effects)->GetAnimation();
    if (anim != 0)
    {
        anim->easeYawFlag = 1;
        anim->rootMotionTargetYaw = yaw;
    }
}
