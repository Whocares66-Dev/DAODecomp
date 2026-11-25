#include <windows.h>
#include "Eclipse/IPlatform.h"  // verified class header (tools/adopt.py)

#include "WStringMap.h"

namespace Eclipse {

}

namespace Eclipse {
class PlatformWin32 : public IPlatform {
public:
    virtual ~PlatformWin32();
    virtual bool IsWindowActive();
    virtual void CreateMainWindow();
    virtual bool DestroyMainWindow();
    virtual void* vf10();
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
    virtual ECBase::ECString GetExecutableVersion();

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
    char pad1[2];
    WStringMap<void*> cursors;
    void* currentCursor;
    int lastMouseX;
    int lastMouseY;
    bool cursorInside;
};
}

// FUNCTION: 0x004169B0
Eclipse::PlatformWin32::~PlatformWin32()
{
    WStringMap<void*>::Iterator i;
    for (cursors.Begin(i); i.valid; cursors.Next(i)) {
        DestroyCursor((HCURSOR)cursors.Value(i));
    }
}

