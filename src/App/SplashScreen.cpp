#include "Eclipse/SplashScreen.h"

namespace ECMemory
{
void __cdecl Free(void *p);
}

namespace Eclipse
{
extern HDC g_splashMemoryDC;
}

namespace Eclipse
{
extern HDC g_splashWindowDC;
}

namespace Eclipse
{
extern int g_splashWidth;
}

namespace Eclipse
{
extern int g_splashHeight;
}

namespace Eclipse
{
extern int g_splashWindowX;
}

namespace Eclipse
{
extern int g_splashWindowY;
}

namespace Eclipse
{
extern int *g_splashPixels;
}

namespace Eclipse
{
extern int *g_splashDibBits;
}

// From src/App/0x00413870_Eclipse_SplashScreen_Destroy.cpp
// FUNCTION: 0x00413870
void Eclipse::SplashScreen::Destroy()
{
    if (this->hdc10 != 0)
    {
        ReleaseDC(this->hwnd, this->hdc10);
        this->hdc10 = 0;
    }
    if (this->hwnd != 0)
    {
        ShowWindow(this->hwnd, 0);
        DestroyWindow(this->hwnd);
        this->hwnd = 0;
    }
    if (this->obj4 != 0)
    {
        DeleteObject(this->obj4);
        this->obj4 = 0;
    }
    if (this->obj14 != 0)
    {
        DeleteObject(this->obj14);
        this->obj14 = 0;
    }
    if (this->obj18 != 0)
    {
        DeleteObject(this->obj18);
        this->obj18 = 0;
    }
    ECMemory::Free(this->mem8);
    this->mem8 = 0;
}

// From src/App/0x00413BD0_Eclipse_SplashScreen_WindowProc.cpp
// FUNCTION: 0x00413BD0
int __stdcall Eclipse::SplashScreen::WindowProc(void *hwnd, unsigned int msg, unsigned int wParam, int lParam)
{
    if (msg != 0x14)
    {
        return DefWindowProcW((HWND)hwnd, msg, wParam, lParam);
    }
    HDC hdcSrc = GetDC(0);
    BitBlt(Eclipse::g_splashMemoryDC, 0, 0, Eclipse::g_splashWidth, Eclipse::g_splashHeight, hdcSrc,
           Eclipse::g_splashWindowX, Eclipse::g_splashWindowY, 0xcc0020);
    ReleaseDC(0, hdcSrc);
    int *pix = Eclipse::g_splashPixels;
    int *dib = Eclipse::g_splashDibBits;
    for (unsigned x = 0; x < (unsigned)Eclipse::g_splashWidth; ++x)
    {
        for (unsigned y = 0; y < (unsigned)Eclipse::g_splashHeight; ++y)
        {
            unsigned idx = Eclipse::g_splashWidth * y + x;
            dib[idx] = pix[idx];
        }
    }
    BitBlt(Eclipse::g_splashWindowDC, 0, 0, Eclipse::g_splashWidth, Eclipse::g_splashHeight, Eclipse::g_splashMemoryDC,
           0, 0, 0xcc0020);
    return 1;
}
