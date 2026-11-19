// Candidate for 0x0070BDF0 GameModeExplore::RetargetCamera.

class CameraControllerBase {
public:
    virtual void vf0();
    virtual void vf4();
    virtual void vf8();
    virtual void vfC();
    virtual void vf10();
    virtual void SyncZoomToScene();
    void SetTarget(unsigned int id);
};

class GameModeController {
public:
    char pad0[0x60];
    CameraControllerBase* cameraController;
};

class CClientExoApp {
public:
    char pad0[0x114];
    GameModeController* gameModeController;
    int GetControlledCreatureId();
};

extern CClientExoApp* g_clientExoApp;

class GameModeExplore {
public:
    void RetargetCamera();
    void FlagSteeringReset();
};

// FUNCTION: 0x0070BDF0
void GameModeExplore::RetargetCamera()
{
    CameraControllerBase* cam = g_clientExoApp->gameModeController->cameraController;
    int id = g_clientExoApp->GetControlledCreatureId();
    cam->SetTarget(id);
    g_clientExoApp->gameModeController->cameraController->SyncZoomToScene();
    FlagSteeringReset();
}
