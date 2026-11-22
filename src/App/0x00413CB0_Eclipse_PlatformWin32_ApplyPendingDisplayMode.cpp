#include <intrin.h>
#define _interlockedbittestandset dao_windows_bittestandset
#define _interlockedbittestandreset dao_windows_bittestandreset
#include <windows.h>
#undef _interlockedbittestandset
#undef _interlockedbittestandreset
#include "Graphics.h"  // verified class header (tools/adopt.py)

class Driver {
public:
    virtual void vf00(); virtual void vf04(); virtual void vf08(); virtual void vf0C();
    virtual void vf10(); virtual void vf14(); virtual void vf18(); virtual void vf1C();
    virtual void vf20(); virtual void vf24(); virtual void vf28(); virtual void vf2C();
    virtual void vf30(); virtual void vf34(); virtual void vf38(); virtual void vf3C();
    virtual void vf40(); virtual void vf44(); virtual void vf48(); virtual void vf4C();
    virtual bool vf50();
};

struct GfxInner {
    char pad0[0x4d];
    bool flag;
};

struct GfxSub {
    char pad0[0xd4];
    GfxInner* inner;
};

namespace Eclipse {
class IGraphicsInternal {
public:
    virtual void vf00(); virtual void vf04();
    virtual bool vf08(int a, int b, int c, bool d);
    virtual void vf0C(); virtual void vf10(); virtual void vf14(); virtual void vf18();
    virtual void vf1C(); virtual void vf20();
    virtual GfxSub* vf24();
};
}

extern Eclipse::IGraphicsInternal* g_graphics;

namespace Eclipse {
class PlatformWin32 {
public:
    virtual ~PlatformWin32();
    virtual bool IsWindowActive();
    virtual void CreateMainWindow();
    virtual bool DestroyMainWindow();
    virtual void vf10();
    virtual void CreateSplashScreen();
    virtual bool PumpSplashScreenMessages();
    virtual void DestroySplashScreen();
    virtual int SetForegroundWindow();
    virtual int ShowMainWindow();
    virtual bool PumpMessages(int* exitCode);
    virtual void ClipCursorToWindow();
    virtual void UnclipCursor();
    virtual void HoldCursor();
    virtual void ReleaseCursor();
    virtual void SetCursorByName();
    virtual bool GetCursorEdge(int* out);
    virtual void SetCursorClientPosition(int x, int y);
    virtual void ApplyPendingDisplayMode();
    virtual void* GetClientRect(int* out);
    virtual void SetPendingDisplayMode(int a, int b, bool windowed);
    virtual bool IsSSESupported();
    virtual void InitializePhysics();
    virtual void* GetExecutableVersion(void* out);

    bool HideMainWindow();

    char pad0[0x40];
    void* unk44;
    int unk48;
    void* unk4C;
    int unk50;
    int unk54;
    int unk58;
    bool unk5C;
    bool cursorClipped;
    bool cursorHeld;
    bool fullscreen;
    bool unk60;
    bool windowActive;
};
}

// FUNCTION: 0x00413CB0
void Eclipse::PlatformWin32::ApplyPendingDisplayMode()
{
    if (!unk60) {
        return;
    }
    GfxSub* sub = g_graphics->vf24();
    GfxInner* inner = sub->inner;
    void (WINAPI* sleepFn)(DWORD) = Sleep;
    inner->flag = true;
    bool busy = true;
    while (busy) {
        busy = static_cast<Driver*>(Graphics::GetCurrentDriver())->vf50();
        if (busy) {
            sleepFn(10);
        }
    }
    if (HideMainWindow() == true) {
        if (!g_graphics->vf08(unk48, unk54, unk50, fullscreen)) {
            g_graphics->vf08(unk48, -1, -1, false);
        }
    }
    unk60 = false;
    sub = g_graphics->vf24();
    sub->inner->flag = false;
    if (fullscreen) {
        ClipCursorToWindow();
        return;
    }
    UnclipCursor();
}
