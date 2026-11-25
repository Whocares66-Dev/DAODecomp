#include "CCCreature.h"
#include "AnimBase.h"

// FUNCTION: 0x006A3CB0
unsigned char CCCreature::IsRootMotionLunging()
{
    AnimBase* anim = GetAnimation();
    if (anim != 0)
    {
        return anim->rootMotion.runWithoutClip;
    }
    return 0;
}