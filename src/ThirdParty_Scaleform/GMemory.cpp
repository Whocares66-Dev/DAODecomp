#include "gfx/GMemory.h"
#include "gfx/GStandardAllocator.h"

// The active allocator, debug allocator and block allocator, with the
// defaults used when none is installed.
extern GDebugAllocator DAT_00BF0DE8;
extern GStandardBlockAllocator DAT_00C1D3E8;
extern GStandardAllocator DAT_00C1D430;
GAllocator *DAT_00BF0DDC = &DAT_00C1D430;
GDebugAllocator *DAT_00BF0DE0 = &DAT_00BF0DE8;
GAllocator *DAT_00BF0DE4 = &DAT_00C1D3E8;

// Installs the allocator; a null allocator restores the default one.
// FUNCTION: 0x004191A0
void GSTDCALL GMemory::SetAllocator(GAllocator *pallocator)
{
    DAT_00BF0DDC = pallocator;
    if (pallocator == 0)
        DAT_00BF0DDC = &DAT_00C1D430;
}

// FUNCTION: 0x004191C0
GAllocator *GSTDCALL GMemory::GetAllocator()
{
    return DAT_00BF0DDC;
}

// FUNCTION: 0x004191D0
void GSTDCALL GMemory::SetDebugAllocator(GDebugAllocator *pallocator)
{
    DAT_00BF0DE0 = pallocator;
    if (pallocator == 0)
        DAT_00BF0DE0 = &DAT_00BF0DE8;
}

// Installs the block allocator; a null allocator restores the default one.
// FUNCTION: 0x004191F0
void GSTDCALL GMemory::SetSystemAllocator(GAllocator *pallocator)
{
    DAT_00BF0DE4 = pallocator;
    if (pallocator == 0)
        DAT_00BF0DE4 = &DAT_00C1D3E8;
}

// FUNCTION: 0x00419210
GAllocator *GSTDCALL GMemory::GetBlockAllocator()
{
    return DAT_00BF0DE4;
}

// FUNCTION: 0x00419220
void *GSTDCALL GMemory::Alloc(UPInt size)
{
    return DAT_00BF0DDC->Alloc(size);
}

// FUNCTION: 0x00419230
void *GSTDCALL GMemory::Realloc(void *pmemBlock, UPInt newSize)
{
    return DAT_00BF0DDC->Realloc(pmemBlock, newSize);
}

// FUNCTION: 0x00419240
void GSTDCALL GMemory::Free(void *pmemBlock)
{
    DAT_00BF0DDC->Free(pmemBlock);
}

// FUNCTION: 0x00419250
void *GSTDCALL GMemory::AllocAligned(UPInt size, UPInt align, UPInt extra)
{
    return DAT_00BF0DDC->AllocAligned(size, align, extra);
}

// FUNCTION: 0x00419260
void GSTDCALL GMemory::FreeAligned(void *pmemBlock)
{
    DAT_00BF0DDC->FreeAligned(pmemBlock);
}
