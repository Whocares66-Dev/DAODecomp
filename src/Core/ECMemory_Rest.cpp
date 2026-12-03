#include <stdlib.h>
#include <windows.h>
#include <new>
#include "ECMemory/ECMemory.h"
#include "ECMemory/Pools.h"
#include "ECPrivate/MemoryManager.h"
#include "Multithreading/ScopedLock.h"
#include "Stub.h"

ECPrivate::MemoryManager *g_memoryManager;

extern int g_ecMemoryInitialized;

namespace ECMemory
{
bool s_poolFallbackEnabled = true;
}

namespace
{
struct PoolInitEntry
{
    SIZE_T size;
    int id;
    const wchar_t *name;
    unsigned int alignShift;
    unsigned int granule;
};

struct PoolTls
{
    unsigned int ids[32];
    unsigned int count;
};

__declspec(thread) PoolTls g_poolTls;
} // namespace

// FUNCTION: 0x004136A0
void *__cdecl ECMemory::ReallocateOrAllocate(void *ptr, unsigned int size)
{
    if (ptr == 0)
    {
        return ::operator new(size);
    }
    return Reallocate(ptr, size);
}

// From src/Core/0x004136D0_ECMemory_AllocateSwapped.cpp
// FUNCTION: 0x004136D0
void *__cdecl ECMemory::AllocateSwapped(int poolId, unsigned int size)
{
    void *p = ECMemory::Allocate(size, poolId);
    return p;
}

// FUNCTION: 0x00A28600
bool __cdecl ECMemory::AllocateSubPools(int a, int b, void *idA, void *idB, void *extra)
{
    *(int *)idA = -1;
    *(int *)idB = -1;
    return true;
}
