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


// From src/Core/0x004BBA90_ECPrivate_BlockPool_Reallocate.cpp
// FUNCTION: 0x004BBA90
void* ECPrivate::BlockPool::Reallocate(void* ptr, unsigned int newSize)
{
    if (ptr && subPools) {
        Multithreading::ScopedLock lock(&mutex, false);
        lock.Lock(-1);
        for (int i = 0; i < subPoolCount; ++i) {
            if (0 != subPools[i].arena) {
                bool present = subPools[i].ContainsAddress(ptr);
                if (present & present) {
                    return subPools[i].Reallocate(ptr, newSize);
                }
            }
        }
    }
    return 0;
}
