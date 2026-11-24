// Candidate for 0x006CA130 LookAt::ClearEyeOffsetRotation. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

#include "Math/VectorUA4f.h"

struct LookAt {
    void SetEyePlacement(void *eyePosition, void *rotation, void *offset);
    void ClearEyeOffsetRotation();
};

// FUNCTION: 0x006CA130
void LookAt::ClearEyeOffsetRotation()
{
    SetEyePlacement(0, 0, (void*)Math::VectorUA4f::UnitW());
}
