// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR /DWIN32 /DNDEBUG /D_WINDOWS
#include "gfx/GMemory.h"

extern GAllocator* DAT_00BF0DDC;

// Returns the active Scaleform memory allocator.
// FUNCTION: 0x004191C0
GAllocator* GSTDCALL GMemory::GetAllocator()
{
    return DAT_00BF0DDC;
}
