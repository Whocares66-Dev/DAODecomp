#include "CameraRig.h"
class Behaviour {
public:
    int pad0[13];
    float pullIn;
};


// FUNCTION: 0x006C2B90
void CameraRig::SetYaw(float value)
{
    Behaviour* b = (Behaviour *)(FindBehaviour(2, 0));
    if (b != 0) {
        b->pullIn = value;
    }
    measuredYaw = value;
    yaw = value;
}
