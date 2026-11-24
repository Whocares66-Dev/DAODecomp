#include <xutility>
#include <windows.h>
#include "DisableObjectGlowMessage.h"  // verified class header (tools/adopt.py)
// Supplement the minimal header's string declaration with its literal constructor.
#include "InputModes.h"  // verified class header (tools/adopt.py)

// The input mode names are the caller's temporaries (no /GS buffer cookie, as the original): inline helpers
// taking them by const reference (AGENTS.md's string rules).
__forceinline void DeactivateInputMode(int slotIndex, const ECBase::ECString& name)
{
    int slot = slotIndex;
    static_cast<InputModes*>(InputModes::Get())->Deactivate(&slot, name);
}
__forceinline void PopInputMode(const ECBase::ECString& name)
{
    static_cast<InputModes*>(InputModes::Get())->Pop(name);
}


namespace Messages {

}



class TutorialControl {
public:
    void SetEnabled(unsigned char enabled);
};

class CCModule {
public:
    char pad0[0x498];
    TutorialControl* tutorial;
};

class CCCreature {
public:
    void SetLookAtOffset(float yaw, float pitch);
};

class CameraCtrl {
public:
    virtual void vf0(); virtual void vf1(); virtual void vf2();
    virtual void vf3(); virtual void vf4(); virtual void vf5();
    virtual void NoOp();
};

class GuiObj {
public:
    char pad0[0x78];
    unsigned char unk78;
};

class GuiSystem {
public:
    virtual void vf0(); virtual void vf1(); virtual void vf2(); virtual void vf3();
    virtual void vf4(); virtual void vf5(); virtual void vf6(); virtual void vf7();
    virtual void vf8(); virtual void vf9(); virtual void vf10(); virtual void vf11();
    virtual void vf12(); virtual void vf13(); virtual void vf14(); virtual void vf15();
    virtual void vf16(); virtual void vf17(); virtual void vf18(); virtual void vf19();
    virtual void vf20(); virtual void vf21(); virtual void vf22(); virtual void vf23();
    virtual void vf24(); virtual void vf25(); virtual void vf26(); virtual void vf27();
    virtual void vf28(); virtual void vf29(); virtual void vf30(); virtual void vf31();
    virtual void vf32(); virtual void vf33(); virtual void vf34(); virtual void vf35();
    virtual void vf36(); virtual void vf37(); virtual void vf38(); virtual void vf39();
    virtual void vf40(); virtual void vf41(); virtual void vf42(); virtual void vf43();
    virtual void vf44(); virtual void vf45(); virtual void vf46(); virtual void vf47();
    virtual void vf48(); virtual void vf49(); virtual void vf50(); virtual void vf51();
    virtual void vf52(); virtual void vf53(); virtual void vf54(); virtual void vf55();
    virtual void vf56(); virtual void vf57(); virtual void vf58(); virtual void vf59();
    virtual void vf60(); virtual void vf61(); virtual void vf62(); virtual void vf63();
    virtual void vf64(); virtual void vf65(); virtual void vf66(); virtual void vf67();
    virtual void vf68(); virtual void vf69(); virtual void vf70(); virtual void vf71();
    virtual GuiObj* GetFocusObj();
};

class GameMode {
public:
    virtual void vf0(); virtual void vf1(); virtual void vf2(); virtual void vf3();
    virtual void vf4(); virtual void vf5(); virtual void vf6();
    virtual void Leave(int arg);
    virtual void vf8(); virtual void vf9(); virtual void vf10(); virtual void vf11();
    virtual void vf12();
    virtual short GetLoadKind();
};

class ModeHolder {
public:
    char pad0[0x24];
    GameMode* mode;
};

class GameModeController {
public:
    char pad0[0x58];
    ModeHolder* holder;
    char pad1[0x60 - 0x5c];
    CameraCtrl* camera;
};

class CClientExoApp {
public:
    char pad0[0x114];
    GameModeController* gmc;
    char pad1[0x158 - 0x118];
    GuiSystem* gui;
    CCModule* GetModule();
};

extern CClientExoApp* g_clientExoApp;

CCCreature* GetControlledCreature();

// keeps its own GameModeExplore: C2352 'GameMode::Leave' : illegal call of non-static member function
class GameModeExplore : public GameMode {
public:
    virtual void Leave(int arg);
    void ClearCursorLookTarget();
    void EndTargeting();
    void ClearAllGlow();
    void SetHoverObject(int param_1);
    bool HandleMessage_DisableObjectGlowMessage(void* message);
};

// FUNCTION: 0x00711480
void GameModeExplore::Leave(int arg)
{
    if (arg != 3) {
        bool skip = false;
        if (arg == 9) {
            GameModeController* gmc = g_clientExoApp->gmc;
            GameMode* mode = gmc->holder->mode;
            if (mode->GetLoadKind() == 3) skip = true;
        }
        if (!skip) {
            if (g_clientExoApp->GetModule() != 0) {
                if (g_clientExoApp->GetModule()->tutorial != 0) {
                    TutorialControl* t = g_clientExoApp->GetModule()->tutorial;
                    t->SetEnabled(0);
                }
            }
        }
    }
    {
        DeactivateInputMode(0, L"GameModeExplore");
    }
    if (arg != 0 && arg != 1) {
        ClearCursorLookTarget();
        EndTargeting();
    }
    GameModeController* gmc2 = g_clientExoApp->gmc;
    gmc2->camera->NoOp();
    CCCreature* creature = GetControlledCreature();
    if (creature != 0) {
        creature->SetLookAtOffset(0.0f, 0.0f);
    }
    ClearAllGlow();
    SetHoverObject(-1);
    if (g_clientExoApp != 0) {
        GuiSystem* gui = g_clientExoApp->gui;
        if (gui != 0 && gui->GetFocusObj() != 0) {
            g_clientExoApp->gui->GetFocusObj()->unk78 = 0;
        }
    }
    {
        DisableObjectGlowMessage msg;
        HandleMessage_DisableObjectGlowMessage(&msg);
    }
    {
        PopInputMode(L"PostCutsceneInputFilter");
    }
    GameMode::Leave(arg);
}
