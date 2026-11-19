#include <math.h>

class CameraControllerBase {
public:
    float Zoom();
};

class CameraControllerExplore {
public:
    char pad0[0x64];
    float zoomLeast;
    float zoomMost;
    static float s_closeViewZoom;
    float GetViewBlend(int towardTactical);
};

// FUNCTION: 0x0076EAB0
float CameraControllerExplore::GetViewBlend(int towardTactical)
{
    float result = 0.0f;
    float zoom = ((CameraControllerBase*)this)->Zoom();
    if (towardTactical == 0) {
        if (zoom >= s_closeViewZoom) {
            float a = fabsf(zoomMost - s_closeViewZoom);
            if (a > 0.0f) {
                result = 1.0f - fabsf(zoom - zoomMost) / a;
            }
        }
    } else {
        if (zoom < s_closeViewZoom) {
            float a = fabsf(zoomLeast - s_closeViewZoom);
            if (a > 0.0f) {
                result = 1.0f - fabsf(zoom - zoomLeast) / a;
            }
        }
    }
    return result;
}
