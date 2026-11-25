// Candidate for 0x00413B00 Eclipse::PlatformWin32::DestroySplashScreen. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

#include "Eclipse/IPlatform.h"  // verified class header (tools/adopt.py)
#include "Eclipse/SplashScreen.h"  // verified class header (tools/adopt.py)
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
};
}

extern Eclipse::SplashScreen g_splashScreen;

// FUNCTION: 0x00413B00
void Eclipse::PlatformWin32::DestroySplashScreen()
{
    g_splashScreen.Destroy();
}
