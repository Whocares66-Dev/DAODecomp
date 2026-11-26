// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR /DWIN32 /DNDEBUG /D_WINDOWS
#include "gfx/GStandardAllocator.h"

// From src/ThirdParty_Scaleform/0x0041B170_FUN_0041B170.cpp
// FUNCTION: 0x0041B170
void GStandardAllocator::Free(void *memArg)
{
    FreeImpl(memArg, false);
}

// From src/ThirdParty_Scaleform/0x0041B1A0_FUN_0041B1A0.cpp
// FUNCTION: 0x0041B1A0
void GStandardAllocator::FreeAligned(void *memArg)
{
    FreeImpl(memArg, true);
}
