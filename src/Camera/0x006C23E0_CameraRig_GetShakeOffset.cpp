// Candidate for 0x006C23E0 CameraRig::GetShakeOffset. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

#include "CameraRigShake.h"  // verified class header (tools/adopt.py)


class CameraRig {
public:
    char pad0[0x114];
    CameraRigShake* shake;
    void* GetShakeOffset();
};

// FUNCTION: 0x006C23E0
void* CameraRig::GetShakeOffset()
{
    return &shake->offset;
}
