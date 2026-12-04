#pragma once

#include <windows.h>
#include <string.h>

struct lgLcdBitmap160x43x1;

class CLCDGfx
{
  public:
    CLCDGfx(); // 0x0089B680
    virtual ~CLCDGfx()
    {
        Shutdown();
    } // slot 0, 0x0089B960
    void Shutdown();
    HRESULT Initialize(int width, int height);
    void BeginDraw();
    void ClearScreen();
    void EndDraw();
    HDC GetHDC();
    HBITMAP GetHBITMAP();
    lgLcdBitmap160x43x1 *GetLCDScreen();
    int bitmapWidth;                // +0x4
    int bitmapHeight;               // +0x8
    lgLcdBitmap160x43x1 *lcdScreen; // +0xC
    BITMAPINFO *bitmapInfo;         // +0x10
    HDC drawingDC;                  // +0x14
    HBITMAP dibSection;             // +0x18
    HGDIOBJ previousBitmap;         // +0x1C
    void *dibPixels;                // +0x20
};
