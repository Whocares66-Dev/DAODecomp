// Candidate for 0x007EE7D0 CameraControllerBase::GetNormalizedZoom. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

#include "CameraControllerBase.h"

// FUNCTION: 0x007EE7D0
float CameraControllerBase::GetNormalizedZoom()
{
    return NormalizeZoom(zoomSetting);
}
