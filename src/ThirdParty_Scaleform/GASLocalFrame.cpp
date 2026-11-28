// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR /DWIN32 /DNDEBUG /D_WINDOWS
#include "gfx/GFxAction.h"

// FUNCTION: 0x00933DD0
const GASValue *GASLocalFrame::GetArg(int index) const
{
    return &CallEnv->Bottom(CallFirstArgBottomIndex - index);
}
