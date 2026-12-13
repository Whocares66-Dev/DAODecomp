// The original translation unit of the object 0x004B93D0..0x004BACA0 (tools/tu_map.py), functions in exe order
// (tools/tu_restore.py).

#include "PCH/CorePCH.h"
#include "ECPrivate/MemoryManager.h"
#include "Multithreading/ScopedLock.h"
#include "ECPrivate/Block.h"
#include <new>
#include <string.h>
#include <wchar.h>
#include <windows.h>
#include "ECMemory/PoolScope.h"
#include "ECMemory/Pools.h"

// FUNCTION: 0x004B93D0
ECPrivate::Pool::~Pool()
{
}

// FUNCTION: 0x004B93F0
bool ECPrivate::Pool::Initialize(int id, const wchar_t *name, void *memory, unsigned int size,
                                 unsigned int alignmentShift, unsigned int fallbackPolicy)
{
    if (name == 0 || memory == 0 || size == 0 || id == -1)
    {
        return false;
    }
    mutex.SetLockLevel(1);
    Multithreading::ScopedLock lock(&mutex, false);
    lock.Lock(-1);
    wcsncpy(this->name, name, _countof(this->name) - 1);
    arena = memory;
    alignShift = alignmentShift;
    allocationFallbackPolicy = fallbackPolicy;
    this->name[_countof(this->name) - 1] = L'\0';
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
    int i = kFreeListCount - 1;
    Multithreading::ScopedLock lock(&mutex, false);
    lock.Lock(-1);
    while (i > 0 && !freeLists[i])
        --i;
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
    unsigned int freeBytes = GetFreeBytes();
    return (1.0f - static_cast<float>(largest) / freeBytes) * 100.0f;
}

// FUNCTION: 0x004B96B0
unsigned int ECPrivate::Pool::GetFreeBytes()
{
    unsigned int total = 0;
    Multithreading::ScopedLock lock(&mutex, false);
    lock.Lock(-1);
    for (int i = 0; i < kFreeListCount; ++i)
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
        const char *begin = firstBlock->Bytes();
        return ptr >= begin && ptr < begin + usableSize;
    }
    return false;
}

