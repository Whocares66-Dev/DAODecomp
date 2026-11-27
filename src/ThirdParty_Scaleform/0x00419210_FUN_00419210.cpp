// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR
#include "gfx/GMemory.h"

extern GAllocator* DAT_00BF0DE4;

// Returns the active system allocator pointer.
// FUNCTION: 0x00419210
GAllocator* GSTDCALL GMemory::GetAllocator()
{
    return DAT_00BF0DE4;
}
