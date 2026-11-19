// Candidate for 0x0070BD90 GameModeExplore::HandleMessage_CameraZoomOutMessage. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

class CameraControllerBase {
public:
    void AddWheelZoomOut();
};

class GameModeController {
public:
    int pad0[0x18];
    CameraControllerBase* cameraController;
};

class CClientExoApp {
public:
    int pad0[0x45];
    GameModeController* gameModeController;
};

extern CClientExoApp* g_clientExoApp;

class GameModeExplore {
public:
    bool HandleMessage_CameraZoomOutMessage(void* message);
};

// FUNCTION: 0x0070BD90
bool GameModeExplore::HandleMessage_CameraZoomOutMessage(void* message)
{
    g_clientExoApp->gameModeController->cameraController->AddWheelZoomOut();
    return true;
}
