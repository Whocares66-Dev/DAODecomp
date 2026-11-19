#include <windows.h>

namespace Eclipse {

class SplashScreen {
public:
    static int __stdcall WindowProc(void* hwnd, unsigned int msg, unsigned int wParam, int lParam);
    HWND hwnd;
    HGDIOBJ obj4;
    void* mem8;
    int unkC;
    HDC hdc10;
    HGDIOBJ obj14;
    HGDIOBJ obj18;
};

extern HDC g_splashMemoryDC;
extern HDC g_splashWindowDC;
extern int g_splashWidth;
extern int g_splashHeight;
extern int g_splashWindowX;
extern int g_splashWindowY;
extern int* g_splashPixels;
extern int* g_splashDibBits;

}

// FUNCTION: 0x00413BD0
int __stdcall Eclipse::SplashScreen::WindowProc(void* hwnd, unsigned int msg, unsigned int wParam, int lParam)
{
    if (msg != 0x14) {
        return DefWindowProcW((HWND)hwnd, msg, wParam, lParam);
    }
    HDC hdcSrc = GetDC(0);
    BitBlt(Eclipse::g_splashMemoryDC, 0, 0, Eclipse::g_splashWidth, Eclipse::g_splashHeight, hdcSrc,
           Eclipse::g_splashWindowX, Eclipse::g_splashWindowY, 0xcc0020);
    ReleaseDC(0, hdcSrc);
    int* pix = Eclipse::g_splashPixels;
    int* dib = Eclipse::g_splashDibBits;
    for (unsigned x = 0; x < (unsigned)Eclipse::g_splashWidth; ++x) {
        for (unsigned y = 0; y < (unsigned)Eclipse::g_splashHeight; ++y) {
            unsigned idx = Eclipse::g_splashWidth * y + x;
            dib[idx] = pix[idx];
        }
    }
    BitBlt(Eclipse::g_splashWindowDC, 0, 0, Eclipse::g_splashWidth, Eclipse::g_splashHeight,
           Eclipse::g_splashMemoryDC, 0, 0, 0xcc0020);
    return 1;
}
