#include "CCCreature.h"
#include "AnimBase.h"

// FUNCTION: 0x006A2150
void CCCreature::ResetRootMotion()
{
    AnimBase* anim = GetAnimation();
    if (anim != 0)
    {
        anim->rootMotion.Reset();
    }
}