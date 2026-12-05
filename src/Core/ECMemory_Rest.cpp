#include <stdlib.h>
#include <windows.h>
#include <new>
#include "ECMemory/ECMemory.h"
#include "ECMemory/Pools.h"
#include "ECPrivate/MemoryManager.h"
#include "Multithreading/ScopedLock.h"

ECPrivate::MemoryManager *g_memoryManager;

extern int g_ecMemoryInitialized;

namespace ECMemory
{
bool s_poolFallbackEnabled = true;
}

namespace
{

struct PoolTls
{
    unsigned int ids[32];
    unsigned int count;
};

__declspec(thread) PoolTls g_poolTls;
} // namespace

// FUNCTION: 0x00A28600
bool __cdecl ECMemory::AllocateSubPools(int a, int b, void *idA, void *idB, void *extra)
{
    *(int *)idA = -1;
    *(int *)idB = -1;
    return true;
}
