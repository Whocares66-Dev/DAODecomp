#include "ECPrivate/Block.h"
#include "ECPrivate/MemoryManager.h"
#include "Multithreading/ScopedLock.h"

static __forceinline void *PoolAlignAddress(void *p, unsigned int shift)
{
    __int64 mask = static_cast<int>((1 << shift) - 1);
    unsigned int address = reinterpret_cast<unsigned int>(p);
    unsigned int alignmentMask = static_cast<unsigned int>(mask);
    return reinterpret_cast<void *>((address + alignmentMask) & ~alignmentMask);
}

// From src/Core/0x004B97F0_ECPrivate_Block_GetFooter.cpp
// FUNCTION: 0x004B97F0
void *ECPrivate::Block::GetFooter(void *block)
{
    if (block != 0)
    {
        return (char *)block + ((Block *)block)->size - 8;
    }
    return 0;
}

// From src/Core/0x004B9880_ECPrivate_Block_GetFooterTag.cpp
// FUNCTION: 0x004B9880
unsigned int ECPrivate::Block::GetFooterTag(void *block)
{
    void *footer = GetFooter(block);
    if (footer != 0)
    {
        return *(unsigned int *)((char *)footer + 4);
    }
    return 0;
}

// From src/Core/0x004B9A00_ECPrivate_Block_TryMerge.cpp
// FUNCTION: 0x004B9A00
bool ECPrivate::Block::TryMerge(void *a, void *b)
{
    Block *block;
    Block *other;
    if (b < a)
    {
        block = (Block *)b;
        other = (Block *)a;
    }
    else
    {
        block = (Block *)a;
        other = (Block *)b;
    }
    if (block != 0 && other != 0 && (char *)block + block->size == (char *)other)
    {
        unsigned int size = other->size + block->size;
        block->size = size;
        unsigned int *footer = (unsigned int *)GetFooter(block);
        *footer = size;
        return true;
    }
    return false;
}

// From src/Core/0x004B9A50_ECPrivate_Block_SetFooter.cpp
// FUNCTION: 0x004B9A50
void ECPrivate::Block::SetFooter(void *block, unsigned int size, unsigned int tag)
{
    unsigned int *footer = (unsigned int *)GetFooter(block);
    footer[0] = size;
    footer[1] = tag;
}

// GrowBlock and Allocate keep the block pointer in EDX across GetFooter in VC8.
// FUNCTION: 0x004BA070
void ECPrivate::Pool::GrowBlock(void *block, int delta)
{
    if (block != 0)
    {
        Block *current = static_cast<Block *>(block);
        Block *allocator = reinterpret_cast<Block *>(this);
        const unsigned int *footer = static_cast<const unsigned int *>(allocator->GetFooter(block));
        current->size += delta;
        allocator->SetFooter(block, current->size, footer[1]);
    }
}

// FUNCTION: 0x004BA880
void *ECPrivate::Pool::Allocate(unsigned int size, unsigned int tagB, unsigned int tagA, int alignShift)
{
    Multithreading::ScopedLock lock(&mutex, false);
    lock.Lock(-1);
    if (alignShift == -1)
    {
        alignShift = this->alignShift;
    }
    unsigned int rounded = (size + 3) & 0xfffffffc;
    Block *block = static_cast<Block *>(FindFreeBlock(rounded, alignShift));
    if (block != 0)
    {
        RemoveFreeBlock(block);

        unsigned int minSize = granule;
        unsigned char *start = reinterpret_cast<unsigned char *>(block);
        unsigned char *end = static_cast<unsigned char *>(PoolAlignAddress(start + 0x10, alignShift));
        unsigned int need = end - start + rounded + 8;
        if (minSize > need)
        {
            need = minSize;
        }
        if (block->size > minSize + need)
        {
            void *rest = SplitBlock(block, need);
            AddFreeBlock(rest);
        }
        block->shift = static_cast<unsigned char>(alignShift);
        block->flags = 1;
        unsigned char *aligned = static_cast<unsigned char *>(AlignBlock(block, alignShift));
        Block *allocator = reinterpret_cast<Block *>(this);
        unsigned int *footer = static_cast<unsigned int *>(allocator->GetFooter(aligned));
        footer[1] = size;
        return PoolAlignAddress(aligned + 0x10, alignShift);
    }
    return 0;
}
