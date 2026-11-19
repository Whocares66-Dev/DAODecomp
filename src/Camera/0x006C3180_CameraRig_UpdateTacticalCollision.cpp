namespace Math {
struct Vector4f {
    float x, y, z, w;
};
}

class CameraRig {
public:
    int pad0[0x20];
    Math::Vector4f rawPosition;
    bool IsSphereClear(void* position, bool wide);
    void FlagControllerBlocked();
    void UpdateTacticalCollision();
};

// FUNCTION: 0x006C3180
void CameraRig::UpdateTacticalCollision()
{
    if (!IsSphereClear(&rawPosition, false)) {
        FlagControllerBlocked();
    }
}
