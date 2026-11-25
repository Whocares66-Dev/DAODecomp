// Candidate for 0x006C3260 CameraRig::HasOrbit. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

#include "CameraRig.h"

// FUNCTION: 0x006C3260
bool CameraRig::HasOrbit()
{
    return HasBehaviour(2, 0);
}
