// Candidate for 0x005D5000 CClientExoApp::GetCamera.

class GameMode {
public:
    char pad0[0x58];
    void* cameraRig;
};

class GameModeController {
public:
    char pad0[0x74];
    GameMode* currentModeObject;
};

class CClientExoApp {
public:
    char pad0[0x114];
    GameModeController* gameModeController;

    void* GetCamera();
};

// FUNCTION: 0x005D5000
void* CClientExoApp::GetCamera()
{
    GameModeController* gmc = gameModeController;
    if (gmc != 0) {
        GameMode* mode = gmc->currentModeObject;
        if (mode != 0) {
            return mode->cameraRig;
        }
    }
    return 0;
}
