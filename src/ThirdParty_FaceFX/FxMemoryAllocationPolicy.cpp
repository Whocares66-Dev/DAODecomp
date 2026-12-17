#include "OC3Ent/Face/FxMemoryAllocationPolicy.h"
#include "OC3Ent/Face/FxUnknown_00A084E0.h"
#include "OC3Ent/Face/FxObject.h"
#include <stdlib.h>
#include <new>

namespace OC3Ent
{
namespace Face
{

// The policy FxSDKStartup installs (copied in by 0x00A08650) and the small-object pools.
FxMemoryAllocationPolicy gAllocationPolicy;
FxUnknown_00A084E0 gMemoryPools[16];

static inline void AllocateBlock(FxUnknown_00A08540 *&block)
{
    block = new (gAllocationPolicy.userAllocate(sizeof(FxUnknown_00A08540))) FxUnknown_00A08540;
    block->next = 0;
}

static inline void InitializePool(FxUnknown_00A084E0 &pool, unsigned int stride, unsigned char count)
{
    pool.stride = stride;
    pool.count = count;
    AllocateBlock(pool.head);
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
            return AllocateFromBlock(p, pool.stride);
        last = p;
        p = p->next;
    }
    AllocateBlock(p);
    last->next = p;
    p->Initialize(pool.stride, pool.count);
    return AllocateFromBlock(p, pool.stride);
}

static inline void LinkFreeElements(unsigned char *entry, unsigned int stride, unsigned char count)
{
    for (unsigned char i = 0; i != count; ++i)
    {
        *entry = i + 1;
        entry += stride;
    }
}

// FUNCTION: 0x00A08470
FxMemoryAllocationPolicy::FxMemoryAllocationPolicy(unsigned int kind, unsigned char usePools, Allocate allocate,
                                                   AllocateDebug allocateDebug, Free free)
    : allocationType(kind), useMemoryPools(usePools), userAllocate(allocate), userAllocateDebug(allocateDebug),
      userFree(free)
{
}

// Empty: the exe folds it into 0x005BDCF0.
FxMemoryAllocationPolicy::~FxMemoryAllocationPolicy()
{
}

// FUNCTION: 0x00A084A0
void *__cdecl AllocateWithCRT(size_t size)
{
    return malloc(size);
}

// Folded with the Fesl malloc and free callbacks at 0x0041CDD0 and 0x0041CDE0.
// FaceFX passes a system name on allocation and an unsigned size on release.
void *__cdecl AllocateDebugWithCRT(size_t size, const char *)
{
    return malloc(size);
}

void __cdecl FreeWithCRT(void *p, size_t)
{
    free(p);
}

// FUNCTION: 0x00A084B0
void *__cdecl AllocateWithNew(size_t size)
{
    return ::operator new(size);
}

// FUNCTION: 0x00A084C0
void *__cdecl AllocateDebugWithNew(unsigned int size, const char *)
{
    return ::operator new(size);
}

// FUNCTION: 0x00A084D0
void FreeWithDelete(void *p, size_t)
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
        gAllocationPolicy.userFree(old, sizeof(*old));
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
void FxClearMemoryPools()
{
    if (gAllocationPolicy.useMemoryPools)
    {
        for (unsigned i = 0; i < _countof(gMemoryPools); ++i)
            gMemoryPools[i].Clear();
    }
}

static inline FxUnknown_00A08540 *FindBlock(const FxUnknown_00A084E0 &pool, const unsigned char *entry)
{
    unsigned span = pool.count * pool.stride;
    for (FxUnknown_00A08540 *node = pool.head; node; node = node->next)
        if (entry >= node->data && entry < node->data + span)
            return node;
    return 0;
}

// FUNCTION: 0x00A085C0
void __cdecl FxFree(void *p, unsigned size)
{
    if (!p)
        return;

    if (gAllocationPolicy.useMemoryPools)
    {
        for (unsigned i = 0; i < _countof(gMemoryPools); ++i)
        {
            if (gMemoryPools[i].stride < size)
                continue;

            const FxUnknown_00A084E0 &pool = gMemoryPools[i];
            unsigned char *entry = static_cast<unsigned char *>(p);
            unsigned stride = pool.stride;
            // A pooled allocation must belong to one block of this size class.
            FxUnknown_00A08540 *node = FindBlock(pool, entry);
            *entry = node->first;
            unsigned index = (entry - node->data) / stride;
            ++node->freeCount;
            node->first = index;
            return;
        }
    }
    gAllocationPolicy.userFree(p, size);
}

// Installs the allocation callbacks and initializes the small-object pools when enabled.
// FUNCTION: 0x00A08650
void FxSetMemoryAllocationPolicy(const FxMemoryAllocationPolicy *policy)
{
    gAllocationPolicy = *policy;
    switch (gAllocationPolicy.allocationType)
    {
    case 0:
        gAllocationPolicy.userAllocate = AllocateWithNew;
        gAllocationPolicy.userAllocateDebug = AllocateDebugWithNew;
        gAllocationPolicy.userFree = FreeWithDelete;
        break;
    case 1:
        gAllocationPolicy.userAllocate = AllocateWithCRT;
        gAllocationPolicy.userAllocateDebug = AllocateDebugWithCRT;
        gAllocationPolicy.userFree = FreeWithCRT;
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
        for (unsigned int i = 0; i < _countof(gMemoryPools); ++i)
        {
            if (gMemoryPools[i].stride >= size)
                return AllocateFromPool(gMemoryPools[i]);
        }
    }
    return gAllocationPolicy.userAllocate(size);
}

} // namespace Face
} // namespace OC3Ent

// FUNCTION: 0x00AD4670 OC3Ent::Face::`dynamic initializer for 'gAllocationPolicy''
// FUNCTION: 0x00AD9290 OC3Ent::Face::`dynamic atexit destructor for 'gAllocationPolicy''

// FUNCTION: 0x00AD4680 OC3Ent::Face::`dynamic initializer for 'gMemoryPools''
// FUNCTION: 0x00AD92A0 OC3Ent::Face::`dynamic atexit destructor for 'gMemoryPools''
