#include <stddef.h>
#include <stdio.h>
#include <string.h>
#include <wchar.h>
#include <windows.h>
#include "ECPrivate/MemoryManager.h"
#include "ECPrivate/Block.h"
#include "Multithreading/ScopedLock.h"
#include "Stub.h"

namespace ECPrivate
{
void __cdecl LogPrintf(const char* fmt, ...);
unsigned int __cdecl AlignedBlockSize(unsigned int size, unsigned int alignShift);
}

// FUNCTION: 0x004B93D0
ECPrivate::Pool::~Pool() { }

// From src/Core/0x004B99A0_ECPrivate_Pool_TakeFreeBlock.cpp
// FUNCTION: 0x004B99A0
void* ECPrivate::Pool::TakeFreeBlock(int size)
{
    void* block = 0;
    int idx = 0;
    if (0 < size) {
        do {
            size = size >> 1;
            idx = idx + 1;
        } while (0 < size);
        if (idx >= 0x14) {
            idx = 0x13;
        }
    }
    unsigned int* p = &freeLists[idx];
    while (*p == 0) {
        if (idx >= 0x14) {
            break;
        }
        p = p + 1;
        idx = idx + 1;
    }
    if (idx < 0x14) {
        block = (void*)freeLists[idx];
        if (block != 0) {
            RemoveFreeBlock(block);
        }
    }
    return block;
}

// From src/Core/0x004B9B60_ECPrivate_Pool_RemoveFreeBlock.cpp
// FUNCTION: 0x004B9B60
void ECPrivate::Pool::RemoveFreeBlock(void* block)
{
    if (block != 0) {
        if (((unsigned int*)block)[3] != 0) {
            ((unsigned int*)((unsigned int*)block)[3])[2] = ((unsigned int*)block)[2];
        }
        if (((unsigned int*)block)[2] != 0) {
            ((unsigned int*)((unsigned int*)block)[2])[3] = ((unsigned int*)block)[3];
        }
        int size = (int)((unsigned int*)block)[0];
        int idx = 0;
        if (size > 0) {
            do {
                size = size >> 1;
                idx = idx + 1;
            } while (size > 0);
            idx = idx < 0x14 ? idx : 0x13;
        }
        if (block == (void*)freeLists[idx]) {
            freeLists[idx] = ((unsigned int*)block)[2];
        }
        ((unsigned int*)block)[2] = 0;
        ((unsigned int*)block)[3] = 0;
    }
}

// From src/Core/0x004B93F0_ECPrivate_Pool_Initialize.cpp
// FUNCTION: 0x004B93F0
bool ECPrivate::Pool::Initialize(
    int id, const wchar_t* name, void* a, unsigned int size, unsigned int c, unsigned int d)
{
    if (name == 0 || a == 0 || size == 0 || id == -1) {
        return false;
    }
    ((Stub*)&mutex)->NoOp_4(1);
    Multithreading::ScopedLock lock(&mutex, false);
    lock.Lock(-1);
    wcsncpy(this->name, name, 0x3f);
    arena = a;
    alignShift = c;
    unkF4 = d;
    this->name[0x3f] = L'\0';
    this->id = id;
    arenaSize = size;
    FormatArena();
    return true;
}

// From src/Core/0x004B94F0_ECPrivate_Pool_Reset.cpp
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
    unkF4 = 0;
}

// From src/Core/0x004B9550_ECPrivate_Pool_GetLargestFreeBlock.cpp
// FUNCTION: 0x004B9550
unsigned int ECPrivate::Pool::GetLargestFreeBlock()
{
    unsigned int largest = 0;
    int i = 0x13;
    Multithreading::ScopedLock lock(&mutex, false);
    lock.Lock(-1);
    unsigned int* p = &freeLists[19];
    do {
        if (*p != 0)
            break;
        --i;
        --p;
    } while (i > 0);
    for (unsigned int* n = (unsigned int*)freeLists[i]; n != 0; n = (unsigned int*)n[2]) {
        if (*n > largest) {
            largest = *n;
        }
    }
    return largest;
}

// From src/Core/0x004B95F0_ECPrivate_Pool_GetFragmentation.cpp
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

