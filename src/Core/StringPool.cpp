#include <stddef.h>
#include <stdio.h>
#include <string.h>
#include <wchar.h>
#include <windows.h>
#include "ECMemory/Pools.h"
#include "ECPrivate/MemoryManager.h"
#include "ECPrivate/Block.h"
#include "Multithreading/ScopedLock.h"
#include "Stub.h"

namespace ECPrivate
{
void __cdecl LogPrintf(const char* fmt, ...);
unsigned int __cdecl AlignedBlockSize(unsigned int size, unsigned int alignShift);
}

// From src/Core/0x004BACA0_ECPrivate_StringPool_StringPool.cpp
// FUNCTION: 0x004BACA0
ECPrivate::StringPool::~StringPool() { }

// FUNCTION: 0x004BACB0
ECPrivate::StringPool::StringPool() : ECPrivate::Pool()
{
    // Size limits, followed by their free-list indexes.
    unk120[0] = 0x60;
    unk120[1] = 0x600;
    int n = 0;
    int v = 0x78;
    do {
        v >>= 1;
        n = n + 1;
    } while (v > 0);
    if (n >= 0x14) {
        n = 0x13;
    }
    unk120[2] = n;
    int m = 0;
    int w = 0x618;
    do {
        w >>= 1;
        m = m + 1;
    } while (w > 0);
    if (m >= 0x14) {
        m = 0x13;
    }
    unk120[3] = m;
}

// FUNCTION: 0x004BAD50
bool ECPrivate::StringPool::FormatArena()
{
    if (Pool::FormatArena()) {
        unkFC = 0;
        void* p = Pool::Allocate(unk120[0], 0x7fffffff, 0x7fffffff, alignShift);
        unsigned int* hdr = (unsigned int*)((char*)p - 0x10);
        unsigned int n = (arenaSize * 8 / 10) / *hdr;
        do {
            p = Pool::Allocate(unk120[0], 0x7fffffff, 0x7fffffff, alignShift);
            if (p == 0) {
                goto rebuildFreeLists;
            }
            n = n - 1;
        } while (n != 0);
        do {
            p = Pool::Allocate(unk120[1], 0x7fffffff, 0x7fffffff, alignShift);
        } while (p != 0);
    rebuildFreeLists:
        ECMemory::SetPoolFallback(false);
        for (p = GetNextBlock(0); p != 0; p = GetNextBlock(p)) {
            if (static_cast<Block*>(p)->flags != 0) {
                this->AddFreeBlock(p);
            } else {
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
void* ECPrivate::StringPool::Allocate(unsigned int size, unsigned int, unsigned int, int)
{
    Multithreading::ScopedLock lock(&mutex, false);
    lock.Lock(-1);
    Block* block = 0;
    if ((size > unk120[0] || (block = reinterpret_cast<Block*>(freeLists[unk120[2]])) == 0) &&
        (size >= unk120[1] || (block = reinterpret_cast<Block*>(freeLists[unk120[3]])) == 0)) {
        return 0;
    }
    this->RemoveFreeBlock(block);
    block->flags = 1;
    void* footer = reinterpret_cast<Block*>(this)->GetFooter(block);
    ((unsigned int*)footer)[1] = size;
    int alignment = 1 << this->alignShift;
    int m32 = alignment;
    m32 = m32 - 1;
    __int64 mask = m32;
    return (void*)((unsigned int)(mask + (int)block + 0x10) & ~(unsigned int)mask);
}

// From src/Core/0x004BAF80_ECPrivate_StringPool_Reallocate.cpp
// FUNCTION: 0x004BAF80
void* ECPrivate::StringPool::Reallocate(void* ptr, unsigned int newSize)
{
    void* dst;
    unsigned int* footer;
    if (ptr != 0) {
        Multithreading::ScopedLock lock((char*)this + 0x100, false);
        lock.Lock(-1);
        unsigned char* blk = (unsigned char*)ptr - 0x10;
        footer = (unsigned int*)((ECPrivate::Block*)this)->GetFooter(blk);
        if (*(unsigned int*)blk < newSize) {
            int align = blk[6];
            unsigned int tagA = blk[4];
            unsigned int tagB = blk[5];
            dst = this->Allocate(newSize, tagB, tagA, align);
            if (dst != 0) {
                memcpy(dst, ptr, footer[1]);
                this->Free(ptr);
            }
        } else {
            dst = ptr;
            footer[1] = newSize;
        }
        return dst;
    }
    return 0;
}

// From src/Core/0x004BB070_ECPrivate_StringPool_Free.cpp
// FUNCTION: 0x004BB070
void ECPrivate::StringPool::Free(void* ptr)
{
    if (ptr) {
        Multithreading::ScopedLock lock(&this->mutex, false);
        lock.Lock(-1);
        char* block = (char*)ptr - 0x10;
        if (block[7] != 0) {
            this->AddFreeBlock(block);
        }
    }
}
