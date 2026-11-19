// Candidate for 0x006949C0 GameModeController::RequestCameraReset. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

class CameraControllerExplore {
public:
    int pad0[9];           // +0x00 .. +0x23
    unsigned char pad24;   // +0x24
    bool resetPending;     // +0x25
};

class GameModeController {
public:
    int pad0[0x60 / 4];
    CameraControllerExplore* cameraController;  // +0x60
    static void RequestCameraReset();
};

class CClientExoApp {
public:
    int pad0[0x114 / 4];
    GameModeController* gameModeController;  // +0x114
};

extern CClientExoApp* g_clientExoApp;  // 0x00C327EC

// FUNCTION: 0x006949C0
void GameModeController::RequestCameraReset() {
    g_clientExoApp->gameModeController->cameraController->resetPending = true;
}
