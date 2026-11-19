// Candidate for 0x0074FBC0 CCPlaceable::SnapToCurrentState. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

#include <CCPlaceable.h>

// FUNCTION: 0x0074FBC0
void CCPlaceable::SnapToCurrentState()
{
    ForScript_SetPlaceableState(state, 1);
}
