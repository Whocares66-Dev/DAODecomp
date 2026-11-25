// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR /DWIN32 /DNDEBUG /D_WINDOWS
#include "gfx/GStandardAllocator.h"

// GAllocator slot 2: frees through FreeImpl (0x0041AED0) with aligned = false.
// FUNCTION: 0x0041B170
void GStandardAllocator::Free(void *memArg)
{
    FreeImpl(memArg, false);
}
