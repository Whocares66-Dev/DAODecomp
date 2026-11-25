#include <intrin.h>
#define _interlockedbittestandset dao_windows_bittestandset
#define _interlockedbittestandreset dao_windows_bittestandreset
#include <windows.h>
#undef _interlockedbittestandset
#undef _interlockedbittestandreset
#include "Graphics.h"  // verified class header (tools/adopt.py)

#include "Eclipse/IGraphicsInternal.h"


extern Eclipse::IGraphicsInternal* g_graphics;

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
                int n = g_graphics->GetFrequency() - 1;
                out[1] = (pt.y >= n);
            }
            return true;
        }
    }
    return false;
}
