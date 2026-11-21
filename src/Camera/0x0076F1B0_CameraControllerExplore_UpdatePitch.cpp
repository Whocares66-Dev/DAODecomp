#include <math.h>

class CameraRig {
public:
    char pad0[8];
    float pitchMax;
    float pitchMin;
    void SetPitch(float pitch);
};

class CameraControllerBase {
public:
    float Zoom();
};

class CameraControllerExplore {
public:
    virtual void vf0();
    CameraRig* rig;
    char pad1[0x20 - 8];
    float closePitch;
    char pad2[0x5c - 0x24];
    int pitchLock;
    char pad3[0x64 - 0x60];
    float zoomLeast;
    char pad4[0x94 - 0x68];
    float closePitchDegrees;
    float keptPitchDegrees;
    char pad5[0x9e - 0x9c];
    unsigned char tacticalBlocked;

    static float s_closeViewZoom;
    static float s_tacticalPitchDegrees;
    static float s_closeViewPitchDegrees;

    float GetViewBlend(int towardTactical);
    void UpdatePitch(float dt);
};

// FUNCTION: 0x0076F1B0
void CameraControllerExplore::UpdatePitch(float dt)
{
    static float s_closePitchEaseSeconds;
    static volatile float s_closeViewMinPitchDegrees;
    static volatile float s_closeViewMaxPitchDegrees;
    float zoom = ((CameraControllerBase*)this)->Zoom();
    if (zoom >= s_closeViewZoom) {
        CameraRig* r = rig;
        float minK = s_closeViewMinPitchDegrees * 0.017453279346227646;
        r->pitchMax = s_closeViewMaxPitchDegrees * 0.017453279346227646;
        r->pitchMin = minK;
        return;
    }
    if (zoomLeast < zoom && keptPitchDegrees != 65505.0) {
        pitchLock = 0;
        float blend = GetViewBlend(1);
        float sum = (1.0f - blend) * keptPitchDegrees + s_tacticalPitchDegrees * blend;
        rig->SetPitch(sum * 0.017453279346227646);
        return;
    }
    float target = s_closeViewPitchDegrees;
    if (tacticalBlocked) target = s_tacticalPitchDegrees;
    float delta = fabsf(target - closePitchDegrees);
    float seconds = s_closePitchEaseSeconds > 1e-6f ? s_closePitchEaseSeconds : 1e-6f;
    float speed = delta / seconds;
    if (delta < 1e-6f) {
        closePitchDegrees = target;
    } else {
        float step = speed * dt < delta ? speed * dt : delta;
        if (target < closePitchDegrees) step *= -1.0;
        closePitchDegrees += step;
    }
    closePitch = closePitchDegrees * 0.017453279346227646;
    rig->SetPitch(s_tacticalPitchDegrees * 0.017453279346227646);
    keptPitchDegrees = 65505.0f;
}

