// Candidate for 0x0070BD70 GameModeExplore::HandleMessage_CameraZoomInMessage. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

class CameraControllerBase {
public:
    void AddWheelZoomIn();
};

class GameModeController {
public:
    int pad0[0x60 / 4];
    CameraControllerBase* cameraController;
};

class CClientExoApp {
public:
    int pad0[0x114 / 4];
    GameModeController* gameModeController;
};

extern CClientExoApp* g_clientExoApp;

class GameModeExplore {
public:
    bool HandleMessage_CameraZoomInMessage(void* message);
};

// FUNCTION: 0x0070BD70
bool GameModeExplore::HandleMessage_CameraZoomInMessage(void* message)
{
    g_clientExoApp->gameModeController->cameraController->AddWheelZoomIn();
    return true;
}
