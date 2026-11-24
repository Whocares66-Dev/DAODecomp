#include "ECBase/ECString.h"

class GuiSystem;

class CClientExoApp {
public:
    char pad0[0x158];
    GuiSystem* guiSystem;
};

extern CClientExoApp* g_clientExoApp;

class GameMode {
public:
    virtual void UpdateCursorShape(float dt);
};

// Slot 68 of the GUI system takes the caller's string.
static __forceinline void SetCursorText(GuiSystem* gui, const ECBase::ECString& text)
{
    typedef void (__thiscall *VFn)(void*, const ECBase::ECString*);
    ((VFn)(*(void***)gui)[68])(gui, &text);
}

// FUNCTION: 0x00694800
void GameMode::UpdateCursorShape(float dt)
{
    SetCursorText(g_clientExoApp->guiSystem, L"");
}
