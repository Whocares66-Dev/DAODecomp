// Candidate for 0x0070B9B0 GameModeExplore::HandleMessage_FocusCameraOnObject. Check: python tools/daocheck.py <this file>

class CameraControllerBase {
public:
    void SetTarget(void* target);
};

class GameModeController {
public:
    int pad0[24];
    CameraControllerBase* cameraController;
};

class CClientExoApp {
public:
    int pad0[69];
    GameModeController* gameModeController;
};

extern CClientExoApp* g_clientExoApp;

struct FocusCameraOnObjectMessage {
    int unk0;
    void* target;
};

class GameModeExplore {
public:
    bool HandleMessage_FocusCameraOnObject(FocusCameraOnObjectMessage* message);
};

// FUNCTION: 0x0070B9B0
bool GameModeExplore::HandleMessage_FocusCameraOnObject(FocusCameraOnObjectMessage* message)
{
    GameModeController* gmc = g_clientExoApp->gameModeController;
    if (gmc != 0 && gmc->cameraController != 0) {
        gmc->cameraController->SetTarget(message->target);
    }
    return true;
}
