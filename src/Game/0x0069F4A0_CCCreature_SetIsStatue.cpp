// Candidate for 0x0069F4A0 CCCreature::SetIsStatue.

#include "CCObject.h"
#include "CCCreature.h"
#include "SEffectsHolder.h"  // verified class header (tools/adopt.py)


// FUNCTION: 0x0069F4A0
void CCCreature::SetIsStatue(bool on)
{
    isStatue = on;
    if (on)
    {
        ForScript_ClearAllCommands(1, 1);
        static_cast<SEffectsHolder*>(this)->SetAnimationPaused(true);
        Play(GetNextAnimation(), 1.0f, -2.0f, 1);
        static_cast<SEffectsHolder*>(this)->SetMovementSpeedMultiplier(0.0f);
        return;
    }
    static_cast<SEffectsHolder*>(this)->SetAnimationPaused(false);
    static_cast<SEffectsHolder*>(this)->SetMovementSpeedMultiplier(1.0f);
}
