// Candidate for 0x006CA130 LookAt::ClearEyeOffsetRotation. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

namespace Math {
struct Vector4f {
    static Vector4f * __cdecl UnitW();
};
}

struct LookAt {
    void SetEyePlacement(void *eyePosition, void *rotation, void *offset);
    void ClearEyeOffsetRotation();
};

// FUNCTION: 0x006CA130
void LookAt::ClearEyeOffsetRotation()
{
    SetEyePlacement(0, 0, Math::Vector4f::UnitW());
}
