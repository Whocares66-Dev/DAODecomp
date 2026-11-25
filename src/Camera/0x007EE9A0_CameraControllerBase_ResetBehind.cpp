// Candidate for 0x007EE9A0 CameraControllerBase::ResetBehind. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

#include "CameraControllerBase.h"

// FUNCTION: 0x007EE9A0
void CameraControllerBase::ResetBehind()
{
    TurnBehind(targetId);
}
