// Candidate for 0x0052BE10 Eclipse::DestroyGraphics. Check: python tools/daocheck.py <this file>

#include "Eclipse/IGraphicsInternal.h"  // verified class header (tools/adopt.py)

extern Eclipse::IGraphicsInternal* g_graphics;

namespace Eclipse {
// FUNCTION: 0x0052BE10
void __cdecl DestroyGraphics(void) {
    if (g_graphics) {
        delete g_graphics;
        g_graphics = 0;
    }
}
}
