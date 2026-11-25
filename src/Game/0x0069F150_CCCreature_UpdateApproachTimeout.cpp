// Candidate for 0x0069F150 CCCreature::UpdateApproachTimeout. Check: python tools/daocheck.py <this file>

#include "CCCreature.h"


// FUNCTION: 0x0069F150
bool CCCreature::UpdateApproachTimeout()
{
    bool active = approachTimer > 0;
    approachTimerActive = active;
    return !active;
}
