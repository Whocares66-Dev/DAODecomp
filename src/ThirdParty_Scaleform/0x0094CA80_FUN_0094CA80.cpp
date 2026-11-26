// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR
#include "gfx/GFxConstShapeNoStyles.h"

// Virtual slot 3 thunk of GFxConstShapeNoStyles forwarding to GFxConstShapeNoStyles::PointTestLocal (0x0094C540).
// FUNCTION: 0x0094CA80
bool __fastcall FUN_0094CA80(const GFxConstShapeNoStyles* pthis, void*, const GPointF& pt, bool testShape, const GFxCharacter* pinst)
{
    return pthis->GFxConstShapeNoStyles::PointTestLocal(pt, testShape, pinst);
}
