// Candidate for 0x006C60F0 GameModeLoading::BeginFade.

class CameraControllerBase {
public:
    virtual void vf00();
    virtual void vf04();
    virtual void vf08();
    virtual void vf0C();
    virtual void vf10();
    virtual void SyncZoomToScene();
    virtual void vf18();
    virtual void Update(float dt);
    void SetTarget(unsigned int id);
    char pad0[0x21];
    unsigned char resetPending;
};

class CameraRig {
public:
    void Update(float dt);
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
    char pad1[0x158 - 0x118];
    void* guiSystem;
    int GetControlledCreatureId();
};

extern CClientExoApp* g_clientExoApp;

class CCArea {
public:
    void SetFocusObject(void* object);
};

class CCObject {
public:
    char pad0[0x41c];
    void* room;
    void UpdateRoom();
};

void* GetControlledCreature();

class GameModeLoading {
public:
    char pad0[0x58];
    CameraRig* cameraRig;
    char pad1[0x8c - 0x5c];
    void BeginFade();
};

// FUNCTION: 0x006C60F0
void GameModeLoading::BeginFade()
{
    CameraControllerBase* cam = g_clientExoApp->gameModeController->cameraController;
    unsigned int id = g_clientExoApp->GetControlledCreatureId();
    cam->SetTarget(id);
    cam->resetPending = 1;
    cam->SyncZoomToScene();
    cam->Update(65505.0f);
    cameraRig->Update(65505.0f);
    CCObject* obj = (CCObject*)GetControlledCreature();
    if (obj != 0) {
        obj->UpdateRoom();
        CCArea* area = (CCArea*)((void* (__thiscall*)(void*))(*(void***)obj)[40])(obj);
        if (area != 0) {
            area->SetFocusObject(obj->room);
        }
    }
    void* gui = g_clientExoApp->guiSystem;
    ((void (__thiscall*)(void*))(*(void***)gui)[0x130 / 4])(gui);
}
