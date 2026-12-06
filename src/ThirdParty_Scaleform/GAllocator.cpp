// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR
#include "gfx/GStandardAllocator.h"

// FUNCTION: 0x0041A9E0
void *GAllocator::AllocAligned(UPInt size, UPInt align, UPInt extra)
{
    if (!align)
        align = 4;
    UPInt shift = extra + 2;
    UByte *p = (UByte *)Alloc(size + shift + align - 1);
    if (!p)
        return 0;
    UByte *result = (UByte *)(((UPInt)(p + shift) + align - 1) & ~(align - 1)) - extra;
    *(UInt16 *)(result - 2) = (UInt16)(result - p);
    return result;
}

// FUNCTION: 0x0041AA30
void GAllocator::FreeAligned(void *pmemBlock)
{
    if (pmemBlock)
        Free((UByte *)pmemBlock - *(UInt16 *)((UByte *)pmemBlock - 2));
}
