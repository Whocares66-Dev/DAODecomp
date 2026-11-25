#include "CameraRig.h"
#include "Math/Vector4f.h"


// FUNCTION: 0x006C3180
void CameraRig::UpdateTacticalCollision()
{
    if (!IsSphereClear(&rawPosition, false)) {
        FlagControllerBlocked();
    }
}
