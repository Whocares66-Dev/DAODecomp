#include <intrin.h>
#define _interlockedbittestandset dao_windows_bittestandset
#define _interlockedbittestandreset dao_windows_bittestandreset
#include <windows.h>
#undef _interlockedbittestandset
#undef _interlockedbittestandreset
#include "Graphics.h"  // verified class header (tools/adopt.py)

class IGraphicsInternal {
public:
    virtual void vf00();
    virtual void vf04();
    virtual void vf08();
    virtual void vf0C();
    virtual void vf10();
    virtual void vf14();
    virtual void vf18();
    virtual void vf1C();
    virtual void vf20();
    virtual void vf24();
    virtual void vf28();
    virtual void vf2C();
    virtual void vf30();
    virtual void vf34();
    virtual void vf38();
    virtual int vf3C();
    virtual int vf40();
};

extern IGraphicsInternal* g_graphics;

namespace Eclipse {
class PlatformWin32 {
public:
    bool GetCursorEdge(int* out);

    char pad0[0x48];
    void* unk48;
};
}

// FUNCTION: 0x004139C0
bool Eclipse::PlatformWin32::GetCursorEdge(int* out)
{
    POINT pt;
    if (GetCursorPos(&pt) == 1) {
        if (ScreenToClient((HWND)unk48, &pt) != 0) {
            if (pt.x <= 0) {
                out[0] = -1;
            } else {
                int n = g_graphics->vf40() - 1;
                out[0] = (pt.x >= n);
            }
            if (pt.y <= 0) {
                out[1] = -1;
            } else {
                int n = g_graphics->vf3C() - 1;
                out[1] = (pt.y >= n);
            }
            return true;
        }
    }
    return false;
}
