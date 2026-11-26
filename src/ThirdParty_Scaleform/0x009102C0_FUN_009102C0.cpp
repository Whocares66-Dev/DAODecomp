// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR
#include "gfx/GFxMovieDef.h"

// Emits GFxSetBackgroundColor::ExecuteState (slot 3, tail-jumps to virtual Execute at slot 1).
GFxSetBackgroundColor* Emit_GFxSetBackgroundColor()
{
    return new GFxSetBackgroundColor();
}

// FUNCTION: 0x009102C0 GFxSetBackgroundColor::ExecuteState
