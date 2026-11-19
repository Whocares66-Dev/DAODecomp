// Candidate for 0x006C2890 CameraRig::SetCollisionMode. Check: python tools/daocheck.py <this file>

class CameraRig {
public:
    char pad0[0x30];
    int collisionMode;
    void ClearPullIn();
    void SetCollisionMode(int mode, bool clearPullIn);
};

// FUNCTION: 0x006C2890
void CameraRig::SetCollisionMode(int mode, bool clearPullIn)
{
    collisionMode = mode;
    if (clearPullIn) {
        ClearPullIn();
    }
}
