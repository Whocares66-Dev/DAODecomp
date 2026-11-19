#include <xmmintrin.h>

class CameraBehaviour {
public:
    char pad0[0x10];
    __m128 rawPosition;
};

class CameraRig {
public:
    char pad0[0x110];
    static CameraBehaviour* __stdcall FindBehaviour(int a, int b);
    bool SetPositionTarget(const __m128* position);
};

// FUNCTION: 0x006C2B60
bool CameraRig::SetPositionTarget(const __m128* position)
{
    CameraBehaviour* b = FindBehaviour(0, 0);
    if (b != 0) {
        b->rawPosition = *position;
        return true;
    }
    return false;
}
