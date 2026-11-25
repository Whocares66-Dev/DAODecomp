// Candidate for 0x006C4410 CameraRig::ClearBehaviours. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

#include "CameraRig.h"

// FUNCTION: 0x006C4410
void CameraRig::ClearBehaviours()
{
    ReleaseAllBehaviours();
    pitchRate = 0.0f;
    yawRate = 0.0f;
    zoom = 0.0f;
    measuredRadius = 0.0f;
}