// From src/Core/0x004B96B0_ECPrivate_Pool_GetFreeBytes.cpp
// FUNCTION: 0x004B96B0
unsigned int ECPrivate::Pool::GetFreeBytes()
{
    unsigned int total = 0;
    Multithreading::ScopedLock lock(&mutex, false);
    lock.Lock(-1);
    for (int i = 0; i < 20; ++i) {
        unsigned int* block = (unsigned int*)freeLists[i];
        while (block != 0) {
            total += block[0];
            block = (unsigned int*)block[2];
        }
    }
    return total;
}

// From src/Core/0x004B9740_ECPrivate_Pool_ContainsAddress.cpp
// FUNCTION: 0x004B9740
bool ECPrivate::Pool::ContainsAddress(void* ptr)
{
    if (firstBlock != 0) {
        return ptr >= firstBlock && ptr < (void*)((char*)firstBlock + usableSize);
    }
    return false;
}

// From src/Core/0x004B9850_ECPrivate_Pool_Pool.cpp
// FUNCTION: 0x004B9850
ECPrivate::Pool::Pool()
    : mutex(true, 0)
{
    Pool::Reset();
}

// From src/Core/0x004B9770_ECPrivate_Pool_FindFit.cpp
// FUNCTION: 0x004B9770
void* __stdcall ECPrivate::Pool::FindFit(void* block, unsigned int size, unsigned int align)
{
    unsigned int* p = (unsigned int*)block;
    __int64 wide = (int)((1u << align) - 1);
    unsigned int* best = 0;
    while (p != 0) {
        unsigned int avail = *p;
        unsigned int pad = (((unsigned int)wide - (unsigned int)p) - 0xf) & (unsigned int)wide;
        pad += 0x18;
        if (avail >= pad + size) {
            unsigned int rem = avail - pad;
            if (rem == size) {
                return p;
            }
            if ((best == 0 || avail < *best) && rem > size) {
                best = p;
            }
        }
        p = (unsigned int*)p[2];
    }
    return best;
}

// From src/Core/0x004B98A0_ECPrivate_Pool_GetBlockSize.cpp
// FUNCTION: 0x004B98A0
unsigned int ECPrivate::Pool::GetBlockSize(void* ptr)
{
    if (ptr != 0) {
        Multithreading::ScopedLock lock(&mutex, false);
        lock.Lock(-1);
        unsigned int* footer = (unsigned int*)((char*)ptr - 0x10);
        if (footer != 0) {
            ptr = (void*)*footer;
            return (unsigned int)ptr;
        }
    }
    return 0;
}

// From src/Core/0x004B9A70_ECPrivate_Pool_GetNextBlock.cpp
// FUNCTION: 0x004B9A70
void* ECPrivate::Pool::GetNextBlock(void* block)
{
    if (block == 0) {
        return firstBlock;
    }
    int p = *(int*)block;
    p += (int)block;
    return ContainsAddress((void*)p) ? (void*)p : 0;
}

// From src/Core/0x004B9AA0_ECPrivate_Pool_GetPreviousBlock.cpp
// FUNCTION: 0x004B9AA0
void* ECPrivate::Pool::GetPreviousBlock(void* block)
{
    if (block == 0) {
        unsigned int* ftr = (unsigned int*)((char*)firstBlock + (usableSize - 8));
        if (ContainsAddress(ftr)) {
            void* p = (char*)firstBlock + (usableSize - *ftr);
            if (ContainsAddress(p)) {
                return p;
            }
        }
    } else {
        unsigned int* ftr = (unsigned int*)((char*)block - 8);
        if (ContainsAddress(ftr)) {
            void* p = (char*)block - *ftr;
            if (ContainsAddress(p)) {
                return p;
            }
        }
    }
    return 0;
}

// From src/Core/0x004B9BD0_ECPrivate_Pool_AccumulateUsedByTag.cpp
// FUNCTION: 0x004B9BD0
void ECPrivate::Pool::AccumulateUsedByTag(unsigned int* totals)
{
    Multithreading::ScopedLock lock(&mutex, false);
    lock.Lock(-1);
    for (unsigned char* block = (unsigned char*)GetNextBlock(0); block != 0;
        block = (unsigned char*)GetNextBlock(block)) {
        if (block[7] != 0) {
            totals[block[4]] += *(unsigned int*)block;
        }
    }
}

