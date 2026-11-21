#include <windows.h>
extern "C" void _ReadWriteBarrier();
#pragma intrinsic(_ReadWriteBarrier)

namespace Eclipse {
class PlatformWin32 {
public:
    HWND MakeWindow(int width, int height);

    char pad0[0x44];
    HINSTANCE unk44;
};
}

// FUNCTION: 0x00413B10
HWND Eclipse::PlatformWin32::MakeWindow(int width, int height)
{
    RECT desk;
    RECT win;
    HWND hWnd = GetDesktopWindow();
    GetClientRect(hWnd, &desk);
    SetRect(&win, 0, 0, width, height);
    AdjustWindowRectEx(&win, 0x80ca0000, 0, 0x40000);
    const long& top = win.top;
    const long& bottom = win.bottom;
    const long& right = win.right;
    const long& left = win.left;
    _ReadWriteBarrier();
    int y = (((top - bottom) - desk.top) + desk.bottom) / 2;
    int x = (((left - right) - desk.left) + desk.right) / 2;
    int w = right - left;
    int h = bottom - top;
    return CreateWindowExW(0x40000, L"DragonAge", L"DragonAge", 0x80ca0000,
        x, y, w, h,
        NULL, NULL, unk44, NULL);
}


