// Candidate for 0x007500D0 CCPlaceable::RestoreState. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

#include <CCPlaceable.h>

// FUNCTION: 0x007500D0
void CCPlaceable::RestoreState()
{
    ForScript_SetTrapDetected(trapDetected, 1);
}
