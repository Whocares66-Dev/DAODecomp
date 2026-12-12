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

// FUNCTION: 0x004BACA0
ECPrivate::StringPool::~StringPool()
{
}

// FUNCTION: 0x004BACB0
ECPrivate::StringPool::StringPool() : ECPrivate::Pool()
{
    smallStringMaxBytes = 0x60;
    largeStringMaxBytes = 0x600;
    smallStringFreeListIndex = FreeListIndex(smallStringMaxBytes + sizeof(Block) + sizeof(Block::Footer));
    largeStringFreeListIndex = FreeListIndex(largeStringMaxBytes + sizeof(Block) + sizeof(Block::Footer));
}

// FUNCTION: 0x004BAD50
bool ECPrivate::StringPool::FormatArena()
{
    if (Pool::FormatArena())
    {
        unkFC = 0;
        void *p = Pool::Allocate(smallStringMaxBytes, 0x7fffffff, 0x7fffffff, alignShift);
        Block *hdr = Block::FromPayload(p);
        unsigned int n = (arenaSize * 8 / 10) / hdr->size;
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
        for (Block *b = GetNextBlock(0); b != 0; b = GetNextBlock(b))
        {
            if (b->flags != 0)
            {
                AddFreeBlock(b);
            }
            else
            {
                RemoveFreeBlock(b);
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
    if ((size > smallStringMaxBytes || (block = freeLists[smallStringFreeListIndex]) == 0) &&
        (size >= largeStringMaxBytes || (block = freeLists[largeStringFreeListIndex]) == 0))
    {
        return 0;
    }
    RemoveFreeBlock(block);
    block->flags = Block::InUse;
    GetFooter(block)->tag = size;
    return block->AlignedPayload(alignShift);
}

// FUNCTION: 0x004BAF80
void *ECPrivate::StringPool::Reallocate(void *ptr, unsigned int newSize)
{
    void *dst;
    Block::Footer *footer;
    if (ptr != 0)
    {
        Multithreading::ScopedLock lock(&mutex, false);
        lock.Lock(-1);
        Block *blk = Block::FromPayload(ptr);
        footer = GetFooter(blk);
        if (blk->size < newSize)
        {
            int align = blk->shift;
            unsigned int tagA = blk->tagA;
            unsigned int tagB = blk->tagB;
            dst = Allocate(newSize, tagB, tagA, align);
            if (dst != 0)
            {
                memcpy(dst, ptr, footer->tag);
                Free(ptr);
            }
        }
        else
        {
            dst = ptr;
            footer->tag = newSize;
        }
        return dst;
    }
    return 0;
}

// FUNCTION: 0x004BB070
void ECPrivate::StringPool::Free(void *ptr)
{
    if (ptr)
    {
        Multithreading::ScopedLock lock(&mutex, false);
        lock.Lock(-1);
        Block *block = Block::FromPayload(ptr);
        if (block->flags != 0)
        {
            AddFreeBlock(block);
        }
    }
}

static inline wchar_t *BlockContents(ECPrivate::Block *block)
{
    return static_cast<wchar_t *>(block->AlignedPayload(block->shift));
}

static inline bool ShowBlock(ECPrivate::Block *block, unsigned int command, int &freeCount)
{
    if (block->flags)
    {
        if ((command == 8 || command == 10) && (block->flags & ECPrivate::Block::Marked))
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
        unsigned int limit = largeStringMaxBytes + sizeof(Block) + sizeof(Block::Footer);
        int count = 0, freeCount = 0;
        Block *block = GetNextBlock(0);
        while (block)
        {
            if (block->size < limit)
            {
                if (ShowBlock(block, command, freeCount))
                {
                    if (command != 4)
                    {
                        wchar_t *contents = BlockContents(block);
                        _snwprintf(buffer, _countof(buffer) - 1, L"%p (S) : %ls, %ls\n", contents, contents, 0);
                        LogPrintf(buffer);
                    }
                    ++count;
                }
            }
            block = GetNextBlock(block);
        }
        LogPrintf(L"\n Total %d small strings allocated, %d are free. \n\n", count, freeCount);

        freeCount = count = 0;
        block = GetNextBlock(0);
        while (block)
        {
            if (block->size >= limit)
            {
                if (ShowBlock(block, command, freeCount))
                {
                    if (command != 4)
                    {
                        wchar_t *contents = BlockContents(block);
                        _snwprintf(buffer, _countof(buffer) - 1, L"%p (L) : %ls, %ls\n", contents, contents, 0);
                        LogPrintf(buffer);
                    }
                    ++count;
                }
            }
            block = GetNextBlock(block);
        }
        LogPrintf(L"\n Total %d large strings allocated, %d are free. \n\n", count, freeCount);
        unsigned int used = GetUsedBytes();
        LogPrintf(L"Memory Used: %d / %d (%.1f%%)\n\n", used, arenaSize, static_cast<float>(used) / arenaSize * 100.0);
        break;
    }
    case 9: {
        LogPrintf(L"\nString Pool: %ls (sorted by contents)\r\n", name);
        unsigned int total = 0, length = 0;
        Block *block;
        for (block = GetNextBlock(0); block; block = GetNextBlock(block))
        {
            if (block->flags & ECPrivate::Block::Marked)
            {
                block->SetFlags(block->flags & ~Block::Marked);
            }
        }
        for (block = GetNextBlock(0); block; block = GetNextBlock(block))
        {
            if (block->flags && !(block->flags & ECPrivate::Block::Marked))
            {
                block->SetFlags(block->flags | Block::Marked);
                int count = 1;
                wchar_t *contents = BlockContents(block);
                unsigned int stringLength = wcslen(contents);
                ++total;
                length += stringLength;
                for (Block *other = GetNextBlock(block); other; other = GetNextBlock(other))
                {
                    if (other->flags && !(other->flags & ECPrivate::Block::Marked))
                    {
                        wchar_t *otherContents = BlockContents(other);
                        if (otherContents && wcscmp(contents, otherContents) == 0)
                        {
                            ++count;
                            other->SetFlags(block->flags | Block::Marked);
                            length += wcslen(contents);
                            ++total;
                        }
                    }
                }
                _snwprintf(buffer, _countof(buffer) - 1, L"%d, %d, %ls\r\n", count, block->size * count, contents);
                LogPrintf(buffer);
            }
        }
        LogPrintf(L"\n Total %d strings allocated.\r\n\r\n", total);
        unsigned int used = GetUsedBytes();
        LogPrintf(L"Memory Used: %d / %d (%.1f%%)\n", used, arenaSize, static_cast<float>(used) / arenaSize * 100.0);
        LogPrintf(L"Average string length: %d\n\n", length / total);
        break;
    }
    default:
        Pool::DebugReport(command, arg1, arg2, arg3);
        break;
    }
}
