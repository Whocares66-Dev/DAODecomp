// Candidate for 0x006AABB0 CCCreature::OnDeathblowAttackEvent.

#include "CCCreature.h"
extern float DAT_00AE2E00;


// FUNCTION: 0x006AABB0
bool CCCreature::OnDeathblowAttackEvent(void* event)
{
    int animId = GetDeathblowAttackAnimationId();
    if (animId != 0)
    {
        ResetRootMotion();
        Play(animId, 1.0f, DAT_00AE2E00, 0);
        return true;
    }
    return false;
}
