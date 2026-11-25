#include "CameraRig.h"
#include <xmmintrin.h>

class CameraBehaviour {
public:
    char pad0[0x10];
    __m128 rawPosition;
};


// FUNCTION: 0x006C2B60
bool CameraRig::SetPositionTarget(const __m128* position)
{
    CameraBehaviour* b = (CameraBehaviour *)(FindBehaviour(0, 0));
    if (b != 0) {
        b->rawPosition = *position;
        return true;
    }
    return false;
}
