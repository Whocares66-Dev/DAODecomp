#pragma once

#include <windows.h>
struct HWND__;

namespace Eclipse
{
class SplashScreen
{
  public:
    void Destroy();
    static int __stdcall WindowProc(HWND__ *hwnd, unsigned int msg, unsigned int wParam, int lParam);
    HWND hwnd;          // +0x00 (0x00C1D398)
    HBITMAP bitmap;     // +0x04 (0x00C1D39C)
    int *pixels;        // +0x08 (0x00C1D3A0)
    int *dibBits;       // +0x0C (0x00C1D3A4)
    HDC windowDC;       // +0x10 (0x00C1D3A8)
    HDC memoryDC;       // +0x14 (0x00C1D3AC)
    HBITMAP dibSection; // +0x18 (0x00C1D3B0)
    int width;          // +0x1C (0x00C1D3B4)
    int height;         // +0x20 (0x00C1D3B8)
    int windowX;        // +0x24 (0x00C1D3BC)
    int windowY;        // +0x28 (0x00C1D3C0)
};
} // namespace Eclipse
