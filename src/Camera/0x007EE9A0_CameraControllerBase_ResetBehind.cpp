// Candidate for 0x007EE9A0 CameraControllerBase::ResetBehind. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

class CameraControllerBase {
public:
    char pad0[0x8];
    int targetId;
    void TurnBehind(int id);
    void ResetBehind();
};

// FUNCTION: 0x007EE9A0
void CameraControllerBase::ResetBehind() {
    TurnBehind(targetId);
}
