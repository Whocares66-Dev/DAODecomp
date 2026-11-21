// Candidate for 0x006C2390 CameraRig::StartShake. Check: python tools/daocheck.py <this file>

#include "CameraRigShake.h"  // verified class header (tools/adopt.py)


class CameraRig {
public:
    char pad0[0x114];
    CameraRigShake* shake;
    bool StartShake(float frequencyX, float frequencyY, float amplitudeX, float amplitudeY, float seconds);
};

// FUNCTION: 0x006C2390
bool CameraRig::StartShake(float frequencyX, float frequencyY, float amplitudeX, float amplitudeY, float seconds)
{
    CameraRigShake* s = shake;
    if (s->elapsed < s->length) {
        return false;
    }
    s->frequencyX = frequencyX;
    s->frequencyY = frequencyY;
    s->amplitudeX = amplitudeX;
    s->amplitudeY = amplitudeY;
    s->length = seconds;
    s->elapsed = 0.0f;
    return true;
}
