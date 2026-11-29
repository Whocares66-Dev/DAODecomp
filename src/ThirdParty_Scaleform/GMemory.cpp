#include "gfx/GMemory.h"
#include "gfx/GStandardAllocator.h"

// The active allocator and the block allocator, with the default block
// allocator used when none is installed.
extern GAllocator *DAT_00BF0DDC;
extern GAllocator *DAT_00BF0DE4;
extern GStandardBlockAllocator DAT_00C1D3E8;

// FUNCTION: 0x004191C0
GAllocator *GSTDCALL GMemory::GetAllocator()
{
    return DAT_00BF0DDC;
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

// FUNCTION: 0x00419260
void GSTDCALL GMemory::FreeAligned(void *pmemBlock)
{
    DAT_00BF0DDC->FreeAligned(pmemBlock);
}
