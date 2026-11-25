// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR /DWIN32 /DNDEBUG /D_WINDOWS
#include "gfx/GFxAction.h"
#include "gfx/GFxObject.h"

// FUNCTION: 0x00920690
bool GASObject::DoesImplement(GASEnvironment*, const GASObject* rototypeArg) const
{
    return this == rototypeArg;
}
