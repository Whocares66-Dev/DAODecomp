// Candidate for 0x0070C140 GameModeExplore::HandleMessage_CenterOnObjectMessage.

class CCParty;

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
    virtual unsigned char SnapToTarget();
};

struct GameModeController {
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

class CCParty {
public:
    void Select(unsigned int id, bool add);
};

struct CenterOnObjectMessage {
    int unk0;
    unsigned int objectId;
};

class GameModeExplore {
public:
    bool HandleMessage_CenterOnObjectMessage(void* message);
};

// FUNCTION: 0x0070C140
bool GameModeExplore::HandleMessage_CenterOnObjectMessage(void* message)
{
    CenterOnObjectMessage* msg = (CenterOnObjectMessage*)message;
    g_clientExoApp->GetParty()->Select(msg->objectId, false);
    g_clientExoApp->gameModeController->cameraController->SnapToTarget();
    return true;
}
