// Candidate for 0x006C29D0 CameraRig::OrbitFarOffset.

#include "CameraRig.h"

// FUNCTION: 0x006C29D0
void* CameraRig::OrbitFarOffset(void* __restrict out)
{
    float* o = (float*)out;
    o[0] = this->orbitFarRadius;
    o[1] = this->measuredYaw;
    o[2] = this->pitchKept;
    return out;
}
