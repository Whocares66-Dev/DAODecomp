#include <windows.h>

extern void* g_graphics;

namespace D3DDriver {
class D3DGraphicsDriver {
public:
    int pad0[0x130 / 4];
    bool windowed;                 // +0x130
    int pad1[(0x168 - 0x134) / 4];
    HWND hwnd;                     // +0x168
    int pad2[(0x170 - 0x16C) / 4];
    unsigned int windowStyle;      // +0x170
    void ApplyWindowStyle();
};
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
