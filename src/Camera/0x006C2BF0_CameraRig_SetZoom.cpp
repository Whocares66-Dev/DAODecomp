// Candidate for 0x006C2BF0 CameraRig::SetZoom. Check: python tools/daocheck.py <this file>

#include "CameraRig.h"
class CameraBehaviour {
public:
    char pad0[0x88];
    float unk88;
};


// FUNCTION: 0x006C2BF0
void CameraRig::SetZoom(float value)
{
    CameraBehaviour* behaviour = (CameraBehaviour *)(FindBehaviour(2, 0));
    if (behaviour != 0) {
        behaviour->unk88 = value;
        return;
    }
    zoom = value;
}
