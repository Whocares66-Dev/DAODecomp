#include <windows.h>
// Supply the two existing string constructor overloads used here; the verified
// header supplies the string layout and all InputModes declarations.
#include "InputModes.h"  // verified class header (tools/adopt.py)

// The input mode names are the caller's temporaries (no /GS buffer cookie, as the original): inline helpers
// taking them by const reference (AGENTS.md's string rules).
__forceinline void ActivateInputMode(int slotIndex, const ECBase::ECString& name)
{
    int slot = slotIndex;
    static_cast<InputModes*>(InputModes::Get())->Activate(&slot, name);
}


class CCModule;
class SaveLoadProxy {
public:
    void ResetForPregame();
};

namespace GUI {
    class DragonAgeGUISystem {
    public:
        virtual void vf0();
        virtual void vf1();
        virtual void vf2();
        virtual void vf3();
        virtual void vf4();
        virtual void vf5();
        virtual void vf6();
        virtual void vf7();
        virtual void vf8();
        virtual void vf9();
        virtual void vf10();
        virtual void vf11();
        virtual void vf12();
        virtual void vf13();
        virtual void vf14();
        virtual void vf15();
        virtual void vf16();
        virtual void vf17();
        virtual void vf18();
        virtual void vf19();
        virtual void vf20();
        virtual void vf21();
        virtual void vf22();
        virtual void vf23();
        virtual void vf24();
        virtual void vf25();
        virtual void vf26();
        virtual void vf27();
        virtual void vf28();
        virtual void vf29();
        virtual void vf30();
        void ShowPopup(void* popupData);
        void ShowAndPushScene(unsigned int sceneId);
    };
}

class MusicController {
public:
    bool SetTheme(const void* name, bool oneShot);
};

class SoundManager {
public:
    int pad0[0x120 / 4];
    MusicController* music;
    static SoundManager* Get();
};

class EclipseGame {
public:
    int pad0[0x1e8 / 4];
    int field1E8;
    static EclipseGame* Get();
};

class CClientExoApp {
public:
    int pad0[0x150 / 4];
    SaveLoadProxy* saveLoadProxy;
    int pad1[(0x158 - 0x154) / 4];
    GUI::DragonAgeGUISystem* guiSystem;
    CCModule* GetModule();
    void UnloadModule();
};

class Stub {
public:
    int pad;
    bool GetByte_0xC();
};

class CClientOptions {
public:
    int pad0[0x540 / 4];
    Stub stub540;
    void SaveToDragonAgeIni();
};

class GameMode {
public:
    int pad0[0x84 / 4];
    void Enter();
};

class PregameMember {
public:
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12();
    virtual void vf13();
    virtual void vf14();
    virtual void vf15();
    virtual void vf16();
    virtual void vf17();
    virtual void vf18();
    virtual void vf19();
    virtual void vf20();
    virtual void Slot21(int v);
};

class GameModePregame : public GameMode {
public:
    int field84;
    int field88;
    PregameMember member8C;
    void Enter();
};

extern void* g_graphics;
extern CClientExoApp* g_clientExoApp;
extern CClientOptions* g_ClientOptions;

typedef void* (__thiscall *FnRetPtr)(void*);
typedef void (__thiscall *FnVoid)(void*);
typedef void (__thiscall *FnVoidInt)(void*, int);

// The theme name is the caller's temporary too.
__forceinline void SetMenuTheme(const ECBase::ECString& name)
{
    MusicController* mc = SoundManager::Get()->music;
    mc->SetTheme(&name, false);
}

// FUNCTION: 0x0064CB50
void GameModePregame::Enter()
{
    member8C.Slot21(0);

    CCModule* m = g_clientExoApp->GetModule();
    if (m != 0) {
        g_clientExoApp->UnloadModule();
    }
    GameMode::Enter();

    {
        ActivateInputMode(0, L"GameModePregame");
    }

    if (EclipseGame::Get()->field1E8 != 0) {
        g_clientExoApp->guiSystem->vf30();
    }

    SaveLoadProxy* proxy = g_clientExoApp->saveLoadProxy;
    if (proxy != 0) {
        proxy->ResetForPregame();
    }

    FnRetPtr gf = (FnRetPtr)(*(void***)g_graphics)[0xc0 / 4];
    void* obj = gf(g_graphics);
    ((FnVoid)(*(void***)obj)[0x18 / 4])(obj);
    gf = (FnRetPtr)(*(void***)g_graphics)[0xc0 / 4];
    obj = gf(g_graphics);
    ((FnVoidInt)(*(void***)obj)[0x30 / 4])(obj, 1);

    if (SoundManager::Get()->music != 0) {
        SetMenuTheme("music/_menu");
    }

    GUI::DragonAgeGUISystem* gui = g_clientExoApp->guiSystem;
    if (gui != 0) {
        if (field88 != 0) {
            gui->ShowPopup((void*)field88);
        }
        if (field84 != -1) {
            gui->ShowAndPushScene((unsigned int)field84);
        }
    }

    Stub* opts = &g_ClientOptions->stub540;
    if (opts->GetByte_0xC()) {
        void** ov = *(void***)opts;
        ((FnVoidInt)ov[0x54 / 4])(opts, 0);
        g_ClientOptions->SaveToDragonAgeIni();
    }
}
