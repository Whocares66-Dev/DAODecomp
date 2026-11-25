// Candidate for 0x0069EE60 CCCreature::MarkPlacementDirty.

#include "CCCreature.h"


// FUNCTION: 0x0069EE60
void CCCreature::MarkPlacementDirty(bool applyAtOnce)
{
    placementDirty = 1;
    this->applyAtOnce = applyAtOnce;
}
