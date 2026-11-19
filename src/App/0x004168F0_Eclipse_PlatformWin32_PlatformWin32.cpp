// Candidate for 0x004168F0 Eclipse::PlatformWin32::PlatformWin32.

namespace Eclipse {
class IPlatform {
public:
    IPlatform();
    virtual ~IPlatform();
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

class NamedWStringMap {
public:
    NamedWStringMap(int);
    ~NamedWStringMap();
    char pad0[0x2C];
};

namespace Eclipse {
class PlatformWin32 : public IPlatform {
public:
    PlatformWin32(void* hInstance, void* arg2, int nCmdShow);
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
    NamedWStringMap cursors;
    void* currentCursor;
    int lastMouseX;
    int lastMouseY;
    bool cursorInside;
};
}

// FUNCTION: 0x004168F0
Eclipse::PlatformWin32::PlatformWin32(void* hInstance, void* arg2, int nCmdShow)
    : unk44(hInstance), unk4C(arg2), unk48(0), unk50(0xdeadbeef), unk54(0xdeadbeef), unk58(nCmdShow),
      unk5C(false), cursorClipped(false), cursorHeld(false), fullscreen(false), unk60(false), windowActive(true),
      cursors(0), currentCursor(0), lastMouseX(0), lastMouseY(0)
{
}
