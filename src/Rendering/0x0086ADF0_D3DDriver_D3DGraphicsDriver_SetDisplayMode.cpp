#include <windows.h>
#include <string.h>
#include "D3DDriver/D3DStateCache.h"  // verified class header (tools/adopt.py)

struct IDirect3DDevice9;

struct DisplayParams {
    int v[18];
};

namespace D3DDriver {

class D3DGraphicsDriverManager {
public:
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12();
    virtual void vf13();
    virtual void vf14();
    virtual void vf15();
    virtual void vf16();
    virtual bool FindBestCreationParameters(DisplayParams* in, DisplayParams* out, int* t, HWND hwnd, void* drv, int one);
};



class D3DGraphicsDriver {
public:
    int pad0[0x12c / 4];
    int* parameterCopy;                 // +0x12C
    bool windowed;                      // +0x130
    char pad1[0x164 - 0x131];
    D3DGraphicsDriverManager* manager;  // +0x164
    HWND hwnd;                          // +0x168
    int pad2[(0x1ac - 0x16c) / 4];
    D3DStateCache stateCache;           // +0x1AC
    void UpdateAspectCorrection();
    bool SetDisplayMode(int* width, int* height, bool windowed);
};
}

// FUNCTION: 0x0086ADF0
bool D3DDriver::D3DGraphicsDriver::SetDisplayMode(int* width, int* height, bool windowed)
{
    this->windowed = windowed;
    DisplayParams copy = *(DisplayParams*)parameterCopy;
    int t[15];
    t[0] = 1;
    t[2] = 1;
    t[3] = 0;
    t[6] = 0;
    t[13] = 0;
    t[14] = 0;
    copy.v[12] = windowed;
    copy.v[4] = *width;
    t[1] = 2;
    t[4] = 2;
    t[7] = 2;
    t[8] = 2;
    t[9] = 2;
    t[10] = 2;
    t[11] = 2;
    t[12] = 2;
    t[5] = 2;
    copy.v[5] = *height;
    bool result = manager->FindBestCreationParameters(&copy, &copy, t, hwnd, this, 1);
    *width = copy.v[4];
    *height = copy.v[5];
    HWND desk = GetDesktopWindow();
    RECT rc;
    GetClientRect(desk, &rc);
    SetWindowPos(hwnd, (HWND)-2,
                 (rc.right - *width - rc.left) / 2,
                 (rc.bottom - *height - rc.top) / 2,
                 0, 0, 1);
    stateCache.Reset(this);
    UpdateAspectCorrection();
    return result;
}
