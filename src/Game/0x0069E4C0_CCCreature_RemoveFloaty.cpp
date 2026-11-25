// Candidate for 0x0069E4C0 CCCreature::RemoveFloaty.

#include "CCCreature.h"
#include "FloatyLayer.h"

// FUNCTION: 0x0069E4C0
void CCCreature::RemoveFloaty()
{
    if (offscreenIndicatorFloaty != 0)
    {
        FloatyLayer::Get()->RemoveFloaty(offscreenIndicatorFloaty);
        offscreenIndicatorFloaty = 0;
    }
}
