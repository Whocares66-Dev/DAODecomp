#include "PCH/CorePCH.h"
#include <stddef.h>
#include <stdio.h>
#include <string.h>
#include <wchar.h>
#include <windows.h>
#include "ECMemory/Pools.h"
#include "ECPrivate/MemoryManager.h"
#include "ECPrivate/Block.h"
#include "Multithreading/ScopedLock.h"

namespace ECPrivate
{
void __cdecl LogPrintf(const wchar_t *fmt, ...);
unsigned int __cdecl AlignedBlockSize(unsigned int size, unsigned int alignShift);
} // namespace ECPrivate

// From src/Core/0x004BACA0_ECPrivate_StringPool_StringPool.cpp
// FUNCTION: 0x004BACA0
ECPrivate::StringPool::~StringPool()
{
}

// FUNCTION: 0x004BACB0
ECPrivate::StringPool::StringPool() : ECPrivate::Pool()
{
    smallStringMaxBytes = 0x60;
    largeStringMaxBytes = 0x600;
    int n = 0;
    int v = 0x78;
    do
    {
        v >>= 1;
        n = n + 1;
    } while (v > 0);
    if (n >= 0x14)
    {
        n = 0x13;
    }
    smallStringFreeListIndex = n;
    int m = 0;
    int w = 0x618;
    do
    {
        w >>= 1;
        m = m + 1;
    } while (w > 0);
    if (m >= 0x14)
    {
        m = 0x13;
    }
    largeStringFreeListIndex = m;
}

// FUNCTION: 0x004BAD50
bool ECPrivate::StringPool::FormatArena()
{
    if (Pool::FormatArena())
    {
        unkFC = 0;
        void *p = Pool::Allocate(smallStringMaxBytes, 0x7fffffff, 0x7fffffff, alignShift);
        unsigned int *hdr = (unsigned int *)((char *)p - 0x10);
        unsigned int n = (arenaSize * 8 / 10) / *hdr;
        do
        {
            p = Pool::Allocate(smallStringMaxBytes, 0x7fffffff, 0x7fffffff, alignShift);
            if (p == 0)
            {
                goto rebuildFreeLists;
            }
            n = n - 1;
        } while (n != 0);
        do
        {
            p = Pool::Allocate(largeStringMaxBytes, 0x7fffffff, 0x7fffffff, alignShift);
        } while (p != 0);
    rebuildFreeLists:
        ECMemory::SetPoolFallback(false);
        for (p = GetNextBlock(0); p != 0; p = GetNextBlock(p))
        {
            if (static_cast<Block *>(p)->flags != 0)
            {
                this->AddFreeBlock(p);
            }
            else
            {
                this->RemoveFreeBlock(p);
            }
        }
        unkF0 = 0;
        unkFC = 1;
        ECMemory::SetPoolFallback(true);
        return true;
    }
    return false;
}

// FUNCTION: 0x004BAE70
void *ECPrivate::StringPool::Allocate(unsigned int size, unsigned int, unsigned int, int)
{
    Multithreading::ScopedLock lock(&mutex, false);
    lock.Lock(-1);
    Block *block = 0;
    if ((size > smallStringMaxBytes || (block = reinterpret_cast<Block *>(freeLists[smallStringFreeListIndex])) == 0) &&
        (size >= largeStringMaxBytes || (block = reinterpret_cast<Block *>(freeLists[largeStringFreeListIndex])) == 0))
    {
        return 0;
    }
    this->RemoveFreeBlock(block);
    block->flags = 1;
    void *footer = reinterpret_cast<Block *>(this)->GetFooter(block);
    ((unsigned int *)footer)[1] = size;
    int alignment = 1 << this->alignShift;
    int m32 = alignment;
    m32 = m32 - 1;
    __int64 mask = m32;
    return (void *)((unsigned int)(mask + (int)block + 0x10) & ~(unsigned int)mask);
}

// From src/Core/0x004BAF80_ECPrivate_StringPool_Reallocate.cpp
// FUNCTION: 0x004BAF80
void *ECPrivate::StringPool::Reallocate(void *ptr, unsigned int newSize)
{
    void *dst;
    unsigned int *footer;
    if (ptr != 0)
    {
        Multithreading::ScopedLock lock((char *)this + 0x100, false);
        lock.Lock(-1);
        unsigned char *blk = (unsigned char *)ptr - 0x10;
        footer = (unsigned int *)((ECPrivate::Block *)this)->GetFooter(blk);
        if (*(unsigned int *)blk < newSize)
        {
            int align = blk[6];
            unsigned int tagA = blk[4];
            unsigned int tagB = blk[5];
            dst = this->Allocate(newSize, tagB, tagA, align);
            if (dst != 0)
            {
                memcpy(dst, ptr, footer[1]);
                this->Free(ptr);
            }
        }
        else
        {
            dst = ptr;
            footer[1] = newSize;
        }
        return dst;
    }
    return 0;
}

// From src/Core/0x004BB070_ECPrivate_StringPool_Free.cpp
// FUNCTION: 0x004BB070
void ECPrivate::StringPool::Free(void *ptr)
{
    if (ptr)
    {
        Multithreading::ScopedLock lock(&this->mutex, false);
        lock.Lock(-1);
        char *block = (char *)ptr - 0x10;
        if (block[7] != 0)
        {
            this->AddFreeBlock(block);
        }
    }
}

