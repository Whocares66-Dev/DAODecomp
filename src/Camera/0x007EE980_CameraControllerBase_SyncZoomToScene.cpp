// Candidate for 0x007EE980 CameraControllerBase::SyncZoomToScene. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

#include "CameraRig.h"
#include "CameraControllerBase.h"


// FUNCTION: 0x007EE980
void CameraControllerBase::SyncZoomToScene()
{
    rig->SetZoom(GetNormalizedZoom());
}
