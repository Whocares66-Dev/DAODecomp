// Candidate for 0x0069F460 CCCreature::ForScript_EndHeartbeat. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

#include "CCCreature.h"


// FUNCTION: 0x0069F460
void CCCreature::ForScript_EndHeartbeat()
{
    heartbeatPeriod = 0.0f;
    heartbeatTimer = 0.0f;
}