static __forceinline wchar_t *BlockContents(ECPrivate::Block *block)
{
    __int64 mask = (1 << block->shift) - 1;
    return reinterpret_cast<wchar_t *>(
        static_cast<unsigned int>(((static_cast<__int64>(reinterpret_cast<unsigned int>(block)) + 16 + mask) & ~mask)));
}

static __forceinline unsigned int GetBlockFlags(const ECPrivate::Block *block)
{
    return block->flags;
}

static __forceinline void SetBlockFlags(ECPrivate::Block *block, unsigned int flags)
{
    block->flags = static_cast<unsigned char>(flags);
}

static __forceinline bool ShowBlock(ECPrivate::Block *block, unsigned int command, int &freeCount)
{
    if (block->flags)
    {
        if ((command == 8 || command == 10) && (block->flags & 2))
        {
            return false;
        }
        return true;
    }
    ++freeCount;
    return false;
}

// FUNCTION: 0x004BB100
void ECPrivate::StringPool::DebugReport(unsigned int command, unsigned int arg1, unsigned int arg2, unsigned int arg3)
{
    wchar_t buffer[2048];
    Multithreading::ScopedLock lock(&mutex, false);
    lock.Lock(-1);

    switch (command)
    {
    case 0:
    case 2:
    case 4:
    case 8:
    case 10: {
        LogPrintf(L"\nString Pool: %ls\n", name);
        unsigned int limit = static_cast<unsigned int>(largeStringMaxBytes) + 0x18;
        int count = 0, freeCount = 0;
        Block *block = static_cast<Block *>(GetNextBlock(0));
        while (block)
        {
            if (block->size < limit)
            {
                if (ShowBlock(block, command, freeCount))
                {
                    if (command != 4)
                    {
                        wchar_t *contents = BlockContents(block);
                        _snwprintf(buffer, 0x7ff, L"%p (S) : %ls, %ls\n", contents, contents, 0);
                        LogPrintf(buffer);
                    }
                    ++count;
                }
            }
            block = static_cast<Block *>(GetNextBlock(block));
        }
        LogPrintf(L"\n Total %d small strings allocated, %d are free. \n\n", count, freeCount);

        freeCount = count = 0;
        block = static_cast<Block *>(GetNextBlock(0));
        while (block)
        {
            if (block->size >= limit)
            {
                if (ShowBlock(block, command, freeCount))
                {
                    if (command != 4)
                    {
                        wchar_t *contents = BlockContents(block);
                        _snwprintf(buffer, 0x7ff, L"%p (L) : %ls, %ls\n", contents, contents, 0);
                        LogPrintf(buffer);
                    }
                    ++count;
                }
            }
            block = static_cast<Block *>(GetNextBlock(block));
        }
        LogPrintf(L"\n Total %d large strings allocated, %d are free. \n\n", count, freeCount);
        unsigned int used = GetUsedBytes();
        LogPrintf(L"Memory Used: %d / %d (%.1f%%)\n\n", used, arenaSize,
                  (double)((float)used / (float)arenaSize * 100.0));
        break;
    }
    case 9: {
        LogPrintf(L"\nString Pool: %ls (sorted by contents)\r\n", name);
        unsigned int total = 0, length = 0;
        Block *block;
        for (block = static_cast<Block *>(GetNextBlock(0)); block; block = static_cast<Block *>(GetNextBlock(block)))
        {
            if (block->flags & 2)
            {
                SetBlockFlags(block, GetBlockFlags(block) & ~2);
            }
        }
        for (block = static_cast<Block *>(GetNextBlock(0)); block; block = static_cast<Block *>(GetNextBlock(block)))
        {
            if (block->flags && !(block->flags & 2))
            {
                SetBlockFlags(block, GetBlockFlags(block) | 2);
                int count = 1;
                wchar_t *contents = BlockContents(block);
                unsigned int stringLength = wcslen(contents);
                ++total;
                length += stringLength;
                for (Block *other = static_cast<Block *>(GetNextBlock(block)); other;
                     other = static_cast<Block *>(GetNextBlock(other)))
                {
                    if (other->flags && !(other->flags & 2))
                    {
                        wchar_t *otherContents = BlockContents(other);
                        if (otherContents && wcscmp(contents, otherContents) == 0)
                        {
                            ++count;
                            SetBlockFlags(other, GetBlockFlags(block) | 2);
                            length += wcslen(contents);
                            ++total;
                        }
                    }
                }
                _snwprintf(buffer, 0x7ff, L"%d, %d, %ls\r\n", count, block->size * count, contents);
                LogPrintf(buffer);
            }
        }
        LogPrintf(L"\n Total %d strings allocated.\r\n\r\n", total);
        unsigned int used = GetUsedBytes();
        LogPrintf(L"Memory Used: %d / %d (%.1f%%)\n", used, arenaSize,
                  (double)((float)used / (float)arenaSize * 100.0));
        LogPrintf(L"Average string length: %d\n\n", length / total);
        break;
    }
    default:
        Pool::DebugReport(command, arg1, arg2, arg3);
        break;
    }
}
