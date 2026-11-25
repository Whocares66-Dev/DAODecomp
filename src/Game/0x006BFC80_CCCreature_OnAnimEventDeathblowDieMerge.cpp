// Candidate for 0x006BFC80 CCCreature::OnAnimEventDeathblowDieMerge.

#include "CCCreature.h"

// FUNCTION: 0x006BFC80
bool CCCreature::OnAnimEventDeathblowDieMerge(void* animEvent)
{
    int anim = GetKillerDeathAnimation();
    if (anim != 0)
    {
        ResetRootMotion();
        Play(anim, 1.0f, -1.0f, 0);
        return true;
    }
    return false;
}
