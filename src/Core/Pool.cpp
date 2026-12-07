// The original translation unit of the object 0x004B93D0..0x004BACA0 (tools/tu_map.py), functions in exe order
// (tools/tu_restore.py).

// The original translation unit of the object 0x004B93D0..0x004BACA0 (tools/tu_map.py), functions in exe order
// (tools/tu_restore.py).

#include "PCH/CorePCH.h"
#include "ECPrivate/MemoryManager.h"
#include "Multithreading/ScopedLock.h"
#include "ECPrivate/Block.h"
#include <string.h>
#include <wchar.h>
#include <windows.h>
#include <stdio.h>
#include <stdarg.h>
#include "ECMemory/PoolScope.h"
#include "ECMemory/Pools.h"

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

static inline ECPrivate::Block *BlockAtAddress(unsigned int address)
{
    return reinterpret_cast<ECPrivate::Block *>(address);
}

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
    mutex.SetLockLevel(1);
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
    Block **p = &freeLists[19];
    do
    {
        if (*p != 0)
            break;
        --i;
        --p;
    } while (i > 0);
    for (Block *n = freeLists[i]; n != 0; n = n->next)
    {
        if (n->size > largest)
        {
            largest = n->size;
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
        Block *block = freeLists[i];
        while (block != 0)
        {
            total += block->size;
            block = block->next;
        }
    }
    return total;
}

// FUNCTION: 0x004B9740
bool ECPrivate::Pool::ContainsAddress(void *ptr)
{
    if (firstBlock != 0)
    {
        return ptr >= firstBlock && ptr < firstBlock->Plus(usableSize);
    }
    return false;
}

// FUNCTION: 0x004B9770
ECPrivate::Block *ECPrivate::Pool::FindFit(Block *block, unsigned int size, unsigned int align)
{
    Block *p = block;
    __int64 wide = (int)((1u << align) - 1);
    Block *best = 0;
    while (p != 0)
    {
        unsigned int avail = p->size;
        unsigned int pad = (((unsigned int)wide - (unsigned int)p) - 0xf) & (unsigned int)wide;
        pad += 0x18;
        if (avail >= pad + size)
        {
            unsigned int rem = avail - pad;
            if (rem == size)
            {
                return p;
            }
            if ((best == 0 || avail < best->size) && rem > size)
            {
                best = p;
            }
        }
        p = p->next;
    }
    return best;
}

// From src/Core/0x004B97F0_ECPrivate_Block_GetFooter.cpp
// FUNCTION: 0x004B97F0
ECPrivate::Block::Footer *ECPrivate::Pool::GetFooter(Block *block)
{
    if (block != 0)
    {
        return block->EndFooter();
    }
    return 0;
}

// FUNCTION: 0x004B9810
int ECPrivate::Pool::CreateSubPool(unsigned int size, unsigned int tagB, unsigned int tagA, void *name)
{
    return -1;
}

// FUNCTION: 0x004B9820
unsigned int ECPrivate::Pool::AlignedBlockSize(unsigned int size, unsigned int shift)
{
    __int64 mask = (int)((1 << shift) - 1);
    return ((unsigned int)mask + size + 0x10) & ~(unsigned int)mask;
}

// FUNCTION: 0x004B9850
ECPrivate::Pool::Pool() : mutex(true, 0)
{
    Pool::Reset();
}

// From src/Core/0x004B9880_ECPrivate_Block_GetFooterTag.cpp
// FUNCTION: 0x004B9880
unsigned int ECPrivate::Pool::GetFooterTag(Block *block)
{
    Block::Footer *footer = GetFooter(block);
    if (footer != 0)
    {
        return footer->tag;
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
        Block *block = static_cast<Block *>(ptr) - 1;
        if (block != 0)
        {
            return block->size;
        }
    }
    return 0;
}

