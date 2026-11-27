// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR
#include "gfx/GFxConstShapeNoStyles.h"

// Virtual slot 5 thunk of GFxConstShapeNoStyles forwarding to GFxConstShapeNoStyles::ComputeBound (0x00948F80).
// FUNCTION: 0x00949730
void __fastcall FUN_00949730(const GFxConstShapeNoStyles* pthis, void*, GRectF* out)
{
    pthis->GFxConstShapeNoStyles::ComputeBound(out);
}
