#include <windows.h>
#include <stdio.h>
#include <stdarg.h>
#include <wchar.h>
#include "ECPrivate/MemoryManager.h"

// FUNCTION: 0x004B8B90
ECPrivate::Pool *ECPrivate::MemoryManager::FindPoolContaining(void *ptr)
{
    unsigned int i = 0;
    do
    {
        if (poolSlots[i] != 0)
        {
            if (poolSlots[i]->ContainsAddress(ptr))
            {
                return poolSlots[i];
            }
        }
        i = i + 1;
    } while (i < 4);
    return 0;
}

namespace ECPrivate
{
// FUNCTION: 0x004B8C60
void LogPrintf(const wchar_t *fmt, ...)
{
    static FILE *s_file;
    wchar_t buf[2048];
    if (fmt != 0)
    {
        va_list args;
        va_start(args, fmt);
        size_t count = _vswprintf(buf, fmt, args);
        if (s_file != 0 && count > 0)
        {
            fwrite(buf, 2, count, s_file);
            fflush(s_file);
            return;
        }
        OutputDebugStringW(buf);
    }
}

} // namespace ECPrivate

// FUNCTION: 0x004B9100
ECPrivate::Pool *ECPrivate::MemoryManager::FindPoolById(int id)
{
    unsigned int i = 0;
    while (poolSlots[i] == 0 || poolSlots[i]->id != id)
    {
        i = i + 1;
        if (i >= 4)
        {
            return 0;
        }
    }
    return poolSlots[i];
}

namespace ECPrivate
{
} // namespace ECPrivate

// FUNCTION: 0x004BB600
bool ECPrivate::BlockPool::SetSubPoolGranule(unsigned int size)
{
    granule = size;
    return true;
}

// From src/Core/0x004BA9D0_ECPrivate_Pool_Reallocate.cpp
#include <string.h>

#include "ECMemory/PoolScope.h"
#include "ECPrivate/Block.h"
#include "ECPrivate/MemoryManager.h"
#include "Multithreading/ScopedLock.h"

#include "ECMemory/Pools.h"

namespace ECMemory
{

__forceinline PoolScope::~PoolScope()
{
    PopPoolId(poolId);
}

__forceinline int BeginPool(PoolScope &scope, const int &id)
{
    scope.poolId = id;
    PushPoolId(scope.poolId);
    return scope.poolId;
}

} // namespace ECMemory

namespace
{

// Bytes ahead of the payload (size word, tags, free-list links) and the footer
// after it.
enum
{
    kBlockHeaderSize = 0x10,
    kBlockFooterSize = 8
};

__forceinline unsigned int AlignedPayloadAddress(ECPrivate::Block *block)
{
    __int64 mask = (1 << block->shift) - 1;
    return ((unsigned int)((char *)block + kBlockHeaderSize) + mask) & ~mask;
}

__forceinline void *PoolAlignAddress(void *p, unsigned int shift)
{
    __int64 mask = static_cast<int>((1 << shift) - 1);
    unsigned int address = reinterpret_cast<unsigned int>(p);
    unsigned int alignmentMask = static_cast<unsigned int>(mask);
    return reinterpret_cast<void *>((address + alignmentMask) & ~alignmentMask);
}
__forceinline unsigned int AlignedDataAddress(ECPrivate::Block *block)
{
    return (unsigned int)PoolAlignAddress((char *)block + kBlockHeaderSize, block->shift);
}

__forceinline unsigned int AvailableSize(ECPrivate::Block *block)
{
    unsigned int aligned = AlignedDataAddress(block);
    unsigned int end = (unsigned int)block + block->size - kBlockFooterSize;
    return end - aligned;
}

__forceinline bool CanGrowPool(ECPrivate::Pool *pool, ECPrivate::Block *block, unsigned int remaining)
{
    bool canMerge = true;
    while (remaining)
    {
        if (!canMerge || !(block = (ECPrivate::Block *)pool->GetNextBlock(block)))
        {
            break;
        }
        if (block->flags)
        {
            canMerge = false;
        }
        else
        {
            if (block->size > remaining)
            {
                return true;
            }
            remaining -= block->size;
        }
    }
    if (remaining)
    {
        return false;
    }
    return true;
}

__forceinline void GrowInPlacePool(ECPrivate::Pool *pool, ECPrivate::Block *block, unsigned int needed,
                                   unsigned int alignedSize)
{
    ECPrivate::Block *next = block;
    while (needed && (next = (ECPrivate::Block *)pool->GetNextBlock(next)) != 0)
    {
        unsigned int size = next->size;
        pool->RemoveFreeBlock(next);
        ((ECPrivate::Block *)pool)->TryMerge(block, next);

        if (size > needed)
        {
            unsigned int available = AvailableSize(block);
            unsigned int minSize = pool->granule;
            if (available >= minSize + alignedSize)
            {
                unsigned int aligned = AlignedDataAddress(block);
                unsigned int overhead = aligned - (unsigned int)block;
                unsigned int splitSize = overhead + alignedSize + kBlockFooterSize;
                if (minSize > splitSize)
                {
                    splitSize = minSize;
                }
                void *rest = pool->SplitBlock(block, splitSize);
                pool->AddFreeBlock(rest);
            }
            break;
        }
        needed -= size;
    }
}

} // namespace
