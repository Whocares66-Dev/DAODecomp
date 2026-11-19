#include <math.h>

class CameraControllerBase {
public:
    char pad0[0x64];
    float zoomLeast;
    float zoomMost;
    float GetZoomRange();
};

// FUNCTION: 0x007EE750
float CameraControllerBase::GetZoomRange() {
    float a = fabsf(zoomLeast);
    return a + fabsf(zoomMost);
}