// FUNCTION: 0x004B9940
ECPrivate::Block *ECPrivate::Pool::FindFreeBlock(int size, unsigned int align)
{
    Block *result = 0;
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
    Block **p = &freeLists[i];
    while (i < 0x14)
    {
        Block *head = *p;
        if (head != 0)
        {
            result = FindFit(head, size, align);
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
ECPrivate::Block *ECPrivate::Pool::TakeFreeBlock(int size)
{
    Block *block = 0;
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
    Block **p = &freeLists[idx];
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
        block = freeLists[idx];
        if (block != 0)
        {
            RemoveFreeBlock(block);
        }
    }
    return block;
}

// From src/Core/0x004B9A00_ECPrivate_Block_TryMerge.cpp
// FUNCTION: 0x004B9A00
bool ECPrivate::Pool::TryMerge(Block *a, Block *b)
{
    Block *block;
    Block *other;
    if (b < a)
    {
        block = b;
        other = a;
    }
    else
    {
        block = a;
        other = b;
    }
    if (block != 0 && other != 0 && block->Plus(block->size) == other)
    {
        unsigned int size = other->size + block->size;
        block->size = size;
        GetFooter(block)->size = size;
        return true;
    }
    return false;
}

// From src/Core/0x004B9A50_ECPrivate_Block_SetFooter.cpp
// FUNCTION: 0x004B9A50
void ECPrivate::Pool::SetFooter(Block *block, unsigned int size, unsigned int tag)
{
    Block::Footer *footer = GetFooter(block);
    footer->size = size;
    footer->tag = tag;
}

// FUNCTION: 0x004B9A70
ECPrivate::Block *ECPrivate::Pool::GetNextBlock(Block *block)
{
    if (block == 0)
    {
        return firstBlock;
    }
    Block *p = block->Plus(block->size);
    return ContainsAddress(p) ? p : 0;
}

// FUNCTION: 0x004B9AA0
ECPrivate::Block *ECPrivate::Pool::GetPreviousBlock(Block *block)
{
    if (block == 0)
    {
        Block::Footer *ftr = firstBlock->Plus(usableSize)->PrecedingFooter();
        if (ContainsAddress(ftr))
        {
            Block *p = firstBlock->Plus(usableSize - ftr->size);
            if (ContainsAddress(p))
            {
                return p;
            }
        }
    }
    else
    {
        Block::Footer *ftr = block->PrecedingFooter();
        if (ContainsAddress(ftr))
        {
            Block *p = block->Minus(ftr->size);
            if (ContainsAddress(p))
            {
                return p;
            }
        }
    }
    return 0;
}

// FUNCTION: 0x004B9B20
void ECPrivate::Pool::AddFreeBlock(Block *b)
{
    if (b != 0)
    {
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
        Block *head = freeLists[idx];
        freeLists[idx] = b;
        if (head != 0)
        {
            head->prev = b;
            b->next = head;
        }
    }
}

// FUNCTION: 0x004B9B60
void ECPrivate::Pool::RemoveFreeBlock(Block *block)
{
    if (block != 0)
    {
        if (block->prev != 0)
        {
            block->prev->next = block->next;
        }
        if (block->next != 0)
        {
            block->next->prev = block->prev;
        }
        int size = (int)block->size;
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
        if (block == freeLists[idx])
        {
            freeLists[idx] = block->next;
        }
        block->next = 0;
        block->prev = 0;
    }
}

// FUNCTION: 0x004B9BD0
void ECPrivate::Pool::AccumulateUsedByTag(unsigned int *totals)
{
    Multithreading::ScopedLock lock(&mutex, false);
    lock.Lock(-1);
    for (Block *block = GetNextBlock(0); block != 0; block = GetNextBlock(block))
    {
        if (block->flags != 0)
        {
            totals[block->tagA] += block->size;
        }
    }
}

// FUNCTION: 0x004B9C80
bool ECPrivate::Pool::ExtractPrintableText(Block *block, wchar_t *out, int maxChars)
{
    int remain = GetFooterTag(block);
    int room = maxChars - 1;
    wchar_t *src = static_cast<wchar_t *>(static_cast<void *>(block + 1));
    wchar_t *dst = out;
    wchar_t *start = src;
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
            src = static_cast<wchar_t *>(static_cast<void *>(static_cast<char *>(static_cast<void *>(src)) + 1));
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
        Block *block = static_cast<Block *>(ptr) - 1;
        if (block->flags != 0)
        {
            block->flags = 0;
            Block *next = GetNextBlock(block);
            if (next != 0 && next->flags == 0)
            {
                RemoveFreeBlock(next);
                TryMerge(block, next);
            }
            Block *prev = GetPreviousBlock(block);
            if (prev != 0 && prev->flags == 0)
            {
                RemoveFreeBlock(prev);
                TryMerge(prev, block);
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
        return GetFooterTag(static_cast<Block *>(ptr) - 1);
    }
    return 0;
}

// FUNCTION: 0x004B9F30
unsigned int ECPrivate::Pool::GetUsedBytes()
{
    Block *block = GetNextBlock(0);
    unsigned int total = 0;
    Multithreading::ScopedLock lock(&mutex, false);
    lock.Lock(-1);
    while (block != 0)
    {
        if (block->flags != 0)
        {
            total += block->size;
        }
        block = GetNextBlock(block);
    }
    return total;
}

// FUNCTION: 0x004B9FD0
void ECPrivate::Pool::WalkBlocks()
{
    Block *block = GetNextBlock(0);
    Multithreading::ScopedLock lock(&mutex, false);
    lock.Lock(-1);
    for (; block != 0; block = GetNextBlock(block))
    {
    }
}

// GrowBlock and Allocate keep the block pointer in EDX across GetFooter in VC8.
// FUNCTION: 0x004BA070
void ECPrivate::Pool::GrowBlock(Block *block, int delta)
{
    if (block != 0)
    {
        const Block::Footer *footer = GetFooter(block);
        block->size += delta;
        SetFooter(block, block->size, footer->tag);
    }
}

// FUNCTION: 0x004BA0A0
void ECPrivate::Pool::InitBlock(Block *block, unsigned int size, unsigned char alignShift, unsigned int requested,
                                unsigned char used, int unused1, int unused2)
{
    if (!block)
    {
        return;
    }
    Block *h = block;
    h->size = size;
    h->flags = used;
    h->shift = alignShift;
    h->tagA = 0;
    h->next = 0;
    h->prev = 0;
    h->tagB = 0xff;
    SetFooter(block, size, requested);
}

// FUNCTION: 0x004BA0F0
void ECPrivate::Pool::PrintBlock(Block *block, const wchar_t *label)
{
    wchar_t text[256];
    bool bVar1 = ExtractPrintableText(block, text, 0xfe);
    if (block->flags == 0)
    {
        LogPrintf(L"%ls, %p, size %d, FREE\n", label, block, GetBlockSize(block));
    }
    else if (bVar1)
    {
        LogPrintf(L"%ls, %p, requested %d, size %d, %ls, %ls, %s, File:%ls[%d] "
                  L"(%d), Text: \"%ls\"\n",
                  label, block, GetFooterTag(block), block->size, name, (void *)0,
                  (void *)0, "?", -1, -1, text);
    }
    else
    {
        LogPrintf(L"%ls, %p, requested %d, size %d, %ls, %ls, %s, File:%ls[%d] (%d)\n", label, block,
                  GetFooterTag(block), block->size, name, (void *)0, (void *)0, "?", -1,
                  -1);
    }
}

// FUNCTION: 0x004BA1D0
bool ECPrivate::Pool::FormatArena()
{
    bool result = false;
    memset(freeLists, 0, 0x50);
    unsigned int a = (unsigned int)arena;
    Block *block = static_cast<Block *>(PoolAlignAddress(static_cast<Block *>(arena) + 1, 16)) - 1;
    unsigned int off = (unsigned int)block - a;
    usableSize = 0;
    firstBlock = 0;
    unkF8 = 1;
    if (off < arenaSize)
    {
        unsigned int size = (arenaSize - (unsigned int)block) + a;
        usableSize = size;
        if (size >= granule)
        {
            firstBlock = block;
            InitBlock(block, size, 8, 0, 0, 0, -1);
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
        for (Block *block = GetNextBlock(0); block; block = GetNextBlock(block))
        {
            if ((command == 0 || block->flags) && block->size >= arg1 && (arg2 == 0x7fffffff || block->tagA == arg2) &&
                (arg3 == 0x7fffffff || block->tagB == arg3))
            {
                PrintBlock(block, L"Block");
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
        for (Block *block = GetNextBlock(0); block; block = GetNextBlock(block))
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
        for (Block *block = GetNextBlock(0); block; block = GetNextBlock(block))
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
        for (Block *block = GetNextBlock(0); block; block = GetNextBlock(block))
        {
            if (GetBlockFlags(*block))
            {
                SetBlockFlags(*block, GetBlockFlags(*block) | 2);
            }
        }
        break;
    case 7:
        for (Block *block = GetNextBlock(0); block; block = GetNextBlock(block))
        {
            if (GetBlockFlags(*block) & 2)
            {
                SetBlockFlags(*block, GetBlockFlags(*block) & ~2);
            }
        }
        break;
    case 8:
        for (Block *block = GetNextBlock(0); block; block = GetNextBlock(block))
        {
            unsigned int flags = block->flags;
            if (flags && !(flags & 2))
            {
                PrintBlock(block, L"BLOCK");
            }
        }
        break;
    case 10:
        for (Block *block = GetNextBlock(0); block; block = GetNextBlock(block))
        {
            unsigned int flags = block->flags;
            if (flags && !(flags & 2))
            {
                PrintBlock(block, L"BLOCK");
            }
        }
        break;
    }
}

// FUNCTION: 0x004BA790
ECPrivate::Block *ECPrivate::Pool::AlignBlock(Block *block, unsigned int shift)
{
    Block::Footer *footer = GetFooter(block);
    Block *dst;
    __int64 delta;
    __int64 mask = (int)((1 << shift) - 1);
    dst = BlockAtAddress((((unsigned int)block + (unsigned int)mask + 0x10) & ~(unsigned int)mask) - 0x10);
    int lo = (int)((unsigned int)dst - (unsigned int)block);
    delta = lo;
    if (delta != 0)
    {
        Block *prev = this->GetPreviousBlock(block);
        memmove(dst, block, sizeof(Block));
        dst->size = dst->size - (unsigned int)delta;
        SetFooter(dst, dst->size, footer->tag);
        if (prev != 0)
        {
            this->GrowBlock(prev, (int)delta);
        }
        return dst;
    }
    return block;
}

// FUNCTION: 0x004BA830
ECPrivate::Block *ECPrivate::Pool::SplitBlock(Block *block, unsigned int newSize)
{
    if (block != 0)
    {
        Block *rem = block->Plus(newSize);
        InitBlock(rem, block->size - newSize, 0, 0, 0, 0, -1);
        block->size = newSize;
        SetFooter(block, newSize, 0);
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
    Block *block = FindFreeBlock(rounded, alignShift);
    if (block != 0)
    {
        RemoveFreeBlock(block);

        unsigned int minSize = granule;
        void *end = PoolAlignAddress(block + 1, alignShift);
        unsigned int need = block->OffsetTo(end) + rounded + 8;
        if (minSize > need)
        {
            need = minSize;
        }
        if (block->size > minSize + need)
        {
            Block *rest = SplitBlock(block, need);
            AddFreeBlock(rest);
        }
        block->shift = static_cast<unsigned char>(alignShift);
        block->flags = 1;
        Block *aligned = AlignBlock(block, alignShift);
        Block::Footer *footer = GetFooter(aligned);
        footer->tag = size;
        return PoolAlignAddress(aligned + 1, alignShift);
    }
    return 0;
}

namespace ECMemory
{
__forceinline PoolScope::~PoolScope()
{
    PopPoolId(poolId);
}

} // namespace ECMemory

namespace
{
// The footer after the payload.
enum
{
    kBlockFooterSize = sizeof(ECPrivate::Block::Footer)
};

__forceinline unsigned int AlignedPayloadAddress(ECPrivate::Block *block)
{
    __int64 mask = (1 << block->shift) - 1;
    return ((unsigned int)(block + 1) + mask) & ~mask;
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
    return (unsigned int)PoolAlignAddress(block + 1, block->shift);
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
        if (!canMerge || !(block = pool->GetNextBlock(block)))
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
    while (needed && (next = pool->GetNextBlock(next)) != 0)
    {
        unsigned int size = next->size;
        pool->RemoveFreeBlock(next);
        pool->TryMerge(block, next);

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
                ECPrivate::Block *rest = pool->SplitBlock(block, splitSize);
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
    Block *block = static_cast<Block *>(ptr) - 1;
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
            GetFooter(block)->tag = newSize;
            return ptr;
        }
        else
        {
            ECMemory::PoolScope scope(id);
            int shift = block->shift;
            void *result = ECMemory::Allocate(newSize, shift);
            if (!result)
            {
                return 0;
            }
            memcpy(result, ptr, block->size - (sizeof(Block) + kBlockFooterSize));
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
            Block *split = SplitBlock(block, size);
            Block *next = GetNextBlock(split);
            if (next && !next->flags)
            {
                RemoveFreeBlock(next);
                TryMerge(split, next);
            }
            AddFreeBlock(split);
        }
        GetFooter(block)->tag = newSize;
        return ptr;
    }
    GetFooter(block)->tag = newSize;
    return ptr;
}

// the exe folds this trivial body with Stub::ReturnFalse_4 (0x0091FC50)
bool ECPrivate::Pool::SetSubPoolGranule(unsigned int)
{
    return 0;
}

// the exe folds this trivial body with Stub::NoOp_4 (0x00455850)
void ECPrivate::Pool::DestroySubPool(unsigned int)
{
}

// the exe folds this trivial body with Stub::NoOp_4 (0x00455850)
void ECPrivate::Pool::vf40(int)
{
}
