#include <xmmintrin.h>

class CutscenePlayer {
public:
    char pad0[0x70];
    __m128 viewPosition;
    float viewOrientationX;
    float viewOrientationY;
    float viewOrientationZ;
    float viewOrientationW;
    float viewFov;

    void SetView(void* position, void* orientation, float fov);
};

// FUNCTION: 0x007CD050
void CutscenePlayer::SetView(void* position, void* orientation, float fov)
{
    viewPosition = *(__m128*)position;
    float* o = (float*)orientation;
    viewOrientationX = o[0];
    viewOrientationY = o[1];
    viewOrientationZ = o[2];
    viewOrientationW = o[3];
    viewFov = fov;
}
