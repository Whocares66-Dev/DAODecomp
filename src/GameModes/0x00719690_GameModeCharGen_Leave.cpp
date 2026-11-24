// Supply the wide-pointer constructor omitted by the recovered string declaration.
#include "InputModes.h"

namespace GUI {
}
#include <GUI/GUIPaperdoll.h>

// The input mode names are the caller's temporaries (no /GS buffer cookie, as the original): inline helpers
// taking them by const reference (AGENTS.md's string rules).
__forceinline void DeactivateInputMode(int slotIndex, const ECBase::ECString& name)
{
    int slot = slotIndex;
    static_cast<InputModes*>(InputModes::Get())->Deactivate(&slot, name);
}

namespace GUI {
}

class Stub {
public:
    unsigned char GetByte_0xC();
};

class GuiSystem {
public:
    virtual void vs0();
    virtual void vs1();
    virtual void vs2();
    virtual void vs3();
    virtual void vs4();
    virtual void vs5();
    virtual void vs6();
    virtual void vs7();
    virtual void vs8();
    virtual void vs9();
    virtual void vsA();
    virtual void vsB();
    virtual void vsC();
    virtual void vsD();
    virtual void SetSomething(int v);
};

class CClientExoApp {
public:
    char pad0[0xd8];
    Stub pausedFlag;
    char pad1[0x158 - 0xd9];
    GuiSystem* guiSystem;
    void SetPaused(int a, bool b);
};

extern CClientExoApp* g_clientExoApp;

class GameMode {
public:
    virtual void Leave(int arg);
    char pad0[0x84 - 4];
};

class GameModeCharGen : public GameMode {
public:
    virtual void Leave(int arg);

    bool levelUp;
    bool wasPaused;
    bool finished;
};

// FUNCTION: 0x00719690
void GameModeCharGen::Leave(int arg)
{
    {
        DeactivateInputMode(0, L"GameModeCharGen");
    }
    g_clientExoApp->guiSystem->SetSomething(1);
    GameMode::Leave(arg);
    CClientExoApp* app = g_clientExoApp;
    if (app->pausedFlag.GetByte_0xC() != 0 && !wasPaused)
    {
        app->SetPaused(0, false);
    }
    GUI::GUIPaperdoll::Shutdown();
}
