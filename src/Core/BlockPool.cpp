// The original translation unit of the object 0x004BB5E0..0x004BBD40 (tools/tu_map.py), functions in exe order
// (tools/tu_restore.py).

#include "PCH/CorePCH.h"
#include "ECPrivate/MemoryManager.h"
#include "Multithreading/ScopedLock.h"
#include "ECMemory/Pools.h"
#include <new>
#include <wchar.h>

namespace ECPrivate
{
void __cdecl LogPrintf(const wchar_t *fmt, ...);

}

#include <windows.h>
#include <stdio.h>
#include <stdarg.h>
#include <string.h>
#include "ECMemory/PoolScope.h"
#include "ECPrivate/Block.h"

// FUNCTION: 0x004BB5E0
ECPrivate::BlockPool::BlockPool()
{
    subPools = 0;
    subPoolCount = 0;
}

// FUNCTION: 0x004BB600
bool ECPrivate::BlockPool::SetSubPoolGranule(unsigned int size)
{
    granule = size;
    return true;
}

// From src/Core/0x004BA9D0_ECPrivate_Pool_Reallocate.cpp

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

} // namespace

// FUNCTION: 0x004BB630
int ECPrivate::BlockPool::CreateSubPool(unsigned int size, unsigned int tagB, unsigned int tagA, void *name)
{
    Multithreading::ScopedLock lock(&mutex, false);
    lock.Lock(-1);
    unsigned int g = granule;
    unsigned int total = g + size - 1;
    total = total - total % g;
    void *mem = Pool::Allocate(total, tagB, tagA, -1);
    if (mem != 0)
    {
        for (int i = 0; i < subPoolCount; ++i)
        {
            if (subPools[i].arena == 0)
            {
                unsigned int subId = ((unsigned int)i << 16) | id;
                wchar_t buf[128];
                if (name == 0)
                {
                    swprintf(buf, 128, L"SubPool %d", i);
                }
                else
                {
                    swprintf(buf, 128, L"SubPool %ls (%d)", name, i);
                }
                if (subPools[i].Initialize(subId, buf, mem, total, 4, 1))
                {
                    return subId;
                }
            }
        }
    }
    return -1;
}

// FUNCTION: 0x004BB7E0
void ECPrivate::BlockPool::DestroySubPool(unsigned int id)
{
    Multithreading::ScopedLock lock(&mutex, false);
    lock.Lock(-1);
    unsigned int idx = id >> 16;
    if ((int)idx < subPoolCount)
    {
        if (subPools[idx].GetUsedBytes() > 0)
        {
            subPools[idx].DebugReport(2, 0, 0x7fffffff, 0x7fffffff);
        }
        void *arena = subPools[idx].arena;
        Pool::Free(arena);
        subPools[idx].Reset();
    }
}

// FUNCTION: 0x004BB8C0
bool ECPrivate::BlockPool::FormatArena()
{
    Pool *self = (Pool *)this;
    if (self->Pool::FormatArena())
    {
        subPoolCount = arenaSize / granule;
        subPools = (Pool *)self->Pool::Allocate(subPoolCount * sizeof(Pool), 4, 6, -1);
        if (subPools != 0)
        {
            for (int i = 0; i < subPoolCount; ++i)
            {
                new (&subPools[i]) Pool();
            }
            return true;
        }
    }
    return false;
}

// FUNCTION: 0x004BB9A0
void *ECPrivate::BlockPool::Allocate(unsigned int size, unsigned int tagB, unsigned int tagA, int alignShift)
{
    Multithreading::ScopedLock lock(&mutex, false);
    lock.Lock(-1);
    int id = (int)ECMemory::GetCurrentPoolId() >> 16;
    if (id < subPoolCount && subPools != 0 && subPools[id].arena != 0)
    {
        return subPools[id].Allocate(size, tagB, tagA, alignShift);
    }
    return 0;
}

// FUNCTION: 0x004BBA90
void *ECPrivate::BlockPool::Reallocate(void *ptr, unsigned int newSize)
{
    if (ptr && subPools)
    {
        Multithreading::ScopedLock lock(&mutex, false);
        lock.Lock(-1);
        for (int i = 0; i < subPoolCount; ++i)
        {
            if (0 != subPools[i].arena)
            {
                bool present = subPools[i].ContainsAddress(ptr);
                if (present)
                {
                    return subPools[i].Reallocate(ptr, newSize);
                }
            }
        }
    }
    return 0;
}

// FUNCTION: 0x004BBB90
void ECPrivate::BlockPool::Free(void *ptr)
{
    if (ptr != 0 && subPools != 0)
    {
        int i = 0;
        if (0 < subPoolCount)
        {
            do
            {
                if (subPools[i].arena != 0 && subPools[i].ContainsAddress(ptr))
                {
                    subPools[i].Free(ptr);
                }
                ++i;
            } while (i < subPoolCount);
        }
    }
}

// FUNCTION: 0x004BBC10
void ECPrivate::BlockPool::DebugReport(unsigned int command, unsigned int arg1, unsigned int arg2, unsigned int arg3)
{
    Multithreading::ScopedLock lock(&mutex, false);
    lock.Lock(-1);
    ECPrivate::LogPrintf(L"\n-----------------------------------------------\n", name);
    ECPrivate::LogPrintf(L"\nBlockPool: %ls\n\n", name);
    Pool::DebugReport(command, arg1, arg2, arg3);
    ECPrivate::LogPrintf(L"\n\n-%ls SubPools:-----------------------------\n\n", name);
    if (subPools != 0)
    {
        for (int i = 0; i < subPoolCount; ++i)
        {
            if (subPools[i].arena != 0)
                subPools[i].DebugReport(command, arg1, arg2, arg3);
        }
    }
    ECPrivate::LogPrintf(L"\n\n-----------------------------------------------\n\n", name);
}
