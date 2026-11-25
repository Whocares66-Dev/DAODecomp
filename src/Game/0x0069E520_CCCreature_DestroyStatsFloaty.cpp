// Candidate for 0x0069E520 CCCreature::DestroyStatsFloaty.

#include "CCCreature.h"
#include "FloatyLayer.h"

// FUNCTION: 0x0069E520
void CCCreature::DestroyStatsFloaty()
{
    if (statsFloaty != 0)
    {
        FloatyLayer::Get()->RemoveFloaty(statsFloaty);
        statsFloaty = 0;
    }
}
