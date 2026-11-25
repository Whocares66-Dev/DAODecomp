// Candidate for 0x0069EBB0 CCCreature::SetControllerInteractionCount. Check: python tools/daocheck.py <this file>

#include "CCCreature.h"

// FUNCTION: 0x0069EBB0
void CCCreature::SetControllerInteractionCount(unsigned char count)
{
    controllerInteractionCount = count;
    ApplyControllerInteraction(count);
}
