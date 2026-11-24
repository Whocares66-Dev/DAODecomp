// Supply the wide-pointer constructor missing from the companion string declaration.
#include "InputModes.h"  // verified class header (tools/adopt.py)

// The input mode names are the caller's temporaries (no /GS buffer cookie, as the original): inline helpers
// taking them by const reference (AGENTS.md's string rules).
__forceinline void DeactivateInputMode(int slotIndex, const ECBase::ECString& name)
{
    int slot = slotIndex;
    static_cast<InputModes*>(InputModes::Get())->Deactivate(&slot, name);
}


class Stub {
public:
    unsigned char GetByte_0xC();
};

class TutorialControl {
public:
    void SetEnabled(unsigned char enabled);
};

class CCModule {
public:
    char pad0[0x498];
    TutorialControl* tutorial498;
};

class GuiSystem {
public:
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7();
    virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11();
    virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15();
    virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19();
    virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23();
    virtual void v24(); virtual void v25(); virtual void v26(); virtual void v27();
    virtual void v28(); virtual void v29(); virtual void v30(); virtual void v31();
};

class CClientExoApp {
public:
    char pad0[0xd8];
    Stub pausedFlag;
    char pad1[0x158 - 0xd9];
    GuiSystem* guiSystem;
    CCModule* GetModule();
    void SetPaused(int a, int b);
};

extern CClientExoApp* g_clientExoApp;

class GameMode {
public:
    void Leave(int arg);
};

class GameModeGUI : public GameMode {
public:
    char pad0[0x94];
    bool wasPaused;
    unsigned char unk95;
    void Leave(int arg);
};

// FUNCTION: 0x007188C0
void GameModeGUI::Leave(int arg)
{
    {
        DeactivateInputMode(0, L"GameModeGUI");
    }
    if (unk95) {
        g_clientExoApp->guiSystem->v16();
    }
    GameMode::Leave(arg);
    if (g_clientExoApp->GetModule() != 0) {
        if (g_clientExoApp->GetModule()->tutorial498 != 0) {
            CCModule* m = g_clientExoApp->GetModule();
            m->tutorial498->SetEnabled(0);
        }
    }
    CClientExoApp* app = g_clientExoApp;
    if (app->pausedFlag.GetByte_0xC() != 0 && !wasPaused) {
        app->SetPaused(0, 0);
    }
}
