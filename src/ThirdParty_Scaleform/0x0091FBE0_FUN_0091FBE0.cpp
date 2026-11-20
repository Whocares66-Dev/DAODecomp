// Candidate for 0x004027E0 EclipseGame::SetDisplayMode.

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
};
}

class EclipseGame {
public:
    void SetDisplayMode(int width, int height, bool fullscreen);
    char pad0[0x24];
    Eclipse::PlatformWin32* platform;
};

// FUNCTION: 0x0091FBE0
void EclipseGame::SetDisplayMode(int width, int height, bool fullscreen)
{
    platform->SetPendingDisplayMode(width, height, fullscreen);
}
