// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR
#include "gfx/GFxDrawingContext.h"

// Clears both fill styles on the drawing context's path packer.
// FUNCTION: 0x009DB770
void GFxDrawingContext::SetNoFill()
{
    PathPacker.SetFill0(0);
    PathPacker.SetFill1(0);
}
