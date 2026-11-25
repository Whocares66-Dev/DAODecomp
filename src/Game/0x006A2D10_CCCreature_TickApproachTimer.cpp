#include "CCCreature.h"
#include "ObjectTimer.h"

// FUNCTION: 0x006A2D10
void CCCreature::TickApproachTimer()
{
    if (approachTimerActive) {
        approachTimer -= objectTimer->unk8;
    }
}