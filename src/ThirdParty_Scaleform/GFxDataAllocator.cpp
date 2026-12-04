// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR /DWIN32 /DNDEBUG /D_WINDOWS
#include "gfx/GFxMovieDef.h"
#include <new>

// FUNCTION: 0x009171E0
inline __declspec(noinline) GFxDataAllocator::GFxDataAllocator() : pAllocations(NULL)
{
    pCurrent = NULL;
    BytesLeft = 0;
}

GFxDataAllocator *EmitGFxDataAllocatorCtor(void *mem)
{
    return ::new (mem) GFxDataAllocator();
}

// FUNCTION: 0x009171F0
GFxDataAllocator::~GFxDataAllocator()
{
    while (pAllocations)
    {
        Block *next = pAllocations->pNext;
        GFREE(pAllocations);
        pAllocations = next;
    }
}

// FUNCTION: 0x00917220
void *GFxDataAllocator::AllocIndividual(size_t size)
{
    Block *block = static_cast<Block *>(GMemory::Alloc(size + sizeof(Block)));
    if (!block)
        return 0;
    block->pNext = pAllocations;
    pAllocations = block;
    return block + 1;
}

// FUNCTION: 0x00917640
void *GFxDataAllocator::OverflowAlloc(size_t size)
{
    if (size > BlockSize / 2)
        return AllocIndividual(size);
    if (size > BytesLeft)
    {
        Block *block = static_cast<Block *>(GMemory::Alloc(BlockSize + sizeof(Block)));
        if (!block)
            return 0;
        block->pNext = pAllocations;
        pAllocations = block;
        pCurrent = reinterpret_cast<UByte *>(block + 1);
        BytesLeft = BlockSize;
    }
    UByte *result = pCurrent;
    BytesLeft -= size;
    pCurrent += size;
    return result;
}
