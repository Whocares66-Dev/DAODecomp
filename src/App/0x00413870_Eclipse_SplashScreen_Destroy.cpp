#include <windows.h>

namespace ECMemory {
void __cdecl Free(void* p);
}

namespace Eclipse {

class SplashScreen {
public:
    void Destroy();
    HWND hwnd;
    HGDIOBJ obj4;
    void* mem8;
    int unkC;
    HDC hdc10;
    HGDIOBJ obj14;
    HGDIOBJ obj18;
};

}

// FUNCTION: 0x00413870
void Eclipse::SplashScreen::Destroy()
{
    if (this->hdc10 != 0) {
        ReleaseDC(this->hwnd, this->hdc10);
        this->hdc10 = 0;
    }
    if (this->hwnd != 0) {
        ShowWindow(this->hwnd, 0);
        DestroyWindow(this->hwnd);
        this->hwnd = 0;
    }
    if (this->obj4 != 0) {
        DeleteObject(this->obj4);
        this->obj4 = 0;
    }
    if (this->obj14 != 0) {
        DeleteObject(this->obj14);
        this->obj14 = 0;
    }
    if (this->obj18 != 0) {
        DeleteObject(this->obj18);
        this->obj18 = 0;
    }
    ECMemory::Free(this->mem8);
    this->mem8 = 0;
}
