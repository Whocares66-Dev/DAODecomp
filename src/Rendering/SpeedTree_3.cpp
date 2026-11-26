#include <xmmintrin.h>

namespace SpeedTree {
extern __m128 s_lightProbeIrradiance;
}
extern __m128 DAT_00c31750;
extern __m128 DAT_00c31760;
extern __m128 DAT_00c31770;
extern __m128 DAT_00c31780;
extern __m128 DAT_00c31790;
extern __m128 DAT_00c317a0;
extern __m128 DAT_00c317b0;
extern __m128 DAT_00c317c0;
extern __m128 DAT_00c317d0;
extern __m128 DAT_00c317e0;
extern __m128 DAT_00c317f0;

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

// From src/Rendering/0x0052D780_SpeedTree_SetShaderMatrices.cpp
// FUNCTION: 0x0052D780
namespace SpeedTree {
void __cdecl SetShaderMatrices(void* matrixA, void* matrixB, void* matrixC)
{
    __m128* a = (__m128*)matrixA;
    __m128* b = (__m128*)matrixB;
    __m128* c = (__m128*)matrixC;
    s_lightProbeIrradiance = a[0];
    DAT_00c31750 = a[1];
    DAT_00c31760 = a[2];
    DAT_00c31770 = a[3];
    DAT_00c31780 = b[0];
    DAT_00c31790 = b[1];
    DAT_00c317a0 = b[2];
    DAT_00c317b0 = b[3];
    DAT_00c317c0 = c[0];
    DAT_00c317d0 = c[1];
    DAT_00c317e0 = c[2];
    DAT_00c317f0 = c[3];
}
}

// From src/Rendering/0x0052D810_SpeedTree_UpdateCameraAngles.cpp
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
