// The original translation unit of the object 0x004BB5E0..0x004BBD40 (tools/tu_map.py), functions in exe order
// (tools/tu_restore.py).

#include "PCH/CorePCH.h"
#include "ECPrivate/MemoryManager.h"
#include "Multithreading/ScopedLock.h"
#include "ECMemory/Pools.h"
#include <limits.h>
#include <new>
#include <wchar.h>

namespace ECPrivate
{
void __cdecl LogPrintf(const wchar_t *fmt, ...);
} // namespace ECPrivate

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

// FUNCTION: 0x004BB630
int ECPrivate::BlockPool::CreateSubPool(unsigned int size, unsigned int tagB, unsigned int tagA, const wchar_t *name)
{
    Multithreading::ScopedLock lock(&mutex, false);
    lock.Lock(-1);
    unsigned int total = granule + size - 1;
    total -= total % granule;
    void *memory = Pool::Allocate(total, tagB, tagA, -1);
    if (memory != 0)
    {
        for (int i = 0; i < subPoolCount; ++i)
        {
            if (subPools[i].arena != 0)
                continue;

            // The low word identifies the parent pool and the high word selects the subpool.
            const unsigned int subId = (static_cast<unsigned int>(i) << 16) | id;
            wchar_t subPoolName[128];
            if (name == 0)
                swprintf(subPoolName, _countof(subPoolName), L"SubPool %d", i);
            else
                swprintf(subPoolName, _countof(subPoolName), L"SubPool %ls (%d)", name, i);
            if (subPools[i].Initialize(subId, subPoolName, memory, total, 4, 1))
                return subId;
        }
    }
    return -1;
}

// FUNCTION: 0x004BB7E0
void ECPrivate::BlockPool::DestroySubPool(unsigned int id)
{
    Multithreading::ScopedLock lock(&mutex, false);
    lock.Lock(-1);
    const int index = id >> 16;
    if (index >= subPoolCount)
        return;

    if (subPools[index].GetUsedBytes() > 0)
    {
        subPools[index].DebugReport(2, 0, INT_MAX, INT_MAX);
    }
    void *memory = subPools[index].arena;
    Pool::Free(memory);
    subPools[index].Reset();
}

// FUNCTION: 0x004BB8C0
bool ECPrivate::BlockPool::FormatArena()
{
    if (!Pool::FormatArena())
        return false;

    subPoolCount = arenaSize / granule;
    subPools = static_cast<Pool *>(Pool::Allocate(subPoolCount * sizeof(Pool), 4, 6, -1));
    if (subPools != 0)
    {
        for (int i = 0; i < subPoolCount; ++i)
        {
            new (subPools + i) Pool();
        }
        return true;
    }
    return false;
}

// FUNCTION: 0x004BB9A0
void *ECPrivate::BlockPool::Allocate(unsigned int size, unsigned int tagB, unsigned int tagA, int alignShift)
{
    Multithreading::ScopedLock lock(&mutex, false);
    lock.Lock(-1);
    const int index = static_cast<int>(ECMemory::GetCurrentPoolId()) >> 16;
    if (index < subPoolCount && subPools != 0 && subPools[index].arena != 0)
    {
        return subPools[index].Allocate(size, tagB, tagA, alignShift);
    }
    return 0;
}

// FUNCTION: 0x004BBA90
void *ECPrivate::BlockPool::Reallocate(void *ptr, unsigned int newSize)
{
    if (!ptr || !subPools)
        return 0;

    Multithreading::ScopedLock lock(&mutex, false);
    lock.Lock(-1);
    for (int i = 0; i < subPoolCount; ++i)
    {
        if (!subPools[i].arena)
            continue;
        bool contains = subPools[i].ContainsAddress(ptr);
        if (contains)
        {
            return subPools[i].Reallocate(ptr, newSize);
        }
    }
    return 0;
}

// FUNCTION: 0x004BBB90
void ECPrivate::BlockPool::Free(void *ptr)
{
    if (!ptr || !subPools)
        return;

    for (int i = 0; i < subPoolCount; ++i)
    {
        if (subPools[i].arena != 0 && subPools[i].ContainsAddress(ptr))
            subPools[i].Free(ptr);
    }
}

// FUNCTION: 0x004BBC10
void ECPrivate::BlockPool::DebugReport(unsigned int command, unsigned int arg1, unsigned int arg2, unsigned int arg3)
{
    Multithreading::ScopedLock lock(&mutex, false);
    lock.Lock(-1);
    LogPrintf(L"\n-----------------------------------------------\n", name);
    LogPrintf(L"\nBlockPool: %ls\n\n", name);
    Pool::DebugReport(command, arg1, arg2, arg3);
    LogPrintf(L"\n\n-%ls SubPools:-----------------------------\n\n", name);
    if (subPools != 0)
    {
        for (int i = 0; i < subPoolCount; ++i)
        {
            if (subPools[i].arena != 0)
                subPools[i].DebugReport(command, arg1, arg2, arg3);
        }
    }
    LogPrintf(L"\n\n-----------------------------------------------\n\n", name);
}
