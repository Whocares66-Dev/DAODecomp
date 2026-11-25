// Candidate for 0x006A0E10 CCCreature::EnableControllerCollision.

#include "CCCreature.h"


// FUNCTION: 0x006A0E10
void CCCreature::EnableControllerCollision()
{
    SetControllerInteractionCount(1);
    EndManualPlacement();
}
