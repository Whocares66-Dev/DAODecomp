#include "CameraControllerBase.h"

// FUNCTION: 0x007EDBD0
void CameraControllerBase::ApplyZoomDelta(float delta)
{
    if (delta == 0.0f && blocked == 0) {
        return;
    }
    float step = delta * zoomStep;
    zoomSetting = zoomSetting + step;
    OnZoomChanged(step);
}