// From src/Core/0x004B9D90_ECPrivate_Pool_Free.cpp
// FUNCTION: 0x004B9D90
void ECPrivate::Pool::Free(void* ptr)
{
    if (ptr != 0) {
        Multithreading::ScopedLock lock(&mutex, false);
        lock.Lock(-1);
        char* block = (char*)ptr - 0x10;
        if (block[7] != 0) {
            block[7] = 0;
            char* next = (char*)GetNextBlock(block);
            if (next != 0 && next[7] == 0) {
                RemoveFreeBlock(next);
                ((ECPrivate::Block*)this)->TryMerge(block, next);
            }
            char* prev = (char*)GetPreviousBlock(block);
            if (prev != 0 && prev[7] == 0) {
                RemoveFreeBlock(prev);
                ((ECPrivate::Block*)this)->TryMerge(prev, block);
                block = prev;
            }
            AddFreeBlock(block);
        }
    }
}

// From src/Core/0x004B9E80_ECPrivate_Pool_GetRequestedSize.cpp
// FUNCTION: 0x004B9E80
unsigned int ECPrivate::Pool::GetRequestedSize(void* ptr)
{
    Multithreading::ScopedLock lock(&mutex, false);
    lock.Lock(-1);
    if (ptr != 0) {
        return ((Block*)this)->GetFooterTag((void*)((char*)ptr - 0x10));
    }
    return 0;
}

// From src/Core/0x004B9F30_ECPrivate_Pool_GetUsedBytes.cpp
// FUNCTION: 0x004B9F30
unsigned int ECPrivate::Pool::GetUsedBytes()
{
    void* block = GetNextBlock(0);
    unsigned int total = 0;
    Multithreading::ScopedLock lock(&mutex, false);
    lock.Lock(-1);
    while (block != 0) {
        if (((char*)block)[7] != 0) {
            total += *(unsigned int*)block;
        }
        block = GetNextBlock(block);
    }
    return total;
}

// From src/Core/0x004B9FD0_ECPrivate_Pool_WalkBlocks.cpp
// FUNCTION: 0x004B9FD0
void ECPrivate::Pool::WalkBlocks()
{
    void* block = GetNextBlock(0);
    Multithreading::ScopedLock lock(&mutex, false);
    lock.Lock(-1);
    for (; block != 0; block = GetNextBlock(block)) { }
}

// From src/Core/0x004BA1D0_ECPrivate_Pool_FormatArena.cpp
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
    if (off < arenaSize) {
        unsigned int size = (arenaSize - block) + a;
        usableSize = size;
        if (size >= granule) {
            firstBlock = (void*)block;
            InitBlock((void*)block, size, 8, 0, 0, 0, -1);
            AddFreeBlock(firstBlock);
            result = true;
        } else {
            usableSize = 0;
        }
    }
    return result;
}

// From src/Core/0x004BA790_ECPrivate_Pool_AlignBlock.cpp
// FUNCTION: 0x004BA790
void* ECPrivate::Pool::AlignBlock(void* block, unsigned int shift)
{
    void* footer = ((Block*)this)->GetFooter(block);
    unsigned int* dst;
    __int64 delta;
    __int64 mask = (int)((1 << shift) - 1);
    dst = (unsigned int*)((((unsigned int)block + (unsigned int)mask + 0x10) & ~(unsigned int)mask) - 0x10);
    int lo = (int)((unsigned int)dst - (unsigned int)block);
    delta = lo;
    if (delta != 0) {
        void* prev = this->GetPreviousBlock(block);
        memmove(dst, block, 0x10);
        *dst = *dst - (unsigned int)delta;
        ((Block*)this)->SetFooter(dst, *dst, *(unsigned int*)((char*)footer + 4));
        if (prev != 0) {
            this->GrowBlock(prev, (int)delta);
        }
        return dst;
    }
    return block;
}

// From src/Core/0x004BA830_ECPrivate_Pool_SplitBlock.cpp
// FUNCTION: 0x004BA830
void* ECPrivate::Pool::SplitBlock(void* block, unsigned int newSize)
{
    if (block != 0) {
        unsigned int* blk = (unsigned int*)block;
        char* rem = (char*)block + newSize;
        InitBlock(rem, *blk - newSize, 0, 0, 0, 0, -1);
        *(unsigned int*)block = newSize;
        ((ECPrivate::Block*)this)->SetFooter(block, newSize, 0);
        return rem;
    }
    return 0;
}
