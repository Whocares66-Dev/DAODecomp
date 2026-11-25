#include "CameraRig.h"
class CameraBehaviour {
public:
    char pad0[0x38];
    float pullInReleaseSpeed;
};


// FUNCTION: 0x006C2BC0
void CameraRig::SetPitch(float pitch)
{
    CameraBehaviour* b = (CameraBehaviour *)(FindBehaviour(2, 0));
    if (b != 0) {
        b->pullInReleaseSpeed = pitch;
    }
    measuredPitch = pitch;
    pitchKept = pitch;
}
