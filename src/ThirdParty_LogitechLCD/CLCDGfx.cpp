// FLAGS: /O2 /Ob2 /Oy /GS /EHsc /Gy /GF /MT /GR
#include "CLCDGfx.h"
#include "lgLcdBitmap160x43x1.h"

// FUNCTION: 0x0089B680
CLCDGfx::CLCDGfx()
    : bitmapWidth(0), bitmapHeight(0), lcdScreen(NULL), bitmapInfo(NULL), drawingDC(NULL), dibSection(NULL),
      previousBitmap(NULL), dibPixels(NULL)
{
}

// FUNCTION: 0x0089B6B0
void CLCDGfx::Shutdown()
{
    if (lcdScreen != NULL)
    {
        delete lcdScreen;
        lcdScreen = NULL;
    }
    if (dibSection != NULL)
    {
        DeleteObject(dibSection);
        dibSection = NULL;
        dibPixels = NULL;
    }
    previousBitmap = NULL;
    if (bitmapInfo != NULL)
    {
        ::operator delete(bitmapInfo);
        bitmapInfo = NULL;
    }
    if (drawingDC != NULL)
    {
        DeleteDC(drawingDC);
        drawingDC = NULL;
    }
    bitmapWidth = 0;
    bitmapHeight = 0;
}

// FUNCTION: 0x0089B710
void CLCDGfx::BeginDraw()
{
    if (previousBitmap == NULL)
    {
        previousBitmap = SelectObject(drawingDC, dibSection);
        SetTextColor(drawingDC, RGB(255, 255, 255));
        SetBkColor(drawingDC, RGB(0, 0, 0));
    }
}

// FUNCTION: 0x0089B750
void CLCDGfx::ClearScreen()
{
    RECT rc = {0, 0, bitmapWidth, bitmapHeight};
    FillRect(drawingDC, &rc, (HBRUSH)GetStockObject(BLACK_BRUSH));
}

// FUNCTION: 0x0089B790
void CLCDGfx::EndDraw()
{
    if (previousBitmap != NULL)
    {
        GdiFlush();
        SelectObject(drawingDC, previousBitmap);
        previousBitmap = NULL;
    }
}

// FUNCTION: 0x0089B7C0
lgLcdBitmap160x43x1 *CLCDGfx::GetLCDScreen()
{
    if (lcdScreen != NULL)
    {
        lcdScreen->hdr.Format = 1;
        memcpy(lcdScreen->pixels, dibPixels, bitmapWidth * bitmapHeight);
    }
    return lcdScreen;
}

// FUNCTION: 0x0089B7F0
CLCDGfx::~CLCDGfx()
{
    Shutdown();
}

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

HDC CLCDGfx::GetHDC()
{
    return drawingDC;
}

HBITMAP CLCDGfx::GetHBITMAP()
{
    return dibSection;
}

// FUNCTION: 0x0089B960 CLCDGfx::`scalar deleting destructor'
