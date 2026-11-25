#include "CameraRig.h"
#include "CameraControllerBase.h"
#include "Math/Vector3.h"



// FUNCTION: 0x007EDC10
void* CameraControllerBase::GetOrbitOffset(void* out)
{
    CameraRig* r = rig;
    Vector3::FromSpherical(out, farRadius, r->measuredYaw, r->measuredPitch);
    return out;
}
