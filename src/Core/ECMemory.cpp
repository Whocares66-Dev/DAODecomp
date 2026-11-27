#include <stdlib.h>
#include <windows.h>
#include <new>
#include "ECMemory/Pools.h"
#include "ECPrivate/MemoryManager.h"
#include "Multithreading/ScopedLock.h"
#include "Stub.h"

extern ECPrivate::MemoryManager* g_memoryManager;

extern int DAT_00BF4624;

struct PoolInitEntry {
    SIZE_T size;
    int id;
    const wchar_t* name;
    unsigned int alignShift;
    unsigned int granule;
};

// From src/Core/0x004136D0_ECMemory_AllocateSwapped.cpp
// FUNCTION: 0x004136D0
void* __cdecl ECMemory::AllocateSwapped(int poolId, unsigned int size)
{
    void* p = ECMemory::Allocate(size, poolId);
    return p;
}

// FUNCTION: 0x004B8DA0
bool __cdecl ECMemory::EnsureInitialized()
{
    if (g_memoryManager != 0) {
        return true;
    }

    bool result = true;
    g_memoryManager = (ECPrivate::MemoryManager*)malloc(sizeof(ECPrivate::MemoryManager));
    new (g_memoryManager) ECPrivate::MemoryManager();
    ((Stub*)&g_memoryManager->mutex)->NoOp_4(1);

    Multithreading::ScopedLock lock(&g_memoryManager->mutex, false);
    lock.Lock(-1);

    g_memoryManager->poolSlots[0] = 0;
    g_memoryManager->poolSlots[1] = 0;
    g_memoryManager->poolSlots[2] = 0;
    g_memoryManager->poolSlots[3] = 0;
    g_memoryManager->poolSlots[0] = &g_memoryManager->pool;
    g_memoryManager->poolSlots[1] = &g_memoryManager->stringPool;
    g_memoryManager->poolSlots[2] = &g_memoryManager->blockPoolA;
    g_memoryManager->poolSlots[3] = &g_memoryManager->blockPoolB;
    g_memoryManager->currentPoolIndex = 1;
    DAT_00BF4624 = -1;

    PoolInitEntry table[3];
    table[0].size = 0x3700000;
    table[0].id = 1;
    table[0].name = L"Strings";
    table[0].alignShift = 1;
    table[0].granule = (unsigned int)-1;

    table[1].size = 0;
    table[1].id = 2;
    table[1].name = L"StreamingMain";
    table[1].alignShift = 1;
    table[1].granule = 0x10000;

    table[2].size = 0;
    table[2].id = 3;
    table[2].name = L"StreamingGPU";
    table[2].alignShift = 1;
    table[2].granule = 0x80000;

    HANDLE heap = GetProcessHeap();
    SIZE_T remaining = 0x35200000;
    if (heap != 0) {
        HeapLock(heap);
        unsigned int i = 0;
        do {
            if (i >= 3) {
                break;
            }
            if (table[i].size != 0) {
                LPVOID p = HeapAlloc(heap, 0, table[i].size);
                if (p != 0) {
                    ECPrivate::Pool* pool = g_memoryManager->poolSlots[g_memoryManager->currentPoolIndex];
                    remaining -= table[i].size;
                    if (table[i].granule != (unsigned int)-1) {
                        pool->SetSubPoolGranule(table[i].granule);
                    }
                    if (!pool->Initialize(table[i].id, table[i].name, p, table[i].size, table[i].alignShift, 0)) {
                        HeapUnlock(heap);
                        result = false;
                    }
                }
            }
            if (result) {
                g_memoryManager->currentPoolIndex++;
                ++i;
            }
        } while (result);

        if (result) {
            LPVOID big = 0;
            do {
                if (remaining <= 0x100000) {
                    break;
                }
                big = HeapAlloc(heap, 0, remaining);
                if (big == 0) {
                    remaining -= 0x100000;
                }
            } while (big == 0);
            HeapUnlock(heap);
            if (big == 0 || !g_memoryManager->poolSlots[0]->Initialize(0, L"Main Pool", big, remaining, 4, 0)) {
                result = false;
            }
        }
    } else {
        result = false;
    }

    lock.Unlock();
    return result;
}

// From src/Core/0x00A28600_ECMemory_AllocateSubPools.cpp
// FUNCTION: 0x00A28600
bool __cdecl ECMemory::AllocateSubPools(int a, int b, void* idA, void* idB, void* extra)
{
    *(int*)idA = -1;
    *(int*)idB = -1;
    return true;
}
