#include <xmmintrin.h>

#include "CSpeedTreeRT.h"
#include "Math/VectorUA4f.h"

namespace SpeedTree
{
Math::VectorUA4f CameraAngles(0.0f, 0.0f, 0.0f, 1.0f); // 0x00C31708

// From src/Rendering/0x0052D810_SpeedTree_UpdateCameraAngles.cpp
// FUNCTION: 0x0052D810
void UpdateCameraAngles()
{
    float azimuth;
    float pitch;
    CSpeedTreeRT::GetCameraAngles(azimuth, pitch);
    if (azimuth < 0.0f)
    {
        azimuth = azimuth + 360.0;
    }
    CameraAngles.x = azimuth * 0.017453279346227646;
    CameraAngles.y = pitch * 0.017453279346227646;
    CameraAngles.z = 0.0f;
    CameraAngles.w = 0.0f;
}
} // namespace SpeedTree
