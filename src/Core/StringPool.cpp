#include <stddef.h>
#include <stdio.h>
#include <string.h>
#include <wchar.h>
#include <windows.h>
#include "ECPrivate/MemoryManager.h"
#include "ECPrivate/Block.h"
#include "Multithreading/ScopedLock.h"
#include "Stub.h"

namespace ECPrivate {
void __cdecl LogPrintf(const char* fmt, ...);
unsigned int __cdecl AlignedBlockSize(unsigned int size, unsigned int alignShift);
}


// From src/Core/0x004BACA0_ECPrivate_StringPool_StringPool.cpp
// FUNCTION: 0x004BACA0
ECPrivate::StringPool::~StringPool() {
}

// From src/Core/0x004BAF80_ECPrivate_StringPool_Reallocate.cpp
// FUNCTION: 0x004BAF80
void* ECPrivate::StringPool::Reallocate(void* ptr, unsigned int newSize) {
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
