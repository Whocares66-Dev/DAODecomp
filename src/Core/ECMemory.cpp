// The original translation unit of the object 0x004B8AE0..0x004B93D0 (tools/tu_map.py), functions in exe order
// (tools/tu_restore.py).

#include <stdlib.h>
#include <windows.h>
#include <new>
#include "ECMemory/ECMemory.h"
#include "ECMemory/Pools.h"
#include "ECPrivate/MemoryManager.h"
#include "Multithreading/ScopedLock.h"
#include "Stub.h"

extern ECPrivate::MemoryManager *g_memoryManager;

int g_ecMemoryInitialized = -1;

namespace ECMemory
{
extern bool s_poolFallbackEnabled;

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

#include <stdio.h>
#include <stdarg.h>
#include <wchar.h>

extern ECPrivate::MemoryManager *g_memoryManager;

namespace ECMemory
{
extern bool s_poolFallbackEnabled;

}

namespace
{
class PoolIdGuard
{
  public:
    explicit PoolIdGuard(unsigned int id) : poolId(id)
    {
        ECMemory::PushPoolId(id);
    }
    ~PoolIdGuard()
    {
        ECMemory::PopPoolId(poolId);
    }

  private:
    unsigned int poolId;
};

} // namespace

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

// FUNCTION: 0x004B8B90
ECPrivate::Pool *ECPrivate::MemoryManager::FindPoolContaining(void *ptr)
{
    unsigned int i = 0;
    do
    {
        if (poolSlots[i] != 0)
        {
            if (poolSlots[i]->ContainsAddress(ptr))
            {
                return poolSlots[i];
            }
        }
        i = i + 1;
    } while (i < 4);
    return 0;
}

// FUNCTION: 0x004B8BE0
void ECMemory::SetPoolFallback(bool enabled)
{
    Multithreading::ScopedLock lock(&g_memoryManager->mutex, false);
    lock.Lock(-1);
    s_poolFallbackEnabled = enabled;
}

namespace ECPrivate
{
// FUNCTION: 0x004B8C60
void LogPrintf(const wchar_t *fmt, ...)
{
    static FILE *s_file;
    wchar_t buf[2048];
    if (fmt != 0)
    {
        va_list args;
        va_start(args, fmt);
        size_t count = _vswprintf(buf, fmt, args);
        if (s_file != 0 && count > 0)
        {
            fwrite(buf, 2, count, s_file);
            fflush(s_file);
            return;
        }
        OutputDebugStringW(buf);
    }
}

} // namespace ECPrivate

// From src/Core/0x004B8D00_ECPrivate_MemoryManager_MemoryManager.cpp
// FUNCTION: 0x004B8D00
ECPrivate::MemoryManager::MemoryManager() : mutex(true, 0)
{
    currentPoolIndex = 0;
    g_ecMemoryInitialized = -1;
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
    g_ecMemoryInitialized = -1;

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

// FUNCTION: 0x004B9100
ECPrivate::Pool *ECPrivate::MemoryManager::FindPoolById(int id)
{
    unsigned int i = 0;
    while (poolSlots[i] == 0 || poolSlots[i]->id != id)
    {
        i = i + 1;
        if (i >= 4)
        {
            return 0;
        }
    }
    return poolSlots[i];
}

// From src/Core/0x004BA9D0_ECPrivate_Pool_Reallocate.cpp
#include <string.h>
#include "ECMemory/PoolScope.h"
#include "ECPrivate/Block.h"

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

__forceinline unsigned int AlignedPayloadAddress(ECPrivate::Block *block)
{
    __int64 mask = (1 << block->shift) - 1;
    return ((unsigned int)((char *)block + kBlockHeaderSize) + mask) & ~mask;
}

__forceinline void *PoolAlignAddress(void *p, unsigned int shift)
{
    __int64 mask = static_cast<int>((1 << shift) - 1);
    unsigned int address = reinterpret_cast<unsigned int>(p);
    unsigned int alignmentMask = static_cast<unsigned int>(mask);
    return reinterpret_cast<void *>((address + alignmentMask) & ~alignmentMask);
}

__forceinline unsigned int AlignedDataAddress(ECPrivate::Block *block)
{
    return (unsigned int)PoolAlignAddress((char *)block + kBlockHeaderSize, block->shift);
}

__forceinline unsigned int AvailableSize(ECPrivate::Block *block)
{
    unsigned int aligned = AlignedDataAddress(block);
    unsigned int end = (unsigned int)block + block->size - kBlockFooterSize;
    return end - aligned;
}

__forceinline bool CanGrowPool(ECPrivate::Pool *pool, ECPrivate::Block *block, unsigned int remaining)
{
    bool canMerge = true;
    while (remaining)
    {
        if (!canMerge || !(block = (ECPrivate::Block *)pool->GetNextBlock(block)))
        {
            break;
        }
        if (block->flags)
        {
            canMerge = false;
        }
        else
        {
            if (block->size > remaining)
            {
                return true;
            }
            remaining -= block->size;
        }
    }
    if (remaining)
    {
        return false;
    }
    return true;
}

__forceinline void GrowInPlacePool(ECPrivate::Pool *pool, ECPrivate::Block *block, unsigned int needed,
                                   unsigned int alignedSize)
{
    ECPrivate::Block *next = block;
    while (needed && (next = (ECPrivate::Block *)pool->GetNextBlock(next)) != 0)
    {
        unsigned int size = next->size;
        pool->RemoveFreeBlock(next);
        ((ECPrivate::Block *)pool)->TryMerge(block, next);

        if (size > needed)
        {
            unsigned int available = AvailableSize(block);
            unsigned int minSize = pool->granule;
            if (available >= minSize + alignedSize)
            {
                unsigned int aligned = AlignedDataAddress(block);
                unsigned int overhead = aligned - (unsigned int)block;
                unsigned int splitSize = overhead + alignedSize + kBlockFooterSize;
                if (minSize > splitSize)
                {
                    splitSize = minSize;
                }
                void *rest = pool->SplitBlock(block, splitSize);
                pool->AddFreeBlock(rest);
            }
            break;
        }
        needed -= size;
    }
}

} // namespace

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

// FUNCTION: 0x004B92C0
void *__cdecl ECMemory::Allocate(unsigned int size, int alignShift)
{
    void *result = 0;
    if (g_memoryManager == 0)
    {
        if (!ECMemory::EnsureInitialized())
        {
            return 0;
        }
    }
    if (size == 0)
    {
        return 0;
    }
    unsigned int id = ECMemory::GetCurrentPoolId() & 0xffff;
    ECPrivate::Pool *pool = g_memoryManager->FindPoolById(id);
    if (pool != 0)
    {
        result = pool->Allocate(size, 0x7fffffff, 0x7fffffff, alignShift);
        if (result == 0 && ECMemory::s_poolFallbackEnabled)
        {
            int fallbackPolicy = pool->allocationFallbackPolicy;
            if (fallbackPolicy == 1 || fallbackPolicy == 0)
            {
                pool = g_memoryManager->FindPoolById(0);
                result = pool->Allocate(size, 0x7fffffff, 0x7fffffff, alignShift);
            }
        }
    }
    return result;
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

// BlockPool's implicit destructor (a jump into ~Pool), emitted out of line for the memory manager's unwind.
// FUNCTION: 0x004B8AE0 ECPrivate::BlockPool::~BlockPool
