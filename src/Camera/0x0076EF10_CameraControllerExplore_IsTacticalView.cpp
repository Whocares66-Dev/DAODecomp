// Candidate for 0x0076EF10 CameraControllerExplore::IsTacticalView. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

#include "CameraControllerExplore.h"

// FUNCTION: 0x0076EF10
bool CameraControllerExplore::IsTacticalView()
{
    return tacticalViewFlag != 0;
}