// FUNCTION: 0x004B9770
ECPrivate::Block *ECPrivate::Pool::FindFit(Block *block, unsigned int size, unsigned int align)
{
    Block *p = block;
    const __int64 mask = Block::AlignmentMask(align);
    Block *best = 0;
    while (p != 0)
    {
        unsigned int avail = p->size;
        unsigned int pad = p->AlignmentPadding(mask);
        pad += sizeof(Block) + sizeof(Block::Footer);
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
int ECPrivate::Pool::CreateSubPool(unsigned int size, unsigned int tagB, unsigned int tagA, const wchar_t *name)
{
    return -1;
}

// FUNCTION: 0x004B9820
void *ECPrivate::Pool::AlignedBlockSize(Block *block, unsigned int shift)
{
    return block->AlignedPayload(shift);
}

// FUNCTION: 0x004B9850
ECPrivate::Pool::Pool() : mutex(true, 0)
{
    Reset();
}

// FUNCTION: 0x004B9880
unsigned int ECPrivate::Pool::GetFooterTag(Block *block)
{
    Block::Footer *footer = GetFooter(block);
    if (footer != 0)
    {
        return footer->requestedSize;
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
        Block *block = Block::FromPayload(ptr);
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
    int i = FreeListIndex(size);
    while (!result && i < kFreeListCount)
    {
        Block *head = freeLists[i];
        if (head != 0)
        {
            result = FindFit(head, size, align);
        }
        i++;
    }
    return result;
}

// FUNCTION: 0x004B99A0
ECPrivate::Block *ECPrivate::Pool::TakeFreeBlock(int size)
{
    Block *block = 0;
    int idx = FreeListIndex(size);
    // The original reads the list before checking the upper bound.
    while (!freeLists[idx] && idx < kFreeListCount)
        ++idx;
    if (idx < kFreeListCount)
    {
        block = freeLists[idx];
        if (block != 0)
        {
            RemoveFreeBlock(block);
        }
    }
    return block;
}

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
    if (block != 0 && other != 0 && block->OffsetBy(block->size) == other)
    {
        unsigned int size = other->size + block->size;
        block->size = size;
        GetFooter(block)->size = size;
        return true;
    }
    return false;
}

// FUNCTION: 0x004B9A50
void ECPrivate::Pool::SetFooter(Block *block, unsigned int size, unsigned int requestedSize)
{
    Block::Footer *footer = GetFooter(block);
    footer->size = size;
    footer->requestedSize = requestedSize;
}

// FUNCTION: 0x004B9A70
ECPrivate::Block *ECPrivate::Pool::GetNextBlock(Block *block)
{
    if (block == 0)
    {
        return firstBlock;
    }
    Block *p = block->OffsetBy(block->size);
    return ContainsAddress(p) ? p : 0;
}

// FUNCTION: 0x004B9AA0
ECPrivate::Block *ECPrivate::Pool::GetPreviousBlock(Block *block)
{
    if (block == 0)
    {
        Block::Footer *ftr = firstBlock->FooterBefore(usableSize);
        if (ContainsAddress(ftr))
        {
            Block *p = firstBlock->OffsetBy(usableSize - ftr->size);
            if (ContainsAddress(p))
            {
                return p;
            }
        }
    }
    else
    {
        Block::Footer *ftr = block->FooterBefore(0);
        if (ContainsAddress(ftr))
        {
            const ptrdiff_t previousSize = ftr->size;
            Block *p = block->OffsetBy(-previousSize);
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
        int idx = FreeListIndex(b->size);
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
        int idx = FreeListIndex(block->size);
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

// A printable run can start at any byte offset in the block.
static inline wchar_t ReadWideChar(const char *src)
{
    wchar_t codeUnit[1];
    memcpy(codeUnit, src, sizeof(codeUnit));
    return codeUnit[0];
}

// FUNCTION: 0x004B9C80
bool ECPrivate::Pool::ExtractPrintableText(Block *block, wchar_t *out, int maxChars)
{
    int remainingBytes = GetFooterTag(block);
    int charsAvailable = maxChars - 1;
    const char *src = block->Payload();
    wchar_t *dst = out;
    const char *runStart = src;
    bool first = true;
    bool wrote = false;

    int runLength = 0;
    while (remainingBytes > 0)
    {
        if (charsAvailable <= 0)
            break;
        wchar_t current = ReadWideChar(src);
        if (current >= L'!')
        {
            do
            {
                if (current > L'~' || remainingBytes <= 0)
                    break;
                src += sizeof(wchar_t);
                runLength++;
                remainingBytes -= sizeof(wchar_t);
                current = ReadWideChar(src);
            } while (current >= L'!');
            if (runLength >= 3)
            {
                if (!first)
                {
                    *dst++ = L' ';
                    charsAvailable--;
                }
                if (charsAvailable > 0)
                {
                    if (runLength >= charsAvailable)
                        runLength = charsAvailable;
                    memcpy(dst, runStart, runLength * sizeof(wchar_t));
                    charsAvailable -= runLength;
                    dst += runLength;
                    first = false;
                    wrote = true;
                }
            }
        }
        runLength = 0;
        for (;;)
        {
            current = ReadWideChar(src);
            if ((current >= L'!' && current <= L'~') || remainingBytes <= 0 || charsAvailable <= 0)
                break;
            ++src;
            remainingBytes--;
        }
        runStart = src;
    }
    *dst = L'\0';
    return wrote;
}

// FUNCTION: 0x004B9D90
void ECPrivate::Pool::Free(void *ptr)
{
    if (ptr != 0)
    {
        Multithreading::ScopedLock lock(&mutex, false);
        lock.Lock(-1);
        Block *block = Block::FromPayload(ptr);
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
        return GetFooterTag(Block::FromPayload(ptr));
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
        SetFooter(block, block->size, footer->requestedSize);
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
    block->size = size;
    block->flags = used;
    block->shift = alignShift;
    block->tagA = 0;
    block->next = 0;
    block->prev = 0;
    block->tagB = 0xff;
    SetFooter(block, size, requested);
}

// FUNCTION: 0x004BA0F0
void ECPrivate::Pool::PrintBlock(Block *block, const wchar_t *label)
{
    wchar_t text[256];
    bool hasText = ExtractPrintableText(block, text, _countof(text) - 2);
    if (block->flags == 0)
    {
        LogPrintf(L"%ls, %p, size %d, FREE\n", label, block, GetBlockSize(block));
    }
    else if (hasText)
    {
        LogPrintf(L"%ls, %p, requested %d, size %d, %ls, %ls, %s, File:%ls[%d] "
                  L"(%d), Text: \"%ls\"\n",
                  label, block, GetFooterTag(block), block->size, name, 0, 0, "?", -1, -1, text);
    }
    else
    {
        LogPrintf(L"%ls, %p, requested %d, size %d, %ls, %ls, %s, File:%ls[%d] (%d)\n", label, block,
                  GetFooterTag(block), block->size, name, 0, 0, "?", -1, -1);
    }
}

// FUNCTION: 0x004BA1D0
bool ECPrivate::Pool::FormatArena()
{
    bool result = false;
    memset(freeLists, 0, sizeof(freeLists));
    char *base = static_cast<char *>(arena);
    const uintptr_t payload = Block::PayloadAddress(arena);
    char *start = Block::AlignAddress(payload, Block::AlignmentMask(16)) - sizeof(Block);
    unsigned int offset = start - base;
    usableSize = 0;
    firstBlock = 0;
    unkF8 = 1;
    if (offset < arenaSize)
    {
        unsigned int size = base + arenaSize - start;
        usableSize = size;
        if (size >= granule)
        {
            firstBlock = new (start) Block;
            InitBlock(firstBlock, size, 8, 0, 0, 0, -1);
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

static __forceinline void PrintUnmarkedBlocks(ECPrivate::Pool &pool)
{
    for (ECPrivate::Block *block = pool.GetNextBlock(0); block; block = pool.GetNextBlock(block))
    {
        unsigned int flags = block->flags;
        if (flags && !(flags & ECPrivate::Block::Marked))
            pool.PrintBlock(block, L"BLOCK");
    }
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
        LogPrintf(L"Memory Used: %d / %d (%.1f%%)\n\n", used, arenaSize, static_cast<float>(used) / arenaSize * 100.0);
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
                    wchar_t c;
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
                    line[n++] = c;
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
        int used[kFreeListCount], freeCount[kFreeListCount];
        memset(used, 0, sizeof(used));
        memset(freeCount, 0, sizeof(freeCount));
        for (Block *block = GetNextBlock(0); block; block = GetNextBlock(block))
        {
            int i = FreeListIndex(block->size);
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
        for (int i = 0; i < kFreeListCount; ++i)
        {
            LogPrintf(L"%d : %d\n", 1 << i, freeCount[i]);
            total += freeCount[i];
        }
        LogPrintf(L"\n\n%d free blocks. \n\nAllocated Blocks:\n", total);
        total = 0;
        for (int j = 0; j < kFreeListCount; ++j)
        {
            LogPrintf(L"%d : %d\n", 1 << j, used[j]);
            total += used[j];
        }
        LogPrintf(L"\n\n%d allocated blocks. \n\n", total);
    }
    // Fall through to mark the current allocations.
    case 6:
        for (Block *block = GetNextBlock(0); block; block = GetNextBlock(block))
        {
            if (block->flags)
            {
                block->Mark();
            }
        }
        break;
    case 7:
        for (Block *block = GetNextBlock(0); block; block = GetNextBlock(block))
        {
            if (block->flags & Block::Marked)
            {
                block->ClearMark();
            }
        }
        break;
    case 8:
        PrintUnmarkedBlocks(*this);
        break;
    case 10:
        PrintUnmarkedBlocks(*this);
        break;
    }
}

// FUNCTION: 0x004BA790
ECPrivate::Block *ECPrivate::Pool::AlignBlock(Block *block, unsigned int shift)
{
    Block::Footer *footer = GetFooter(block);
    Block *dst = Block::FromPayload(block->AlignedPayload(shift));
    __int64 delta = block->OffsetTo(dst);
    if (delta != 0)
    {
        Block *prev = GetPreviousBlock(block);
        memmove(dst, block, sizeof(Block));
        dst->size -= delta;
        SetFooter(dst, dst->size, footer->requestedSize);
        if (prev != 0)
        {
            GrowBlock(prev, delta);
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
        Block *rem = new (block->Bytes() + newSize) Block;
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
    const unsigned int rounded = Block::RoundSize(size);
    Block *block = FindFreeBlock(rounded, alignShift);
    if (block != 0)
    {
        RemoveFreeBlock(block);

        unsigned int minSize = granule;
        void *payload = block->AlignedPayload(alignShift);
        unsigned int need = block->OffsetTo(payload) + rounded + sizeof(Block::Footer);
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
        block->flags = Block::InUse;
        Block *aligned = AlignBlock(block, alignShift);
        Block::Footer *footer = GetFooter(aligned);
        footer->requestedSize = size;
        return aligned->AlignedPayload(alignShift);
    }
    return 0;
}

namespace
{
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
            unsigned int available = block->AvailableSize();
            unsigned int minSize = pool->granule;
            if (available >= minSize + alignedSize)
            {
                void *aligned = block->AlignedPayload();
                unsigned int overhead = block->OffsetTo(aligned);
                unsigned int splitSize = overhead + alignedSize + sizeof(ECPrivate::Block::Footer);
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
    const unsigned int alignedSize = Block::RoundSize(newSize);
    if (!ptr || alignedSize <= 0)
    {
        return 0;
    }

    Multithreading::ScopedLock lock(&mutex, false);
    lock.Lock(-1);
    Block *block = Block::FromPayload(ptr);
    unsigned int blockSize = block->size;
    unsigned int available = block->AvailableSize();

    if (alignedSize > available)
    {
        unsigned int needed = alignedSize - available;
        // Check the entire run before removing any of its free blocks.
        unsigned int remaining = needed;
        Block *cursor = block;
        bool canMerge = true;
        while (remaining && canMerge && (cursor = GetNextBlock(cursor)) != 0)
        {
            if (cursor->flags)
                canMerge = false;
            else
            {
                if (cursor->size > remaining)
                {
                    remaining = 0;
                    break;
                }
                remaining -= cursor->size;
            }
        }
        if (!remaining)
        {
            GrowInPlacePool(this, block, needed, alignedSize);
            GetFooter(block)->requestedSize = newSize;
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
            memcpy(result, ptr, block->size - (sizeof(Block) + sizeof(Block::Footer)));
            Free(ptr);
            return result;
        }
    }
    else if (alignedSize < available)
    {
        void *aligned = AlignedBlockSize(block, block->shift);
        unsigned int overhead = block->OffsetTo(aligned);
        unsigned int size = overhead + alignedSize + sizeof(Block::Footer);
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
        GetFooter(block)->requestedSize = newSize;
        return ptr;
    }
    GetFooter(block)->requestedSize = newSize;
    return ptr;
}

// the exe folds this trivial body with Stub::ReturnFalse_4 (0x0091FC50)
bool ECPrivate::Pool::SetSubPoolGranule(unsigned int)
{
    return false;
}

// the exe folds this trivial body with Stub::NoOp_4 (0x00455850)
void ECPrivate::Pool::DestroySubPool(unsigned int)
{
}

// the exe folds this trivial body with Stub::NoOp_4 (0x00455850)
void ECPrivate::Pool::vf40(int)
{
}
