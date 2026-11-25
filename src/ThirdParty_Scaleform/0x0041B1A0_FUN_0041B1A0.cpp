// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR /DWIN32 /DNDEBUG /D_WINDOWS
#include "gfx/GStandardAllocator.h"

// GAllocator slot 6: frees through FreeImpl (0x0041AED0) with aligned = true.
// FUNCTION: 0x0041B1A0
void GStandardAllocator::FreeAligned(void *memArg)
{
    FreeImpl(memArg, true);
}
