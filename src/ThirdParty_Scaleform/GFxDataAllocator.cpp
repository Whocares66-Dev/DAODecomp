// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR /DWIN32 /DNDEBUG /D_WINDOWS
#include "gfx/GFxMovieDef.h"

// FUNCTION: 0x009171F0
GFxDataAllocator::~GFxDataAllocator()
{
    while (pAllocations)
    {
        Block* next = pAllocations->pNext;
        GFREE_ALIGN(pAllocations);
        pAllocations = next;
    }
}
