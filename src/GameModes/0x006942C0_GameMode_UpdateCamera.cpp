// Candidate for 0x006942C0 GameMode::UpdateCamera. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

class CameraRig {
public:
    void Update(float dt);
};

class GameMode {
public:
    char pad0[0x58];
    CameraRig* cameraRig;
    void UpdateCamera(float dt);
};

// FUNCTION: 0x006942C0
void GameMode::UpdateCamera(float dt)
{
    if (cameraRig != 0) {
        cameraRig->Update(dt);
    }
}
