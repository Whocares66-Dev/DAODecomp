#include "CCPlaceable.h"
// Candidate for 0x00750F90 CCPlaceable::IsUsableNow. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

// keeps its own CCPlaceable: C2065 'field_0x42C' : undeclared identifier

// FUNCTION: 0x00750F90
bool CCPlaceable::IsUsableNow()
{
    return (stateAnimationPlaying == 0) & interactive;
}
