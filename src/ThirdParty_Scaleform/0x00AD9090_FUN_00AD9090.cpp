#include "GRefCountBaseImpl.h"  // verified class header (tools/adopt.py)
#include "GFxResource.h"  // verified class header (tools/adopt.py)


extern int DAT_00C3FB14;
extern GFxResource* DAT_00C3FB18;
struct GFxTextureGlyph { static int vftable; };
extern GRefCountBaseImpl DAT_00C3FB04;
// FUNCTION: 0x00AD9090
void FUN_00AD9090() {
    *reinterpret_cast<void**>(&DAT_00C3FB04) = &GFxTextureGlyph::vftable;
    if (DAT_00C3FB14 == 0 && DAT_00C3FB18 != 0)
        DAT_00C3FB18->Release();
    DAT_00C3FB04.~GRefCountBaseImpl();
}
