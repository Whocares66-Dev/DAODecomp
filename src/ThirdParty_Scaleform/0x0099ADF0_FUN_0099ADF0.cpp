// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR /DWIN32 /DNDEBUG /D_WINDOWS
#include "gfx/GFxAction.h"
#include "gfx/GFxObject.h"

// Initializes the listener flag on a GASObject.
// FUNCTION: 0x0099ADF0
void GASObject::Init()
{
    IsListenerSet = false;
}
