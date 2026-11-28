#include <stdlib.h>
#include <windows.h>
#include <new>
#include "ECMemory/ECMemory.h"
#include "ECMemory/Pools.h"
#include "ECPrivate/MemoryManager.h"
#include "Multithreading/ScopedLock.h"
#include "Stub.h"

extern ECPrivate::MemoryManager *g_memoryManager;

extern int DAT_00BF4624;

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

// FUNCTION: 0x004B8AF0
unsigned int __cdecl ECMemory::GetCurrentPoolId()
{
    if (g_poolTls.count > 0)
    {
        return g_poolTls.ids[g_poolTls.count - 1];
    }
    return 0;
}

// FUNCTION: 0x004B8B20
void __cdecl ECMemory::PushPoolId(unsigned int id) throw()
{
    if (id != 0xffffffff)
    {
        unsigned int n = g_poolTls.count;
        if (n < 32)
        {
            g_poolTls.ids[n] = id;
            g_poolTls.count = n + 1;
        }
    }
}

// FUNCTION: 0x004B8B60
void __cdecl ECMemory::PopPoolId(unsigned int id) throw()
{
    if (id != 0xffffffff)
    {
        if (g_poolTls.count > 0)
        {
            g_poolTls.count = g_poolTls.count - 1;
        }
    }
}

// FUNCTION: 0x004B8BE0
void ECMemory::SetPoolFallback(bool enabled)
{
    Multithreading::ScopedLock lock(&g_memoryManager->mutex, false);
    lock.Lock(-1);
    s_poolFallbackEnabled = enabled;
}

// FUNCTION: 0x004B8DA0
bool __cdecl ECMemory::EnsureInitialized()
{
    if (g_memoryManager != 0)
    {
        return true;
    }

    bool result = true;
    g_memoryManager = (ECPrivate::MemoryManager *)malloc(sizeof(ECPrivate::MemoryManager));
    new (g_memoryManager) ECPrivate::MemoryManager();
    ((Stub *)&g_memoryManager->mutex)->NoOp_4(1);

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
    if (heap != 0)
    {
        HeapLock(heap);
        unsigned int i = 0;
        do
        {
            if (i >= 3)
            {
                break;
            }
            if (table[i].size != 0)
            {
                LPVOID p = HeapAlloc(heap, 0, table[i].size);
                if (p != 0)
                {
                    ECPrivate::Pool *pool = g_memoryManager->poolSlots[g_memoryManager->currentPoolIndex];
                    remaining -= table[i].size;
                    if (table[i].granule != (unsigned int)-1)
                    {
                        pool->SetSubPoolGranule(table[i].granule);
                    }
                    if (!pool->Initialize(table[i].id, table[i].name, p, table[i].size, table[i].alignShift, 0))
                    {
                        HeapUnlock(heap);
                        result = false;
                    }
                }
            }
            if (result)
            {
                g_memoryManager->currentPoolIndex++;
                ++i;
            }
        } while (result);

        if (result)
        {
            LPVOID big = 0;
            do
            {
                if (remaining <= 0x100000)
                {
                    break;
                }
                big = HeapAlloc(heap, 0, remaining);
                if (big == 0)
                {
                    remaining -= 0x100000;
                }
            } while (big == 0);
            HeapUnlock(heap);
            if (big == 0 || !g_memoryManager->poolSlots[0]->Initialize(0, L"Main Pool", big, remaining, 4, 0))
            {
                result = false;
            }
        }
    }
    else
    {
        result = false;
    }

    lock.Unlock();
    return result;
}

// FUNCTION: 0x004B9080
void __cdecl ECMemory::Free(void *p)
{
    if (p != 0)
    {
        if (g_memoryManager == 0)
        {
            if (!EnsureInitialized())
            {
                return;
            }
        }
        ECPrivate::Pool *pool = g_memoryManager->FindPoolContaining(p);
        if (pool != 0)
        {
            pool->Free(p);
        }
    }
}

// FUNCTION: 0x004B90C0
unsigned int __cdecl ECMemory::GetBlockSize(void *ptr)
{
    unsigned int size = 0;
    if (ptr == 0)
    {
        return 0;
    }
    if (g_memoryManager == 0)
    {
        return 0;
    }
    ECPrivate::Pool *pool = g_memoryManager->FindPoolContaining(ptr);
    if (pool != 0)
    {
        size = pool->GetRequestedSize(ptr);
    }
    return size;
}

// FUNCTION: 0x004B9140
bool __cdecl ECMemory::Statistics(int *a, int *b, int *c, int poolId)
{
    bool result = false;
    *a = 0;
    *b = 0;
    if (poolId == -1)
    {
        for (unsigned i = 0; i < 4; ++i)
        {
            if (g_memoryManager->poolSlots[i] != 0 && g_memoryManager->poolSlots[i]->arena != 0)
            {
                *b += g_memoryManager->poolSlots[i]->arenaSize;
                *a += g_memoryManager->poolSlots[i]->GetUsedBytes();
                result = true;
            }
        }
        return result;
    }
    if ((unsigned)poolId < 4)
    {
        if (g_memoryManager->poolSlots[poolId] != 0 && g_memoryManager->poolSlots[poolId]->arena != 0)
        {
            *b = g_memoryManager->poolSlots[poolId]->arenaSize;
            *a += g_memoryManager->poolSlots[poolId]->GetUsedBytes();
            if (c != 0)
            {
                *c = reinterpret_cast<int>(g_memoryManager->poolSlots[poolId]->name);
            }
            result = true;
        }
    }
    return result;
}

// FUNCTION: 0x004B9220
void __cdecl ECMemory::FreeSubPool(unsigned int id)
{
    if (id != 0xffffffff)
    {
        Multithreading::ScopedLock lock(&g_memoryManager->mutex, false);
        lock.Lock(-1);
        ECPrivate::Pool *pool = g_memoryManager->FindPoolById(static_cast<unsigned short>(id));
        if (pool != 0 && pool->arena != 0)
        {
            pool->DestroySubPool(id);
        }
    }
}

// FUNCTION: 0x004B9370
void *__cdecl ECMemory::Reallocate(void *ptr, unsigned int size)
{
    void *result = 0;
    if (g_memoryManager == 0)
    {
        if (!ECMemory::EnsureInitialized())
        {
            return 0;
        }
    }
    if (ECMemory::GetBlockSize(ptr) == size)
    {
        return ptr;
    }
    ECPrivate::Pool *pool = g_memoryManager->FindPoolContaining(ptr);
    if (pool != 0)
    {
        result = pool->Reallocate(ptr, size);
    }
    return result;
}

// FUNCTION: 0x00A28600
bool __cdecl ECMemory::AllocateSubPools(int a, int b, void *idA, void *idB, void *extra)
{
    *(int *)idA = -1;
    *(int *)idB = -1;
    return true;
}
