// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR
#include "gfx/GFxShapeNoStyles.h"

// Virtual slot 3 thunk of GFxShapeNoStyles forwarding to GFxShapeNoStyles::PointTestLocal (0x0094C720).
// FUNCTION: 0x0094CA90
bool __fastcall FUN_0094CA90(const GFxShapeNoStyles* pthis, void*, const GPointF& pt, bool testShape, const GFxCharacter* pinst)
{
    return pthis->GFxShapeNoStyles::PointTestLocal(pt, testShape, pinst);
}
