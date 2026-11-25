// Candidate for 0x006C3130 CameraRig::SetLookAt. Check: python tools/daocheck.py <this file>

#include "CameraRig.h"
#include <xmmintrin.h>

class CameraBehaviour {
public:
    char pad0[0x10];
    __m128 lookAt;
    __m128 lookAtTarget;
};


// FUNCTION: 0x006C3130
bool CameraRig::SetLookAt(const __m128* position, const __m128* target)
{
    bool ok = false;
    CameraBehaviour* b = (CameraBehaviour *)(FindBehaviour(3, 1));
    if (b != 0) {
        b->lookAt = *position;
        if (target != 0) {
            b->lookAtTarget = *target;
        }
        ok = true;
    }
    return ok;
}
