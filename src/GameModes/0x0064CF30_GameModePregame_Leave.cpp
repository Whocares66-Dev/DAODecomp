// Candidate for 0x0064CF30 GameModePregame::Leave. Check: python tools/daocheck.py <this file>

#include "PopupData.h"  // verified class header (tools/adopt.py)
// InputModes carries an older, layout-compatible string declaration.
// Keep it distinct from the shared StdWString used by PopupData.
#define wstring InputModesWString
#include "InputModes.h"  // verified class header (tools/adopt.py)
#undef wstring

class EclipseGame {
public:
    char pad0[0x1e8];
    int field1e8;
    static EclipseGame* Get();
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

class ClientExoApp {
public:
    char pad0[0x158];
    GuiSystem* guiSystem;
};

class GfxPart {
public:
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void v4(); virtual void v5(); virtual void v6();
    virtual void v7(); virtual void v8(); virtual void v9(); virtual void v10();
    virtual void v11(); virtual void v12(void* p);
};

class GfxDevice {
public:
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7();
    virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11();
    virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15();
    virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19();
    virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23();
    virtual void v24(); virtual void v25(); virtual void v26(); virtual void v27();
    virtual void v28(); virtual void v29(); virtual void v30(); virtual void v31();
    virtual void v32(); virtual void v33(); virtual void v34(); virtual void v35();
    virtual void v36(); virtual void v37(); virtual void v38(); virtual void v39();
    virtual void v40(); virtual void v41(); virtual void v42(); virtual void v43();
    virtual void v44(); virtual void v45(); virtual void v46(); virtual void v47();
    virtual GfxPart* GetPart();
};

extern GfxDevice* g_graphics;
extern ClientExoApp* g_clientExoApp;

class GameMode {
public:
    void Leave(int arg);
};

class GameModePregame : public GameMode {
public:
    char pad0[0x88];
    PopupData* popup88;
    void Leave(int nextMode);
};

// The mode name is the caller's temporary, converted from the literal at the call (no /GS buffer cookie, as the
// original): an inline helper taking const ECString&.
__forceinline void DeactivateInputMode(const ECBase::ECString& name)
{
    int slot = 0;
    static_cast<InputModes*>(InputModes::Get())->Deactivate(&slot, (void*)&name);
}

// FUNCTION: 0x0064CF30
void GameModePregame::Leave(int nextMode)
{
    if (popup88) {
        delete popup88;
        popup88 = 0;
    }
    g_graphics->GetPart()->v6();
    g_graphics->GetPart()->v12(0);
    if (EclipseGame::Get()->field1e8 != 0) {
        g_clientExoApp->guiSystem->v31();
        g_clientExoApp->guiSystem->v16();
    }
    DeactivateInputMode(L"GameModePregame");
    GameMode::Leave(nextMode);
}
