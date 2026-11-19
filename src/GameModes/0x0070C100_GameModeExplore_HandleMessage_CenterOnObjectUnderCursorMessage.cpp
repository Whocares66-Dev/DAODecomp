class CCParty {
public:
    void Select(unsigned int id, bool add);
};

class CameraControllerExplore {
public:
    virtual void vf0();
    virtual void vf4();
    virtual void vf8();
    virtual void vfC();
    virtual void vf10();
    virtual void vf14();
    virtual void vf18();
    virtual void vf1C();
    virtual bool SnapToTarget();
};

class GameModeController {
public:
    char pad0[0x60];
    CameraControllerExplore* cameraController;
};

class CClientExoApp {
public:
    CCParty* GetParty();
    char pad0[0x114];
    GameModeController* gameModeController;
};

extern CClientExoApp* g_clientExoApp;

class GameModeExplore {
public:
    bool HandleMessage_CenterOnObjectUnderCursorMessage(void* message);
    char pad0[0xcc];
    unsigned int cursorObject;
};

// FUNCTION: 0x0070C100
bool GameModeExplore::HandleMessage_CenterOnObjectUnderCursorMessage(void* message)
{
    unsigned int id = cursorObject;
    g_clientExoApp->GetParty()->Select(id, false);
    CameraControllerExplore* cam = g_clientExoApp->gameModeController->cameraController;
    cam->SnapToTarget();
    return true;
}
