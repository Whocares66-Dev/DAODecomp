// Candidate for 0x006C2890 CameraRig::SetCollisionMode. Check: python tools/daocheck.py <this file>

#include "CameraRig.h"

// FUNCTION: 0x006C2890
void CameraRig::SetCollisionMode(int mode, bool clearPullIn)
{
    collisionMode = mode;
    if (clearPullIn) {
        ClearPullIn();
    }
}
