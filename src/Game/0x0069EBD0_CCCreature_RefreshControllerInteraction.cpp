// Candidate for 0x0069EBD0 CCCreature::RefreshControllerInteraction.

#include "CCCreature.h"


// FUNCTION: 0x0069EBD0
void CCCreature::RefreshControllerInteraction()
{
    ApplyControllerInteraction(controllerInteractionCount > 0);
}
