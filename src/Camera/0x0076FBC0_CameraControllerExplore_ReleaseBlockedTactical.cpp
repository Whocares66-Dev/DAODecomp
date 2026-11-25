#include "CameraControllerExplore.h"

// FUNCTION: 0x0076FBC0
void CameraControllerExplore::ReleaseBlockedTactical()
{
    if (tacticalBlocked != 0) {
        if (IsTacticalViewClear(true)) {
            float z = zoomLeast;
            tacticalBlocked = 0;
            zoomSetting = z;
        }
    }
}
