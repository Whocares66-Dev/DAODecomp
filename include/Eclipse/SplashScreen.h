#pragma once

#include <windows.h>

namespace Eclipse
{
class SplashScreen
{
  public:
    void Destroy();
    static int __stdcall WindowProc(void *hwnd, unsigned int msg, unsigned int wParam, int lParam);
    HWND hwnd;     // +0x0
    HGDIOBJ obj4;  // +0x4
    void *mem8;    // +0x8
    int *dibBits;  // +0xC: Eclipse::g_splashDibBits (0x00C1D3A4)
    HDC hdc10;     // +0x10
    HGDIOBJ obj14; // +0x14
    HGDIOBJ obj18; // +0x18
};
} // namespace Eclipse
