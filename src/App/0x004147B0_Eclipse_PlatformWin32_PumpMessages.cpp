#include <windows.h>

namespace Input {
class DeviceStates {
public:
    static void* Get();
    void* GetRawInputDevice();
};
}

namespace ECInput {
class RawInputWin32 {
public:
    void ClearTypedInput();
};
}

namespace Multithreading {
class ThreadManager {
public:
    static void* Get();
    void RequestShutdown();
};
}

namespace Eclipse {
class IPlatform {
public:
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

class PlatformWin32 : public IPlatform {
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

    char pad0[0x59];
    bool cursorClipped;
    bool cursorHeld;
    bool fullscreen;
};
}

// FUNCTION: 0x004147B0
bool Eclipse::PlatformWin32::PumpMessages(int* exitCode)
{
    Input::DeviceStates* ds = (Input::DeviceStates*)Input::DeviceStates::Get();
    ECInput::RawInputWin32* raw = (ECInput::RawInputWin32*)ds->GetRawInputDevice();
    raw->ClearTypedInput();
    if (fullscreen) {
        ClipCursorToWindow();
    } else {
        UnclipCursor();
    }
    MSG msg;
    BOOL r = PeekMessageW(&msg, 0, 0, 0, 1);
    while (true) {
        if (r == 0) {
            return false;
        }
        if (msg.message == 0x12) {
            break;
        }
        TranslateMessage(&msg);
        DispatchMessageW(&msg);
        r = PeekMessageW(&msg, 0, 0, 0, 1);
    }
    Multithreading::ThreadManager* tm = (Multithreading::ThreadManager*)Multithreading::ThreadManager::Get();
    tm->RequestShutdown();
    *exitCode = msg.wParam;
    return true;
}
