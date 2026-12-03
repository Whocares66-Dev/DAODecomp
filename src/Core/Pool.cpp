// The original translation unit of the object 0x004B93D0..0x004BACA0 (tools/tu_map.py), functions in exe order
// (tools/tu_restore.py).

// The original translation unit of the object 0x004B93D0..0x004BACA0 (tools/tu_map.py), functions in exe order
// (tools/tu_restore.py).

#include "ECPrivate/MemoryManager.h"
#include "Multithreading/ScopedLock.h"
#include "ECPrivate/Block.h"
#include "Stub.h"
#include <string.h>
#include <wchar.h>
#include <windows.h>

namespace ECPrivate
{
void __cdecl LogPrintf(const wchar_t *fmt, ...);

} // namespace ECPrivate

static __forceinline void *PoolAlignAddress(void *p, unsigned int shift)
{
    __int64 mask = static_cast<int>((1 << shift) - 1);
    unsigned int address = reinterpret_cast<unsigned int>(p);
    unsigned int alignmentMask = static_cast<unsigned int>(mask);
    return reinterpret_cast<void *>((address + alignmentMask) & ~alignmentMask);
}

#include <stdio.h>
#include <stdarg.h>

// FUNCTION: 0x004B93D0
ECPrivate::Pool::~Pool()
{
}

// FUNCTION: 0x004B93F0
bool ECPrivate::Pool::Initialize(int id, const wchar_t *name, void *a, unsigned int size, unsigned int c,
                                 unsigned int fallbackPolicy)
{
    if (name == 0 || a == 0 || size == 0 || id == -1)
    {
        return false;
    }
    ((Stub *)&mutex)->NoOp_4(1);
    Multithreading::ScopedLock lock(&mutex, false);
    lock.Lock(-1);
    wcsncpy(this->name, name, 0x3f);
    arena = a;
    alignShift = c;
    allocationFallbackPolicy = fallbackPolicy;
    this->name[0x3f] = L'\0';
    this->id = id;
    arenaSize = size;
    FormatArena();
    return true;
}

// FUNCTION: 0x004B94F0
void ECPrivate::Pool::Reset()
{
    name[0] = L'\0';
    id = -1;
    arena = 0;
    firstBlock = 0;
    arenaSize = 0;
    usableSize = 0;
    alignShift = 4;
    granule = 0x28;
    unkF8 = 1;
    unkF0 = 0;
    unkFC = 1;
    unkFD = 0;
    allocationFallbackPolicy = 0;
}

// FUNCTION: 0x004B9550
unsigned int ECPrivate::Pool::GetLargestFreeBlock()
{
    unsigned int largest = 0;
    int i = 0x13;
    Multithreading::ScopedLock lock(&mutex, false);
    lock.Lock(-1);
    unsigned int *p = &freeLists[19];
    do
    {
        if (*p != 0)
            break;
        --i;
        --p;
    } while (i > 0);
    for (unsigned int *n = (unsigned int *)freeLists[i]; n != 0; n = (unsigned int *)n[2])
    {
        if (*n > largest)
        {
            largest = *n;
        }
    }
    return largest;
}

// FUNCTION: 0x004B95F0
float ECPrivate::Pool::GetFragmentation()
{
    Multithreading::ScopedLock lock(&mutex, false);
    lock.Lock(-1);
    unsigned int largest = GetLargestFreeBlock();
    unsigned int freeB = GetFreeBytes();
    float result = (float)((1.0 - (float)largest / (float)freeB) * 100.0);
    return result;
}

// FUNCTION: 0x004B96B0
unsigned int ECPrivate::Pool::GetFreeBytes()
{
    unsigned int total = 0;
    Multithreading::ScopedLock lock(&mutex, false);
    lock.Lock(-1);
    for (int i = 0; i < 20; ++i)
    {
        unsigned int *block = (unsigned int *)freeLists[i];
        while (block != 0)
        {
            total += block[0];
            block = (unsigned int *)block[2];
        }
    }
    return total;
}

// FUNCTION: 0x004B9740
bool ECPrivate::Pool::ContainsAddress(void *ptr)
{
    if (firstBlock != 0)
    {
        return ptr >= firstBlock && ptr < (void *)((char *)firstBlock + usableSize);
    }
    return false;
}

