#pragma once

#include <windows.h>

namespace Eclipse
{
class SplashScreen
{
  public:
    void Destroy();
    static int __stdcall WindowProc(void *hwnd, unsigned int msg, unsigned int wParam, int lParam);
    HWND hwnd;     // +0x0 own, 2 files [width from tsv]
    HGDIOBJ obj4;  // +0x4 own, 2 files [width from tsv]
    void *mem8;    // +0x8 own, 2 files
    int *dibBits;  // +0xC: Eclipse::g_splashDibBits (0x00C1D3A4)
    HDC hdc10;     // +0x10 own, 2 files [width from tsv]
    HGDIOBJ obj14; // +0x14 own, 2 files [width from tsv]
    HGDIOBJ obj18; // +0x18 own, 2 files [width from tsv]
};
} // namespace Eclipse
