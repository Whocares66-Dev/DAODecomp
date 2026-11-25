// Candidate for 0x0076EF50 CameraControllerExplore::IsTacticalCamera. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

#include "CameraControllerExplore.h"

// FUNCTION: 0x0076EF50
bool CameraControllerExplore::IsTacticalCamera()
{
    return tacticalViewFlag == 1;
}
