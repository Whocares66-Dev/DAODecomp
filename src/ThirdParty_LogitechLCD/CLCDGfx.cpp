#include "CLCDGfx.h"

// From src/ThirdParty_LogitechLCD/0x0089B7F0_FUN_0089B7F0.cpp
// FUNCTION: 0x0089B7F0
CLCDGfx::~CLCDGfx()
{
    Shutdown();
}

// From src/ThirdParty_LogitechLCD/0x0089B800_CLCDGfx_Initialize.cpp
// FUNCTION: 0x0089B800
HRESULT CLCDGfx::Initialize(int width, int height)
{
    unk4 = width;
    unk8 = height;
    unk14 = CreateCompatibleDC(0);
    if (!unk14)
    {
        Shutdown();
        return E_FAIL;
    }
    unk10 = (BITMAPINFO *)::operator new(0x42c);
    if (!unk10)
    {
        Shutdown();
        return E_OUTOFMEMORY;
    }
    memset(unk10, 0, 0x42c);
    unk10->bmiHeader.biSize = 0x28;
    unk10->bmiHeader.biWidth = unk4;
    unk10->bmiHeader.biHeight = -unk8;
    unk10->bmiHeader.biPlanes = 1;
    unk10->bmiHeader.biBitCount = 8;
    unk10->bmiHeader.biCompression = 0;
    unk10->bmiHeader.biSizeImage = unk10->bmiHeader.biBitCount * unk8 * unk4 / 8;
    unk10->bmiHeader.biXPelsPerMeter = 0xc80;
    unk10->bmiHeader.biYPelsPerMeter = 0xc80;
    unk10->bmiHeader.biClrUsed = 0x100;
    unk10->bmiHeader.biClrImportant = 0x100;
    for (int i = 0; i < 256; ++i)
    {

        unk10->bmiColors[i].rgbRed = (i > 128 ? 255 : 0);
        unk10->bmiColors[i].rgbGreen = (i > 128 ? 255 : 0);
        unk10->bmiColors[i].rgbBlue = (i > 128 ? 255 : 0);
        unk10->bmiColors[i].rgbReserved = 0;
    }
    unk18 = CreateDIBSection(unk14, unk10, 0, &unk20, 0, 0);
    if (!unk18)
    {
        Shutdown();
        return E_FAIL;
    }
    unkC = ::operator new(0x1ae4);
    if (!unkC)
    {
        Shutdown();
        return E_OUTOFMEMORY;
    }
    return 0;
}
