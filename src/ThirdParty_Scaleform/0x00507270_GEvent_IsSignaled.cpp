// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR /DWIN32 /DNDEBUG /D_WINDOWS
#include "gfx/GThreads.h"

// FUNCTION: 0x00507270
bool GEvent::IsSignaled() const
{
    return State;
}
