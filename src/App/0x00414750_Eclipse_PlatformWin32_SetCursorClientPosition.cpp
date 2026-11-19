// best attempt, score 8 (0 = match), Claude Haiku 5.5: 0 bytes differ (score 8 from 2 reference-name warnings only). Shape: SetHeldCursorPoint(&x) with the this-chain GetRawInputDevice(Get()) evaluated after the arg push; HWND at +0x48 via pad0[0x44]. NAME: 0x00ADA4A0 user32.dll!ClientToScreen and 0x00ADA4A4 user32.dll!SetCursorPos cannot be declared under that exact name in C++ (dotted import name); checker wants the import form, windows.h globals are the truthful declaration. Bytes match; only the import-name warnings remain.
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
    void SetHeldCursorPoint(void* point);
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
    virtual void* GetClientRect(int* out) = 0;
    virtual void SetPendingDisplayMode(int a, int b, bool windowed);
    virtual bool IsSSESupported();
    virtual void InitializePhysics() = 0;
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

    char pad0[0x44];
    HWND hwnd;
};
}

// FUNCTION: 0x00414750
void Eclipse::PlatformWin32::SetCursorClientPosition(int x, int y)
{
    POINT pt;
    pt.x = x;
    pt.y = y;
    if (ClientToScreen(this->hwnd, &pt)) {
        SetCursorPos(pt.x, pt.y);
        ((ECInput::RawInputWin32*)((Input::DeviceStates*)Input::DeviceStates::Get())->GetRawInputDevice())->SetHeldCursorPoint(&x);
    }
}
