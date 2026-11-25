#include "D3DDriver/D3DGraphicsDriverManager.h"
#include "D3DDriver/D3DGraphicsDriver.h"



// FUNCTION: 0x00869A90
bool D3DDriver::D3DGraphicsDriver::ToggleFullscreen()
{
    windowed = (windowed == false);
    CreationParameters settings = *(CreationParameters*)parameterCopy;
    int nowWindowed = (settings.pp.Windowed == 0);
    int mode[15];
    mode[0] = 1;
    mode[1] = 2;
    mode[2] = 1;
    mode[3] = 0;
    mode[4] = 2;
    settings.pp.Windowed = nowWindowed;
    mode[6] = 0;
    mode[7] = 2;
    mode[8] = 2;
    mode[9] = 2;
    mode[10] = 2;
    mode[11] = 2;
    mode[12] = 2;
    mode[13] = 0;
    mode[14] = 0;
    int left, top, right, bottom;
    if (nowWindowed != 0) {
        left = windowedRect.left;
        top = windowedRect.top;
        right = windowedRect.right;
        bottom = windowedRect.bottom;
    } else {
        left = fullscreenRect.left;
        top = fullscreenRect.top;
        right = fullscreenRect.right;
        bottom = fullscreenRect.bottom;
    }
    int w = right - left;
    int h = bottom - top;
    if (w > 0 && h > 0) {
        mode[5] = 2;
        settings.pp.BackBufferWidth = w;
        settings.pp.BackBufferHeight = h;
    } else {
        mode[5] = 0;
    }
    return manager->FindBestCreationParameters(&settings, (int*)&settings, mode, hwnd, this, true);
}
