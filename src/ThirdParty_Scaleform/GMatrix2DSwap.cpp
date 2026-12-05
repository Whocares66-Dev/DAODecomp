// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR
#include "gfx/GMatrix2D.h"

#pragma inline_depth(0)
void EmitGMatrix2DSwap(GMatrix2D *a, GMatrix2D *b)
{
    a->Swap(b);
}
#pragma inline_depth()

// FUNCTION: 0x00402AB0 GMatrix2D::Swap
