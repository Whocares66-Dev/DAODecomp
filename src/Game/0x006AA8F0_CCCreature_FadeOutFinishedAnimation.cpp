// Candidate for 0x006AA8F0 CCCreature::FadeOutFinishedAnimation.

#include "CCCombatData.h"
#include "CCObject.h"
#include "CCCreature.h"
#include "AnimationEvent.h"  // verified class header (tools/adopt.py)





// FUNCTION: 0x006AA8F0
bool CCCreature::FadeOutFinishedAnimation(void*event)
{
    if (((AnimationEvent*)event)->GetAnimationId() == 0x6d)
    {
        if (!IsInCombat())
        {
            if (!combatData->WeaponsDrawn())
            {
                SetCombatTrees(0);
            }
        }
    }
    return CCObject::FadeOutFinishedAnimation(event);
}
