// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR
#include "gfx/GMemory.h"
#include "gfx/GStandardAllocator.h"

// The active allocator, debug allocator and block allocator, with the
// defaults used when none is installed.
// FUNCTION: 0x00419160 GAllocator::`scalar deleting destructor'
// FUNCTION: 0x00419180 GDebugAllocator::`scalar deleting destructor'
// FUNCTION: 0x00ACE3A0 `dynamic initializer for 'GDefaultAllocatorInstance''
// FUNCTION: 0x00ACE3C0 `dynamic initializer for 'GDefaultBlockAllocatorInstance''
// FUNCTION: 0x00ACE3E0 `dynamic initializer for 'GDefaultDebugAllocatorInstance''
// FUNCTION: 0x00AD52D0 `dynamic atexit destructor for 'GDefaultDebugAllocatorInstance''
// FUNCTION: 0x00AD52E0 `dynamic atexit destructor for 'GDefaultAllocatorInstance''
// FUNCTION: 0x00AD5300 `dynamic atexit destructor for 'GDefaultBlockAllocatorInstance''
GStandardAllocator GDefaultAllocatorInstance;
GStandardBlockAllocator GDefaultBlockAllocatorInstance;
GDebugAllocator GDefaultDebugAllocatorInstance;
GAllocator *g_pGMemoryAllocator = &GDefaultAllocatorInstance;
GDebugAllocator *g_pGMemoryDebugAllocator = &GDefaultDebugAllocatorInstance;
GAllocator *g_pGMemoryBlockAllocator = &GDefaultBlockAllocatorInstance;

// Installs the allocator; a null allocator restores the default one.
// FUNCTION: 0x004191A0
void GSTDCALL GMemory::SetAllocator(GAllocator *pallocator)
{
    g_pGMemoryAllocator = pallocator;
    if (pallocator == 0)
        g_pGMemoryAllocator = &GDefaultAllocatorInstance;
}

// FUNCTION: 0x004191C0
GAllocator *GSTDCALL GMemory::GetAllocator()
{
    return g_pGMemoryAllocator;
}

// FUNCTION: 0x004191D0
void GSTDCALL GMemory::SetDebugAllocator(GDebugAllocator *pallocator)
{
    g_pGMemoryDebugAllocator = pallocator;
    if (pallocator == 0)
        g_pGMemoryDebugAllocator = &GDefaultDebugAllocatorInstance;
}

// Installs the block allocator; a null allocator restores the default one.
// FUNCTION: 0x004191F0
void GSTDCALL GMemory::SetSystemAllocator(GAllocator *pallocator)
{
    g_pGMemoryBlockAllocator = pallocator;
    if (pallocator == 0)
        g_pGMemoryBlockAllocator = &GDefaultBlockAllocatorInstance;
}

// FUNCTION: 0x00419210
GAllocator *GSTDCALL GMemory::GetBlockAllocator()
{
    return g_pGMemoryBlockAllocator;
}

// FUNCTION: 0x00419220
void *GSTDCALL GMemory::Alloc(UPInt size)
{
    return g_pGMemoryAllocator->Alloc(size);
}

// FUNCTION: 0x00419230
void *GSTDCALL GMemory::Realloc(void *pmemBlock, UPInt newSize)
{
    return g_pGMemoryAllocator->Realloc(pmemBlock, newSize);
}

// FUNCTION: 0x00419240
void GSTDCALL GMemory::Free(void *pmemBlock)
{
    g_pGMemoryAllocator->Free(pmemBlock);
}

// FUNCTION: 0x00419250
void *GSTDCALL GMemory::AllocAligned(UPInt size, UPInt align, UPInt extra)
{
    return g_pGMemoryAllocator->AllocAligned(size, align, extra);
}

// FUNCTION: 0x00419260
void GSTDCALL GMemory::FreeAligned(void *pmemBlock)
{
    g_pGMemoryAllocator->FreeAligned(pmemBlock);
}
