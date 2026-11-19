// Candidate for 0x006C4410 CameraRig::ClearBehaviours. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

class CameraRig {
public:
    char pad0[0x24];
    float zoom;
    float measuredRadius;
    char pad1[0x44 - 0x2C];
    float yawRate;
    float pitchRate;
    void ReleaseAllBehaviours();
    void ClearBehaviours();
};

// FUNCTION: 0x006C4410
void CameraRig::ClearBehaviours()
{
    ReleaseAllBehaviours();
    pitchRate = 0.0f;
    yawRate = 0.0f;
    zoom = 0.0f;
    measuredRadius = 0.0f;
}
