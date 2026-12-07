#include "OC3Ent/Face/FxMemoryAllocationPolicy.h"
#include "OC3Ent/Face/FxUnknown_00A084E0.h"
#include "OC3Ent/Face/FxObject.h"
#include <stdlib.h>
#include <new>
#include "dao_vc8_intrin.h"
#include "OC3Ent/Face/FxMemoryAllocationPolicyFunctions.h"

void *__cdecl FUN_0041CDD0(unsigned int size, const char *, int);
void __cdecl FUN_0041CDE0(void *p, int);

namespace OC3Ent
{
namespace Face
{

// The policy FxSDKStartup installs (copied in by 0x00A08650) and the small-object pools.
FxMemoryAllocationPolicy gAllocationPolicy(0, 0, 0, 0, 0);
FxUnknown_00A084E0 gMemoryPools[16];

static inline void InitializePool(FxUnknown_00A084E0 &pool, unsigned int stride, unsigned char count)
{
    pool.stride = stride;
    pool.count = count;
    pool.head = static_cast<FxUnknown_00A08540 *>(gAllocationPolicy.userAllocate(sizeof(FxUnknown_00A08540)));
    pool.head->next = 0;
    pool.head->Initialize(pool.stride, pool.count);
}

static inline void *AllocateFromBlock(FxUnknown_00A08540 *block, unsigned int stride)
{
    if (!block->freeCount)
        return 0;
    unsigned char *result = block->data + block->first * stride;
    block->first = *result;
    --block->freeCount;
    return result;
}

static __forceinline void *AllocateFromPool(FxUnknown_00A084E0 &pool)
{
    FxUnknown_00A08540 *p = pool.head;
    FxUnknown_00A08540 *last = 0;
    while (p)
    {
        if (p->freeCount)
        {
            return AllocateFromBlock(p, pool.stride);
        }
        last = p;
        p = p->next;
    }
    p = (FxUnknown_00A08540 *)gAllocationPolicy.userAllocate(16);
    p->next = 0;
    last->next = p;
    p->Initialize(pool.stride, pool.count);
    return AllocateFromBlock(p, pool.stride);
}

static inline void LinkFreeElements(unsigned char *entry, unsigned int stride, unsigned char count)
{
    unsigned char i = 0;
    if (count)
        do
        {
            ++i;
            *entry = i;
            entry += stride;
        } while (i != count);
}

// FUNCTION: 0x00A08470
FxMemoryAllocationPolicy::FxMemoryAllocationPolicy(unsigned int kind, unsigned char usePools, Allocate allocate,
                                                   Allocate allocateDebug, Free free)
    : allocationType(kind), useMemoryPools(usePools), userAllocate(allocate), userAllocateDebug(allocateDebug),
      userFree(free)
{
}

// Empty: the exe folds it into 0x005BDCF0.
FxMemoryAllocationPolicy::~FxMemoryAllocationPolicy()
{
}

// FUNCTION: 0x00A084A0
void *__cdecl FUN_00A084A0(size_t size)
{
    return malloc(size);
}

// FUNCTION: 0x00A084B0
void *__cdecl FUN_00A084B0(size_t size)
{
    return ::operator new(size);
}

// FUNCTION: 0x00A084C0
void *__cdecl FUN_00A084C0(unsigned int size)
{
    void *p = ::operator new(size);
    _ReadWriteBarrier();
    return p;
}

// FUNCTION: 0x00A084D0
void FUN_00A084D0(void *p, size_t)
{
    ::operator delete(p);
}

// FUNCTION: 0x00A084E0
FxUnknown_00A084E0::FxUnknown_00A084E0() : stride(0), count(0), head(0)
{
}

// FUNCTION: 0x00A084F0
void FxUnknown_00A084E0::Clear()
{
    FxUnknown_00A08540 *node = head;
    while (node)
    {
        gAllocationPolicy.userFree(node->data, node->size);
        node->data = 0;
        node->size = 0;
        node->first = 0;
        node->freeCount = 0;
        FxUnknown_00A08540 *old = node;
        node = node->next;
        gAllocationPolicy.userFree(old, 16);
    }
    head = 0;
    stride = 0;
    count = 0;
}

// FUNCTION: 0x00A08540
void FxUnknown_00A08540::Initialize(unsigned int stride, unsigned char count)
{
    size = count * stride;
    data = static_cast<unsigned char *>(gAllocationPolicy.userAllocate(size));
    first = 0;
    freeCount = count;
    LinkFreeElements(data, stride, count);
}

// FUNCTION: 0x00A08590
void FUN_00A08590()
{
    if (gAllocationPolicy.useMemoryPools)
    {
        FxUnknown_00A084E0 *pool = gMemoryPools;
        for (int i = 16; i != 0; --i)
        {
            pool->Clear();
            ++pool;
        }
    }
}

// FUNCTION: 0x00A085C0
void __cdecl FxFree(void *p, unsigned size)
{
    if (p)
    {
        if (gAllocationPolicy.useMemoryPools)
        {
            unsigned i;
            i = 0;
            do
            {
                if (gMemoryPools[i].stride >= size)
                    goto found;
                ++i;
            } while (i < 16);
            goto fallback;
        found: {
            FxUnknown_00A084E0 *pool = &gMemoryPools[i];
            unsigned unit = pool->stride;
            unsigned span = pool->count * unit;
            FxUnknown_00A08540 *node = pool->head;
            while (node)
            {
                if ((unsigned char *)p >= node->data && (unsigned char *)p < node->data + span)
                    goto foundnode;
                node = node->next;
            }
            node = 0;
        foundnode:
            *(unsigned char *)p = node->first;
            unsigned index = ((unsigned char *)p - node->data) / unit;
            ++node->freeCount;
            node->first = index;
            return;
        }
        }
    fallback:
        gAllocationPolicy.userFree(p, size);
    }
}

// FUNCTION: 0x00A08650
void FUN_00A08650(const FxMemoryAllocationPolicy *policy)
{
    if (policy != &gAllocationPolicy)
    {
        gAllocationPolicy.allocationType = policy->allocationType;
        gAllocationPolicy.useMemoryPools = policy->useMemoryPools;
        gAllocationPolicy.userAllocate = policy->userAllocate;
        gAllocationPolicy.userAllocateDebug = policy->userAllocateDebug;
        gAllocationPolicy.userFree = policy->userFree;
    }
    switch (gAllocationPolicy.allocationType)
    {
    case 0:
        gAllocationPolicy.userAllocate = FUN_00A084B0;
        gAllocationPolicy.userAllocateDebug = FUN_00A084C0;
        gAllocationPolicy.userFree = FUN_00A084D0;
        break;
    case 1:
        gAllocationPolicy.userAllocate = FUN_00A084A0;
        gAllocationPolicy.userAllocateDebug = reinterpret_cast<FxMemoryAllocationPolicy::Allocate>(&::FUN_0041CDD0);
        gAllocationPolicy.userFree = reinterpret_cast<FxMemoryAllocationPolicy::Free>(&::FUN_0041CDE0);
        break;
    }
    if (gAllocationPolicy.useMemoryPools)
    {
        InitializePool(gMemoryPools[0], 8, 255);
        InitializePool(gMemoryPools[1], 16, 255);
        InitializePool(gMemoryPools[2], 24, 170);
        InitializePool(gMemoryPools[3], 32, 128);
        InitializePool(gMemoryPools[4], 40, 102);
        InitializePool(gMemoryPools[5], 48, 85);
        InitializePool(gMemoryPools[6], 56, 73);
        InitializePool(gMemoryPools[7], 64, 64);
        InitializePool(gMemoryPools[8], 72, 56);
        InitializePool(gMemoryPools[9], 80, 51);
        InitializePool(gMemoryPools[10], 88, 46);
        InitializePool(gMemoryPools[11], 96, 42);
        InitializePool(gMemoryPools[12], 104, 39);
        InitializePool(gMemoryPools[13], 112, 36);
        InitializePool(gMemoryPools[14], 120, 34);
        InitializePool(gMemoryPools[15], 128, 32);
    }
}

// FUNCTION: 0x00A08AC0
void *__cdecl FxAlloc(unsigned int size)
{
    if (gAllocationPolicy.useMemoryPools)
    {
        for (unsigned int i = 0; i < 16; ++i)
        {
            if (gMemoryPools[i].stride >= size)
            {
                return AllocateFromPool(gMemoryPools[i]);
            }
        }
    }
    return gAllocationPolicy.userAllocate(size);
}

} // namespace Face
} // namespace OC3Ent
