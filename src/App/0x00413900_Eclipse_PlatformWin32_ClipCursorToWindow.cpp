#include <windows.h>

namespace Eclipse {
class PlatformWin32 {
public:
    void ClipCursorToWindow();
    char pad0[0x34];
    RECT clipRect;
    void* unk44;
    HWND hwnd;
    char pad1[0x5D - 0x4C];
    bool cursorClipped;
    bool cursorHeld;
};
}

// FUNCTION: 0x00413900
void Eclipse::PlatformWin32::ClipCursorToWindow()
{
    RECT windowRect;
    RECT clientRect;
    RECT clipRect;
    GetWindowRect(hwnd, &windowRect);
    GetClientRect(hwnd, &clientRect);
    int wr = windowRect.right;
    int half = ((clientRect.left - (windowRect.left + clientRect.right)) + wr) / 2;
    clipRect.left = windowRect.left + half;
    clipRect.right = wr - half;
    clipRect.bottom = windowRect.bottom - half;
    clipRect.top = ((clientRect.top - clientRect.bottom) - half) + windowRect.bottom;
    if (cursorHeld) {
        this->clipRect = clipRect;
        cursorClipped = true;
        return;
    }
    ClipCursor(&clipRect);
    cursorClipped = true;
}
