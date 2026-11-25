// Candidate for 0x006C3240 CameraRig::IsPositionBlending. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

#include "CameraRig.h"

// FUNCTION: 0x006C3240
bool CameraRig::IsPositionBlending()
{
    return HasBehaviour(0, 0);
}
