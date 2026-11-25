#include "D3DDriver/D3DGraphicsDriver.h"
#include <windows.h>

extern void* g_graphics;

namespace D3DDriver {

}

// FUNCTION: 0x00869BD0
void D3DDriver::D3DGraphicsDriver::ApplyWindowStyle()
{
    if (windowed) {
        SetWindowLongW(hwnd, -0x10, windowStyle);
    } else {
        SetWindowLongW(hwnd, -0x10, 0x90080000);
    }
    bool ok = ((bool (__thiscall*)(void*))((*(void***)g_graphics)[0xf8 / 4]))(g_graphics);
    if (ok) {
        ShowWindow(hwnd, 5);
    }
}
