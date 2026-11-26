#include <stdlib.h>
#include <windows.h>
#include <new>
#include "ECMemory/Pools.h"
#include "ECPrivate/MemoryManager.h"
#include "Multithreading/ScopedLock.h"
#include "Stub.h"

extern ECPrivate::MemoryManager* g_memoryManager;
extern int DAT_00BF4624;


// From src/Core/0x004136D0_ECMemory_AllocateSwapped.cpp
// FUNCTION: 0x004136D0
void* __cdecl ECMemory::AllocateSwapped(int poolId, unsigned int size)
{
    void* p = ECMemory::Allocate(size, poolId);
    return p;
}

// From src/Core/0x00A28600_ECMemory_AllocateSubPools.cpp
// FUNCTION: 0x00A28600
bool __cdecl ECMemory::AllocateSubPools(int a, int b, void* idA, void* idB, void* extra)
{
    *(int*)idA = -1;
    *(int*)idB = -1;
    return true;
}
