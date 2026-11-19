#include <xmmintrin.h>

class Config {
public:
    virtual void slot0();
    virtual void slot1();
    virtual void slot2();
    virtual void slot3();
    virtual void slot4();
    virtual void slot5();
    virtual void slot6();
    virtual float slot7();
};

class Sub {
public:
    Config* GetDword_0xC0();
};

class Device {
public:
    virtual void slot0();
    virtual void slot1();
    virtual void slot2();
    virtual void slot3();
    virtual void slot4();
    virtual void slot5();
    virtual void slot6();
    virtual void slot7();
    virtual void slot8();
    virtual Sub* slot9();
};

extern Device* g_graphics;

class CutscenePlayer {
public:
    char pad0[0x70];
    __m128 viewPosition;
    float viewOrientationX;
    float viewOrientationY;
    float viewOrientationZ;
    float viewOrientationW;
    float viewFov;

    void GetCameraView(void* outPosition, void* outOrientation, float* outFov);
};

// FUNCTION: 0x007CDC90
void CutscenePlayer::GetCameraView(void* outPosition, void* outOrientation, float* outFov)
{
    *(__m128*)outPosition = viewPosition;
    float* o = (float*)outOrientation;
    o[0] = viewOrientationX;
    o[1] = viewOrientationY;
    o[2] = viewOrientationZ;
    o[3] = viewOrientationW;
    Config* cfg = g_graphics->slot9()->GetDword_0xC0();
    double fov = viewFov;
    *outFov = (float)(fov / cfg->slot7());
}
