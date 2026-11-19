// best attempt, score 8 (0 = match), Claude Haiku 5.5: 0 bytes differ (score 8 = only name warnings). Candidate is byte-exact. NAME: 0x00ADA4FC user32.dll!ClipCursor and 0x00ADA4AC user32.dll!ShowCursor cannot be declared as the library's names truthfully: the checker wants 'user32.dll!ClipCursor' (a dll-qualified name, not a valid C++ identifier); the Windows-SDK ClipCursor/ShowCursor declarations are the correct ones. Shapes that matched: if(cursorClipped){ClipCursor(&clipRect);}else{ClipCursor(0);} (a single ClipCursor with a ternary/phi gave xor eax instead of push 0); point pushed before Get: ((ECInput::RawInputWin32*)((Input::DeviceStates*)Input::DeviceStates::Get())->GetRawInputDevice())->SetHeldCursorPoint(&lastMouseX).
// Candidate for 0x00414700 Eclipse::PlatformWin32::ReleaseCursor. Check: python tools/daocheck.py <this file>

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

    int pad0[(0x34 - 0x04) / 4 + 0];
    RECT clipRect;
    int pad1[(0x58 - 0x44) / 4];
    char unk58;
    char unk59;
    char unk5A;
    char unk5B;
    char unk5C;
    bool cursorClipped;
    bool cursorHeld;
    char unk5F;
    int pad2[(0x94 - 0x60) / 4];
    int lastMouseX;
};
}

// FUNCTION: 0x00414700
void Eclipse::PlatformWin32::ReleaseCursor()
{
    if (cursorHeld) {
        if (cursorClipped) {
            ClipCursor(&clipRect);
        } else {
            ClipCursor(0);
        }
        ((ECInput::RawInputWin32*)((Input::DeviceStates*)Input::DeviceStates::Get())->GetRawInputDevice())->SetHeldCursorPoint(&lastMouseX);
        ShowCursor(1);
        cursorHeld = false;
    }
}
