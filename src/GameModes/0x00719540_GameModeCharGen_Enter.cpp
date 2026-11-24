// Candidate for 0x00719540 GameModeCharGen::Enter.

// Declare the out-of-line wide-string constructor omitted by InputModes.h.
#include <windows.h>
#include "InputModes.h"  // verified class header (tools/adopt.py)

// The input mode names are the caller's temporaries (no /GS buffer cookie, as the original): inline helpers
// taking them by const reference (AGENTS.md's string rules).
__forceinline void ActivateInputMode(int slotIndex, const ECBase::ECString& name)
{
    int slot = slotIndex;
    static_cast<InputModes*>(InputModes::Get())->Activate(&slot, name);
}


class Stub {
public:
    bool GetByte_0xC();
};

class CCParty {
public:
};

namespace GUI {
class DragonAgeGUISystem {
public:
    void SetSelectedChar(unsigned int creatureId);
    void ShowOnlyFullScreen(unsigned int sceneId);
};
}

class CClientExoApp {
public:
    char pad0[0xd8];
    Stub pausedFlag;
    char pad1[0x158 - 0xd9];
    GUI::DragonAgeGUISystem* guiSystem;
    CCParty* GetParty();
    int GetControlledCreatureId();
    void SetPaused(int paused, bool flag);
};

extern CClientExoApp* g_clientExoApp;

class CameraRig {
public:
    void SetCollisionMode(int mode, bool clearPullIn);
};

namespace Animation {
class AnimationManager {
public:
    static AnimationManager* Get();
    virtual void vf0();
    virtual void vf4();
    virtual void vf8();
    virtual void vfC();
    virtual void vf10();
    virtual void SetPaused(bool paused);
};
}

class GameMode {
public:
    virtual void* GetClassInfo();
    virtual void* Clone();
    virtual void RegisterClass();
    virtual void RegisterMessageHandlers();
    virtual ~GameMode();
    virtual bool AcceptData(void* data);
    virtual void Enter();
    virtual void Leave(int arg);
    virtual void Update(float dt);
    char pad0[0x58 - 4 - 9 * 0];
    CameraRig* cameraRig;
    char pad1[0x84 - 0x5c];
};

class GameModeCharGen : public GameMode {
public:
    virtual void* GetClassInfo();
    virtual void* Clone();
    virtual void RegisterClass();
    virtual void RegisterMessageHandlers();
    virtual ~GameModeCharGen();
    virtual void Enter();
    virtual void Leave(int arg);
    virtual void Update(float dt);

    bool levelUp;
    bool wasPaused;
    bool finished;
};

// FUNCTION: 0x00719540
void GameModeCharGen::Enter()
{
    finished = false;
    GameMode::Enter();
    if (levelUp) {
        ActivateInputMode(0, L"GameModeCharGen_LevelUp");
    } else {
        ActivateInputMode(0, L"GameModeCharGen");
    }
    wasPaused = g_clientExoApp->pausedFlag.GetByte_0xC();
    g_clientExoApp->SetPaused(1, false);
    GUI::DragonAgeGUISystem* gui = g_clientExoApp->guiSystem;
    if (gui != 0) {
        g_clientExoApp->GetParty();
        unsigned int id;
        if (g_clientExoApp == 0) {
            id = 0xffffffff;
        } else {
            id = g_clientExoApp->GetControlledCreatureId();
        }
        gui->SetSelectedChar(id);
        if (levelUp) {
            gui->ShowOnlyFullScreen(0x2e);
        } else {
            gui->ShowOnlyFullScreen(1);
            Animation::AnimationManager::Get()->SetPaused(false);
        }
    }
    cameraRig->SetCollisionMode(0, true);
}
