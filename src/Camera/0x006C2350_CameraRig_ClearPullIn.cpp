// Candidate for 0x006C2350 CameraRig::ClearPullIn. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

class CameraRig {
public:
    char pad0[0x34];
    float pullIn;
    float pullInReleaseSpeed;
    void ClearPullIn();
};

// FUNCTION: 0x006C2350
void CameraRig::ClearPullIn()
{
    pullIn = 0.0f;
    pullInReleaseSpeed = 0.0f;
}
