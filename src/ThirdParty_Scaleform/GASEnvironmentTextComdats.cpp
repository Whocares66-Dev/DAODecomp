// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR /DWIN32 /DNDEBUG /D_WINDOWS
#include "gfx/GFxObject.h"
#include "gfx/GFunctions.h"
#include "gfx/GFxAction.h"

// The action object calls this overload out of line (0x0093F404); in a unit that also emits the const char *
// overload the two compile to the same bytes, so the address is checked here where only this one is emitted.
// FUNCTION: 0x0092FD10 GASEnvironment::CreateString
GASString (GASEnvironment::*MakeActionStringFromWide())(const wchar_t *) const
{
    return &GASEnvironment::CreateString;
}
