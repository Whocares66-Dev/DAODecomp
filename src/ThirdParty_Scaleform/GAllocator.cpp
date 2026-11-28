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

// The default allocator instance (0x00C1D430; its GLock at +0x550). Its atexit
// destructor and GAllocator's scalar deleting destructor are compiler-made;
// they belong with the GMemory unit (0x00419160..0x00419240) when that unit is
// restored.
// FUNCTION: 0x00419160 GAllocator::`scalar deleting destructor'
// FUNCTION: 0x00AD52E0 `dynamic atexit destructor for 'GDefaultAllocatorInstance''
static GStandardAllocator GDefaultAllocatorInstance;
