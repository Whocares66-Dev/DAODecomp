// Candidate for 0x007EDBC0 CameraControllerBase::ClearWheelAccumulator. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

#include "CameraControllerBase.h"

// FUNCTION: 0x007EDBC0
void CameraControllerBase::ClearWheelAccumulator()
{
    wheelNotches = 0;
}
