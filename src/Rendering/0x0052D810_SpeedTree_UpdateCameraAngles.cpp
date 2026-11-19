// Candidate for 0x0052D810 SpeedTree::UpdateCameraAngles. Check: python tools/daocheck.py <this file>

class CSpeedTreeRT {
public:
    static void GetCameraAngles(float* azimuth, float* pitch);
};

struct Vector4 {
    float x;
    float y;
    float z;
    float w;
};

namespace SpeedTree {
extern Vector4 CameraAngles;

// FUNCTION: 0x0052D810
void UpdateCameraAngles()
{
    float azimuth;
    float pitch;
    CSpeedTreeRT::GetCameraAngles(&azimuth, &pitch);
    if (azimuth < 0.0f) {
        azimuth = azimuth + 360.0;
    }
    CameraAngles.x = azimuth * 0.017453279346227646;
    CameraAngles.y = pitch * 0.017453279346227646;
    CameraAngles.z = 0.0f;
    CameraAngles.w = 0.0f;
}
}
