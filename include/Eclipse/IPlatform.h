#pragma once
#include "ECBase/ECString.h"
struct HWND__;

namespace Eclipse
{
class IPlatform
{
  public:
    IPlatform();
    virtual ~IPlatform();
    virtual bool IsWindowActive();
    virtual bool CreateMainWindow();
    virtual bool DestroyMainWindow();
    virtual HWND__ *vf10(); // slot 4: the main window handle (HWND;
                          // CTlkTable::CreateGlobal passes it to SetWindowTextW)
    virtual void CreateSplashScreen();
    virtual bool PumpSplashScreenMessages();
    virtual void DestroySplashScreen();
    virtual void SetForegroundWindow();
    virtual void ShowMainWindow();
    virtual bool PumpMessages(int *exitCode);
    virtual void ClipCursorToWindow();
    virtual void UnclipCursor();
    virtual void HoldCursor();
    virtual void ReleaseCursor();
    virtual void SetCursorByName(ECBase::ECString *name);
    virtual bool GetCursorEdge(int *out);
    virtual void SetCursorClientPosition(int x, int y);
    virtual void ApplyPendingDisplayMode();
    virtual void *GetClientRect(int *out) = 0;
    virtual bool SetPendingDisplayMode(int a, int b, bool windowed);
    virtual bool IsSSESupported();
    virtual bool InitializePhysics() = 0;
    // slot 23: the executable's file version as a string, returned by value
    // (PlatformWin32's 0x004142C0; the add-in version checks
    // AddInItem::CheckGameVersion 0x00497570 and AddInRecord::CheckGameVersion
    // 0x005EDDE0 call it)
    virtual ECBase::ECString GetExecutableVersion();
};
} // namespace Eclipse

// Free functions defined in IPlatform.cpp, declared here once for all users.
namespace ECMemory
{
void * AllocateSwapped(int, unsigned int);
} // namespace ECMemory

namespace ECMemory
{
void * ReallocateOrAllocate(void *, unsigned int);
} // namespace ECMemory
