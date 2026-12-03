#include "CLCDGfx.h"
#include "lgLcdBitmap160x43x1.h"

// From src/ThirdParty_LogitechLCD/0x0089B7F0_FUN_0089B7F0.cpp
// FUNCTION: 0x0089B7F0 CLCDGfx::~CLCDGfx
#pragma inline_depth(0)
namespace
{
void EmitCLCDGfxDtor(CLCDGfx *p)
{
    p->CLCDGfx::~CLCDGfx();
}
} // namespace
#pragma inline_depth()

// From src/ThirdParty_LogitechLCD/0x0089B800_CLCDGfx_Initialize.cpp
// FUNCTION: 0x0089B800
HRESULT CLCDGfx::Initialize(int width, int height)
{
    bitmapWidth = width;
    bitmapHeight = height;
    drawingDC = CreateCompatibleDC(0);
    if (!drawingDC)
    {
        Shutdown();
        return E_FAIL;
    }
    bitmapInfo = (BITMAPINFO *)::operator new(0x42c);
    if (!bitmapInfo)
    {
        Shutdown();
        return E_OUTOFMEMORY;
    }
    memset(bitmapInfo, 0, 0x42c);
    bitmapInfo->bmiHeader.biSize = 0x28;
    bitmapInfo->bmiHeader.biWidth = bitmapWidth;
    bitmapInfo->bmiHeader.biHeight = -bitmapHeight;
    bitmapInfo->bmiHeader.biPlanes = 1;
    bitmapInfo->bmiHeader.biBitCount = 8;
    bitmapInfo->bmiHeader.biCompression = 0;
    bitmapInfo->bmiHeader.biSizeImage = bitmapInfo->bmiHeader.biBitCount * bitmapHeight * bitmapWidth / 8;
    bitmapInfo->bmiHeader.biXPelsPerMeter = 0xc80;
    bitmapInfo->bmiHeader.biYPelsPerMeter = 0xc80;
    bitmapInfo->bmiHeader.biClrUsed = 0x100;
    bitmapInfo->bmiHeader.biClrImportant = 0x100;
    for (int i = 0; i < 256; ++i)
    {

        bitmapInfo->bmiColors[i].rgbRed = (i > 128 ? 255 : 0);
        bitmapInfo->bmiColors[i].rgbGreen = (i > 128 ? 255 : 0);
        bitmapInfo->bmiColors[i].rgbBlue = (i > 128 ? 255 : 0);
        bitmapInfo->bmiColors[i].rgbReserved = 0;
    }
    dibSection = CreateDIBSection(drawingDC, bitmapInfo, 0, &dibPixels, 0, 0);
    if (!dibSection)
    {
        Shutdown();
        return E_FAIL;
    }
    lcdScreen = new lgLcdBitmap160x43x1;
    if (!lcdScreen)
    {
        Shutdown();
        return E_OUTOFMEMORY;
    }
    return 0;
}
