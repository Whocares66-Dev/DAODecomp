#include "GameModeLoadingState.h"  // verified class header (tools/adopt.py)


class CameraRig {
public:
    void SetCollisionMode(int mode, bool clearPullIn);
    void Update(float dt);
};

class CameraControllerBase {
public:
    virtual void vf00();
    virtual void vf04();
    virtual void vf08();
    virtual void vf0C();
    virtual void vf10();
    virtual void vf14();
    virtual void vf18();
    virtual void vf1C(float dt);
    char pad0[0x21];
    bool resetPending;
    void SetTarget(unsigned int id);
};

class GuiSystem {
public:
    virtual void vf00();
    virtual void vf04();
    virtual void vf08();
    virtual void vf0C();
    virtual void vf10();
    virtual void vf14();
    virtual void vf18();
    virtual void vf1C();
    virtual void vf20();
    virtual void vf24();
    virtual void vf28();
    virtual void vf2C();
    virtual void vf30();
    virtual void vf34(int screen);
};

class GameModeController {
public:
    char pad0[0x60];
    CameraControllerBase* cameraController;
    char pad1[0x88 - 0x64];
    int previousMode;
};

class CClientExoApp {
public:
    char pad0[0x114];
    GameModeController* gameModeController;
    char pad1[0x158 - 0x118];
    GuiSystem* guiSystem;
    int GetControlledCreatureId();
};

extern CClientExoApp* g_clientExoApp;

class GameMode {
public:
    void Enter();
};

class GameModeLoading {
public:
    virtual void* GetClassInfo();
    virtual void* Clone();
    virtual void RegisterClass();
    virtual void RegisterMessageHandlers();
    virtual ~GameModeLoading();
    virtual bool AcceptData(void* data);
    virtual void Enter();
    virtual void Leave(int arg);
    virtual void Update();
    virtual void vf24();
    virtual void vf28();
    virtual bool IsFinished();
    virtual bool IsInterruptible();
    virtual unsigned short GetLoadKind();
    virtual bool SetLoadKind(unsigned short kind);

    char pad0[0x54];
    CameraRig* cameraRig;
    char pad1[0x84 - 0x5c];
    unsigned short loadKind;
    char pad2[0x148 - 0x86];
    bool interruptible;
    char pad3[0x14a - 0x149];
    bool saveFailed;
    bool updateLod;
    int screen;
};

// FUNCTION: 0x006C5950
void GameModeLoading::Enter()
{
    updateLod = false;
    ((GameMode*)this)->Enter();
    CameraRig* rig = cameraRig;
    interruptible = false;
    rig->SetCollisionMode(0, true);
    int s = screen;
    if (s != -1) {
        g_clientExoApp->guiSystem->vf34(s);
    }
    if (loadKind == 3) {
        GameModeController* c = g_clientExoApp->gameModeController;
        int pm = c->previousMode;
        if (pm == 5 || pm == 4) {
            CameraControllerBase* cc = c->cameraController;
            unsigned int id = g_clientExoApp->GetControlledCreatureId();
            cc->SetTarget(id);
            cc->resetPending = true;
            cc->vf14();
            cc->vf1C(65505.0f);
            cameraRig->Update(65505.0f);
        }
    }
}
