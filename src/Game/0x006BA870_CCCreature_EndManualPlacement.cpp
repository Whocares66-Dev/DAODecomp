// Candidate for 0x006BA870 CCCreature::EndManualPlacement.

#include "CCCreature.h"


// FUNCTION: 0x006BA870
void CCCreature::EndManualPlacement()
{
    if (manualPlacement != 0) {
        manualPlacement = 0;
        SnapToGround(false);
    }
}
