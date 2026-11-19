#include <xmmintrin.h>

class CutscenePlayer {
public:
    char pad0[0x5c];
    int stageResRefSize;
    char pad1[0xa0 - 0x60];
    __m128 stagePosition;
    float stageOrientationX;
    float stageOrientationY;
    float stageOrientationZ;
    float stageOrientationW;

    void SetStage(void* position, void* orientation);
};

// FUNCTION: 0x007CDC40
void CutscenePlayer::SetStage(void* position, void* orientation)
{
    if (stageResRefSize != 0) {
        stagePosition = *(__m128*)position;
        float* o = (float*)orientation;
        stageOrientationX = o[0];
        stageOrientationY = o[1];
        stageOrientationZ = o[2];
        stageOrientationW = o[3];
    }
}