// FUNCTION: 0x004B9770
void *ECPrivate::Pool::FindFit(void *block, unsigned int size, unsigned int align)
{
    unsigned int *p = (unsigned int *)block;
    __int64 wide = (int)((1u << align) - 1);
    unsigned int *best = 0;
    while (p != 0)
    {
        unsigned int avail = *p;
        unsigned int pad = (((unsigned int)wide - (unsigned int)p) - 0xf) & (unsigned int)wide;
        pad += 0x18;
        if (avail >= pad + size)
        {
            unsigned int rem = avail - pad;
            if (rem == size)
            {
                return p;
            }
            if ((best == 0 || avail < *best) && rem > size)
            {
                best = p;
            }
        }
        p = (unsigned int *)p[2];
    }
    return best;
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

// FUNCTION: 0x004B9810
int ECPrivate::Pool::CreateSubPool(unsigned int size, unsigned int tagB, unsigned int tagA, void *name)
{
    return -1;
}

namespace ECPrivate
{
// FUNCTION: 0x004B9820
unsigned int __stdcall AlignedBlockSize(unsigned int size, unsigned int shift)
{
    __int64 mask = (int)((1 << shift) - 1);
    return ((unsigned int)mask + size + 0x10) & ~(unsigned int)mask;
}

} // namespace ECPrivate

// FUNCTION: 0x004B9850
ECPrivate::Pool::Pool() : mutex(true, 0)
{
    Pool::Reset();
}

// From src/Core/0x004B9880_ECPrivate_Block_GetFooterTag.cpp
// FUNCTION: 0x004B9880
unsigned int ECPrivate::Block::GetFooterTag(void *block)
{
    void *footer = GetFooter(block);
    if (footer != 0)
    {
        return ((Footer *)footer)->tag;
    }
    return 0;
}

// FUNCTION: 0x004B98A0
unsigned int ECPrivate::Pool::GetBlockSize(void *ptr)
{
    if (ptr != 0)
    {
        Multithreading::ScopedLock lock(&mutex, false);
        lock.Lock(-1);
        unsigned int *footer = (unsigned int *)((char *)ptr - 0x10);
        if (footer != 0)
        {
            ptr = (void *)*footer;
            return (unsigned int)ptr;
        }
    }
    return 0;
}

// FUNCTION: 0x004B9940
void *ECPrivate::Pool::FindFreeBlock(int size, unsigned int align)
{
    void *result = 0;
    int idx = 0;
    int t = size;
    if (size > 0)
    {
        do
        {
            t >>= 1;
            idx++;
        } while (t > 0);
        if (idx >= 0x14)
        {
            idx = 0x13;
        }
    }
    int i = idx;
    unsigned int *p = &freeLists[i];
    while (i < 0x14)
    {
        unsigned int head = *p;
        if (head != 0)
        {
            result = FindFit((void *)head, size, align);
        }
        i++;
        p++;
        if (result == 0)
        {
            continue;
        }
        break;
    }
    return result;
}

// FUNCTION: 0x004B99A0
void *ECPrivate::Pool::TakeFreeBlock(int size)
{
    void *block = 0;
    int idx = 0;
    if (0 < size)
    {
        do
        {
            size = size >> 1;
            idx = idx + 1;
        } while (0 < size);
        if (idx >= 0x14)
        {
            idx = 0x13;
        }
    }
    unsigned int *p = &freeLists[idx];
    while (*p == 0)
    {
        if (idx >= 0x14)
        {
            break;
        }
        p = p + 1;
        idx = idx + 1;
    }
    if (idx < 0x14)
    {
        block = (void *)freeLists[idx];
        if (block != 0)
        {
            RemoveFreeBlock(block);
        }
    }
    return block;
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

// FUNCTION: 0x004B9A70
void *ECPrivate::Pool::GetNextBlock(void *block)
{
    if (block == 0)
    {
        return firstBlock;
    }
    int p = *(int *)block;
    p += (int)block;
    return ContainsAddress((void *)p) ? (void *)p : 0;
}

// FUNCTION: 0x004B9AA0
void *ECPrivate::Pool::GetPreviousBlock(void *block)
{
    if (block == 0)
    {
        unsigned int *ftr = (unsigned int *)((char *)firstBlock + (usableSize - 8));
        if (ContainsAddress(ftr))
        {
            void *p = (char *)firstBlock + (usableSize - *ftr);
            if (ContainsAddress(p))
            {
                return p;
            }
        }
    }
    else
    {
        unsigned int *ftr = (unsigned int *)((char *)block - 8);
        if (ContainsAddress(ftr))
        {
            void *p = (char *)block - *ftr;
            if (ContainsAddress(p))
            {
                return p;
            }
        }
    }
    return 0;
}

// FUNCTION: 0x004B9B20
void ECPrivate::Pool::AddFreeBlock(void *block)
{
    if (block != 0)
    {
        Block *b = (Block *)block;
        int size = b->size;
        int idx = 0;
        if (size > 0)
        {
            do
            {
                size = size >> 1;
                idx = idx + 1;
            } while (size > 0);
            if (idx >= 0x14)
            {
                idx = 0x13;
            }
        }
        b->flags = 0;
        Block *head = (Block *)freeLists[idx];
        freeLists[idx] = (unsigned int)b;
        if (head != 0)
        {
            ((Block **)head)[3] = b;
            ((Block **)b)[2] = head;
        }
    }
}

// FUNCTION: 0x004B9B60
void ECPrivate::Pool::RemoveFreeBlock(void *block)
{
    if (block != 0)
    {
        if (((unsigned int *)block)[3] != 0)
        {
            ((unsigned int *)((unsigned int *)block)[3])[2] = ((unsigned int *)block)[2];
        }
        if (((unsigned int *)block)[2] != 0)
        {
            ((unsigned int *)((unsigned int *)block)[2])[3] = ((unsigned int *)block)[3];
        }
        int size = (int)((unsigned int *)block)[0];
        int idx = 0;
        if (size > 0)
        {
            do
            {
                size = size >> 1;
                idx = idx + 1;
            } while (size > 0);
            idx = idx < 0x14 ? idx : 0x13;
        }
        if (block == (void *)freeLists[idx])
        {
            freeLists[idx] = ((unsigned int *)block)[2];
        }
        ((unsigned int *)block)[2] = 0;
        ((unsigned int *)block)[3] = 0;
    }
}

// FUNCTION: 0x004B9BD0
void ECPrivate::Pool::AccumulateUsedByTag(unsigned int *totals)
{
    Multithreading::ScopedLock lock(&mutex, false);
    lock.Lock(-1);
    for (unsigned char *block = (unsigned char *)GetNextBlock(0); block != 0;
         block = (unsigned char *)GetNextBlock(block))
    {
        if (block[7] != 0)
        {
            totals[block[4]] += *(unsigned int *)block;
        }
    }
}

// FUNCTION: 0x004B9C80
bool ECPrivate::Pool::ExtractPrintableText(void *block, void *out, int maxChars)
{
    int remain = reinterpret_cast<Block *>(this)->GetFooterTag(block);
    int room = maxChars - 1;
    unsigned short *src = (unsigned short *)((char *)block + 0x10);
    unsigned short *dst = (unsigned short *)out;
    unsigned short *start = src;
    bool first = true;
    bool wrote = false;

    int n = 0;
    while (remain > 0)
    {

        if (room <= 0)
            break;
        if (*src >= 0x21)
        {
            do
            {
                if (*src > 0x7e || remain <= 0)
                    break;
                src++;
                n++;
                remain -= 2;
            } while (*src >= 0x21);
            if (n >= 3)
            {
                if (!first)
                {
                    *dst++ = 0x20;
                    room--;
                }
                if (room > 0)
                {
                    if (n >= room)
                        n = room;
                    memcpy(dst, start, n * 2);
                    room -= n;
                    dst += n;
                    first = false;
                    wrote = true;
                }
            }
        }
        n = 0;
        while ((*src < 0x21 || *src > 0x7e) && remain > 0 && room > 0)
        {
            src = (unsigned short *)((char *)src + 1);
            remain--;
        }
        start = src;
    }
    *dst = 0;
    return wrote;
}

// FUNCTION: 0x004B9D90
void ECPrivate::Pool::Free(void *ptr)
{
    if (ptr != 0)
    {
        Multithreading::ScopedLock lock(&mutex, false);
        lock.Lock(-1);
        char *block = (char *)ptr - 0x10;
        if (block[7] != 0)
        {
            block[7] = 0;
            char *next = (char *)GetNextBlock(block);
            if (next != 0 && next[7] == 0)
            {
                RemoveFreeBlock(next);
                ((ECPrivate::Block *)this)->TryMerge(block, next);
            }
            char *prev = (char *)GetPreviousBlock(block);
            if (prev != 0 && prev[7] == 0)
            {
                RemoveFreeBlock(prev);
                ((ECPrivate::Block *)this)->TryMerge(prev, block);
                block = prev;
            }
            AddFreeBlock(block);
        }
    }
}

// FUNCTION: 0x004B9E80
unsigned int ECPrivate::Pool::GetRequestedSize(void *ptr)
{
    Multithreading::ScopedLock lock(&mutex, false);
    lock.Lock(-1);
    if (ptr != 0)
    {
        return ((Block *)this)->GetFooterTag((void *)((char *)ptr - 0x10));
    }
    return 0;
}

// FUNCTION: 0x004B9F30
unsigned int ECPrivate::Pool::GetUsedBytes()
{
    void *block = GetNextBlock(0);
    unsigned int total = 0;
    Multithreading::ScopedLock lock(&mutex, false);
    lock.Lock(-1);
    while (block != 0)
    {
        if (((char *)block)[7] != 0)
        {
            total += *(unsigned int *)block;
        }
        block = GetNextBlock(block);
    }
    return total;
}

// FUNCTION: 0x004B9FD0
void ECPrivate::Pool::WalkBlocks()
{
    void *block = GetNextBlock(0);
    Multithreading::ScopedLock lock(&mutex, false);
    lock.Lock(-1);
    for (; block != 0; block = GetNextBlock(block))
    {
    }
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

// FUNCTION: 0x004BA0A0
void ECPrivate::Pool::InitBlock(void *block, unsigned int size, unsigned char alignShift, unsigned int requested,
                                unsigned char used, int unused1, int unused2)
{
    if (!block)
    {
        return;
    }
    Block *h = (Block *)block;
    h->size = size;
    h->flags = used;
    h->shift = alignShift;
    h->tagA = 0;
    ((Block **)h)[2] = 0;
    ((Block **)h)[3] = 0;
    h->tagB = 0xff;
    ((ECPrivate::Block *)this)->SetFooter(block, size, requested);
}

// FUNCTION: 0x004BA0F0
void ECPrivate::Pool::PrintBlock(void *block, void *label)
{
    char text[512];
    bool bVar1 = ExtractPrintableText(block, text, 0xfe);
    if (*((char *)block + 7) == 0)
    {
        LogPrintf(L"%ls, %p, size %d, FREE\n", label, block, GetBlockSize(block));
    }
    else if (bVar1)
    {
        LogPrintf(L"%ls, %p, requested %d, size %d, %ls, %ls, %s, File:%ls[%d] "
                  L"(%d), Text: \"%ls\"\n",
                  label, block, ((Block *)this)->GetFooterTag(block), *(unsigned int *)block, name, (void *)0,
                  (void *)0, "?", -1, -1, text);
    }
    else
    {
        LogPrintf(L"%ls, %p, requested %d, size %d, %ls, %ls, %s, File:%ls[%d] (%d)\n", label, block,
                  ((Block *)this)->GetFooterTag(block), *(unsigned int *)block, name, (void *)0, (void *)0, "?", -1,
                  -1);
    }
}

// FUNCTION: 0x004BA1D0
bool ECPrivate::Pool::FormatArena()
{
    bool result = false;
    memset(freeLists, 0, 0x50);
    unsigned int a = (unsigned int)arena;
    unsigned int block = ((a + 0x1000f) & 0xffff0000) - 0x10;
    unsigned int off = block - a;
    usableSize = 0;
    firstBlock = 0;
    unkF8 = 1;
    if (off < arenaSize)
    {
        unsigned int size = (arenaSize - block) + a;
        usableSize = size;
        if (size >= granule)
        {
            firstBlock = (void *)block;
            InitBlock((void *)block, size, 8, 0, 0, 0, -1);
            AddFreeBlock(firstBlock);
            result = true;
        }
        else
        {
            usableSize = 0;
        }
    }
    return result;
}

static __forceinline unsigned int GetBlockFlags(const ECPrivate::Block &block)
{
    return block.flags;
}

static __forceinline void SetBlockFlags(ECPrivate::Block &block, unsigned int flags)
{
    block.flags = static_cast<unsigned char>(flags);
}

// FUNCTION: 0x004BA270
void ECPrivate::Pool::DebugReport(unsigned int command, unsigned int arg1, unsigned int arg2, unsigned int arg3)
{
    Multithreading::ScopedLock lock(&mutex, false);
    lock.Lock(-1);
    LogPrintf(L"\nPool: %ls\n", name);
    switch (command)
    {
    case 0:
    case 2:
        for (Block *block = (Block *)GetNextBlock(0); block; block = (Block *)GetNextBlock(block))
        {
            if ((command == 0 || block->flags) && block->size >= arg1 && (arg2 == 0x7fffffff || block->tagA == arg2) &&
                (arg3 == 0x7fffffff || block->tagB == arg3))
            {
                PrintBlock(block, (void *)L"Block");
                Sleep(0);
            }
        }
        break;
    case 1:
        LogPrintf(L"Largest Free Block: %d bytes\n\n", GetLargestFreeBlock());
        break;
    case 11:
        LogPrintf(L"Fragmentation: %.1f%%\n\n", GetFragmentation());
        break;
    case 4: {
        unsigned int used = GetUsedBytes();
        LogPrintf(L"Memory Used: %d / %d (%.1f%%)\n\n", used, arenaSize, (float)used / (float)arenaSize * 100.0);
        break;
    }
    case 3:
        LogPrintf(L"Please enable allocation tracking with MEMMAN_TRACK_ALLOCS.\n\n");
        break;
    case 5: {
        int n = 0;
        unsigned int sum = 0;
        bool hasUsed = false, hasFree = false;
        unsigned int step = granule > arg1 ? granule : arg1;
        wchar_t line[83];
        for (Block *block = (Block *)GetNextBlock(0); block; block = (Block *)GetNextBlock(block))
        {
            sum += block->size;
            if (!block->flags)
            {
                hasFree = true;
            }
            else
            {
                hasUsed = true;
            }
            if (sum > step)
            {
                do
                {
                    int c;
                    if (hasUsed && hasFree)
                    {
                        c = L'-';
                    }
                    else if (hasFree)
                    {
                        c = L'.';
                    }
                    else
                    {
                        c = L'*';
                    }
                    line[n++] = (wchar_t)c;
                    if (n == 81)
                    {
                        n = 0;
                        line[81] = L'\n';
                        line[82] = 0;
                        LogPrintf(line);
                    }
                    sum -= step;
                    hasUsed = false;
                    hasFree = false;
                    if (!block->flags)
                    {
                        hasFree = true;
                    }
                    else
                    {
                        hasUsed = true;
                    }
                } while (sum > step);
            }
        }
        if (n)
        {
            line[n] = L'\n';
            line[n + 1] = 0;
            LogPrintf(line);
        }
        LogPrintf(L"\n\n");
        break;
    }
    case 13: {
        int used[20], freeCount[20];
        memset(used, 0, sizeof(used));
        memset(freeCount, 0, sizeof(freeCount));
        for (Block *block = (Block *)GetNextBlock(0); block; block = (Block *)GetNextBlock(block))
        {
            int size = block->size;
            int i = 0;
            while (size > 0)
            {
                size >>= 1;
                ++i;
            }
            if (i >= 20)
            {
                i = 19;
            }
            if (block->flags)
            {
                ++used[i];
            }
            else
            {
                ++freeCount[i];
            }
        }
        LogPrintf(L"Free Blocks:\n");
        int total = 0;
        for (int i = 0; i < 20; ++i)
        {
            LogPrintf(L"%d : %d\n", 1 << i, freeCount[i]);
            total += freeCount[i];
        }
        LogPrintf(L"\n\n%d free blocks. \n\nAllocated Blocks:\n", total);
        total = 0;
        for (int j = 0; j < 20; ++j)
        {
            LogPrintf(L"%d : %d\n", 1 << j, used[j]);
            total += used[j];
        }
        LogPrintf(L"\n\n%d allocated blocks. \n\n", total);
    }
    case 6:
        for (Block *block = (Block *)GetNextBlock(0); block; block = (Block *)GetNextBlock(block))
        {
            if (GetBlockFlags(*block))
            {
                SetBlockFlags(*block, GetBlockFlags(*block) | 2);
            }
        }
        break;
    case 7:
        for (Block *block = (Block *)GetNextBlock(0); block; block = (Block *)GetNextBlock(block))
        {
            if (GetBlockFlags(*block) & 2)
            {
                SetBlockFlags(*block, GetBlockFlags(*block) & ~2);
            }
        }
        break;
    case 8:
        for (Block *block = (Block *)GetNextBlock(0); block; block = (Block *)GetNextBlock(block))
        {
            unsigned int flags = block->flags;
            if (flags && !(flags & 2))
            {
                PrintBlock(block, (void *)L"BLOCK");
            }
        }
        break;
    case 10:
        for (Block *block = (Block *)GetNextBlock(0); block; block = (Block *)GetNextBlock(block))
        {
            unsigned int flags = block->flags;
            if (flags && !(flags & 2))
            {
                PrintBlock(block, (void *)L"BLOCK");
            }
        }
        break;
    }
}

// FUNCTION: 0x004BA790
void *ECPrivate::Pool::AlignBlock(void *block, unsigned int shift)
{
    void *footer = ((Block *)this)->GetFooter(block);
    unsigned int *dst;
    __int64 delta;
    __int64 mask = (int)((1 << shift) - 1);
    dst = (unsigned int *)((((unsigned int)block + (unsigned int)mask + 0x10) & ~(unsigned int)mask) - 0x10);
    int lo = (int)((unsigned int)dst - (unsigned int)block);
    delta = lo;
    if (delta != 0)
    {
        void *prev = this->GetPreviousBlock(block);
        memmove(dst, block, 0x10);
        *dst = *dst - (unsigned int)delta;
        ((Block *)this)->SetFooter(dst, *dst, ((Block::Footer *)footer)->tag);
        if (prev != 0)
        {
            this->GrowBlock(prev, (int)delta);
        }
        return dst;
    }
    return block;
}

// FUNCTION: 0x004BA830
void *ECPrivate::Pool::SplitBlock(void *block, unsigned int newSize)
{
    if (block != 0)
    {
        unsigned int *blk = (unsigned int *)block;
        char *rem = (char *)block + newSize;
        InitBlock(rem, *blk - newSize, 0, 0, 0, 0, -1);
        *(unsigned int *)block = newSize;
        ((ECPrivate::Block *)this)->SetFooter(block, newSize, 0);
        return rem;
    }
    return 0;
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

#include "ECMemory/PoolScope.h"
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

// FUNCTION: 0x004BA9D0
void *ECPrivate::Pool::Reallocate(void *ptr, unsigned int newSize)
{
    unsigned int alignedSize = (newSize + 3) & ~3u;
    if (!ptr || alignedSize <= 0)
    {
        return 0;
    }

    Multithreading::ScopedLock lock(&mutex, false);
    lock.Lock(-1);
    Block *block = (Block *)((char *)ptr - kBlockHeaderSize);
    unsigned int blockSize = block->size;
    unsigned int aligned = AlignedPayloadAddress(block);
    unsigned int end = (unsigned int)block + blockSize - kBlockFooterSize;
    unsigned int available = end - aligned;

    if (alignedSize > available)
    {
        unsigned int needed = alignedSize - available;
        if (CanGrowPool(this, block, needed))
        {
            GrowInPlacePool(this, block, needed, alignedSize);
            ((unsigned int *)((Block *)this)->GetFooter(block))[1] = newSize;
            return ptr;
        }
        else
        {
            ECMemory::PoolScope scope = {ECMemory::BeginPool(scope, id)};
            int shift = block->shift;
            void *result = ECMemory::Allocate(newSize, shift);
            if (!result)
            {
                return 0;
            }
            memcpy(result, ptr, block->size - (kBlockHeaderSize + kBlockFooterSize));
            Free(ptr);
            return result;
        }
    }
    else if (alignedSize < available)
    {
        unsigned int aligned = AlignedBlockSize((unsigned int)block, block->shift);
        unsigned int overhead = aligned - (unsigned int)block;
        unsigned int size = overhead + alignedSize + kBlockFooterSize;
        if (size >= granule && blockSize - size > granule)
        {
            Block *split = (Block *)SplitBlock(block, size);
            Block *next = (Block *)GetNextBlock(split);
            if (next && !next->flags)
            {
                RemoveFreeBlock(next);
                ((Block *)this)->TryMerge(split, next);
            }
            AddFreeBlock(split);
        }
        ((unsigned int *)((Block *)this)->GetFooter(block))[1] = newSize;
        return ptr;
    }
    ((unsigned int *)((Block *)this)->GetFooter(block))[1] = newSize;
    return ptr;
}

// the exe folds this trivial body with Stub::ReturnFalse_4 (0x0091FC50)
bool ECPrivate::Pool::SetSubPoolGranule(unsigned int)
{
    return 0;
}

// the exe folds this trivial body with Stub::NoOp_4 (0x00455850)
void ECPrivate::Pool::DestroySubPool(unsigned int)
{}

// the exe folds this trivial body with Stub::NoOp_4 (0x00455850)
void ECPrivate::Pool::vf40(int)
{}
