// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR /DWIN32 /DNDEBUG /D_WINDOWS
#include "gfx/GFxShape.h"

// FUNCTION: 0x00944880
GFxPathAllocator::~GFxPathAllocator()
{
    for (Page *curPageVar = pFirstPage; curPageVar;)
    {
        Page *nextPageVar = curPageVar->pNext;
        GFREE(curPageVar);
        curPageVar = nextPageVar;
    }
}

// FUNCTION: 0x00946320
UByte *GFxPathAllocator::AllocRawPath(UInt32 sizeInBytesArg)
{
    return AllocMemoryBlock(sizeInBytesArg, sizeInBytesArg);
}
