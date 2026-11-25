// Candidate for 0x0069EB60 CCCreature::ApplyControllerInteraction.

#include "CCCreature.h"
#include "Physics/PhysicsControllerCapsule.h"

// FUNCTION: 0x0069EB60
void CCCreature::ApplyControllerInteraction(unsigned char flag)
{
    if (physicsController == 0)
    {
        return;
    }
    if (flag && visible != 0)
    {
        physicsController->SetInteraction(0);
        return;
    }
    physicsController->SetInteraction(1);
}
