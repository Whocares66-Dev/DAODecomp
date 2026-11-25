#include "CameraControllerBase.h"
#include <math.h>


// FUNCTION: 0x007EE750
float CameraControllerBase::GetZoomRange()
{
    float a = fabsf(zoomLeast);
    return a + fabsf(zoomMost);
}
