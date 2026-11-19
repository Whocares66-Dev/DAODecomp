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
    char pad0[4];
    int cursorX;
    int cursorY;
};
}

namespace Eclipse {
class PlatformWin32 {
public:
    void HoldCursor();

    char pad0[0x34];
    RECT clipRect;
    char pad1[0x48 - 0x44];
    void* hwnd;
    char pad2[0x5E - 0x4C];
    bool cursorHeld;
};
}

// FUNCTION: 0x00414630
void Eclipse::PlatformWin32::HoldCursor()
{
    if (!cursorHeld) {
        RECT cr;
        RECT wr;
        GetWindowRect((HWND)hwnd, &wr);
        GetClientRect((HWND)hwnd, &cr);
        GetClipCursor(&clipRect);
        int half = ((wr.right - wr.left) - (cr.right - cr.left)) / 2;
        ECInput::RawInputWin32* raw = (ECInput::RawInputWin32*)((Input::DeviceStates*)Input::DeviceStates::Get())->GetRawInputDevice();
        RECT rc;
        int curX = raw->cursorX;
        int curY = raw->cursorY;
        rc.top = ((curY - cr.bottom) - half) + cr.top;
        rc.left = curX + wr.left + half;
        rc.top += wr.bottom;
        rc.bottom = rc.top + 1;
        rc.right = rc.left + 1;
        ClipCursor(&rc);
        int pt[2];
        int* point = pt;
        pt[0] = -1;
        pt[1] = -1;
        ((ECInput::RawInputWin32*)((Input::DeviceStates*)Input::DeviceStates::Get())->GetRawInputDevice())->SetHeldCursorPoint(point);
        ShowCursor(0);
        cursorHeld = true;
    }
}
