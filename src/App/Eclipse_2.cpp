#include <windows.h>
#include "Eclipse/IGraphicsInternal.h"
#include "Eclipse/IGraphicsInternal.h"  // verified class header (tools/adopt.py)

extern Eclipse::IGraphicsInternal* g_graphics;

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

extern Eclipse::IGraphicsInternal* g_graphics;

namespace Eclipse {

// From src/App/0x00413900_Eclipse_PlatformWin32_ClipCursorToWindow.cpp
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

// From src/App/0x0052BD90_Eclipse_CreateGraphics.cpp
// FUNCTION: 0x0052BD90
void* __cdecl CreateGraphics() {
    g_graphics = new Eclipse::IGraphicsInternal();
    return g_graphics;
}

// From src/App/0x0052BE10_Eclipse_DestroyGraphics.cpp
// FUNCTION: 0x0052BE10
void __cdecl DestroyGraphics(void) {
    if (g_graphics) {
        delete g_graphics;
        g_graphics = 0;
    }
}
}
