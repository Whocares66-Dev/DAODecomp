#include <math.h>

class CameraControllerBase {
public:
    char pad0[0x64];
    float zoomLeast;
    float zoomMost;
    float GetZoomRange();
    float NormalizeZoom(float zoom);
};

__declspec(noinline) float CameraControllerBase::GetZoomRange() {
    float a = fabsf(zoomLeast);
    return a + fabsf(zoomMost);
}

// FUNCTION: 0x007EE770
float CameraControllerBase::NormalizeZoom(float zoom) {
    float result = 0.0f;
    float range = GetZoomRange();
    if (range > 0.0f) {
        float a = fabsf(zoomLeast);
        zoom = a + zoom;
        result = zoom / range;
    }
    return result;
}
