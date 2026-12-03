#include "OC3Ent/Face/FxUnknown_00A084E0.h"
#include "OC3Ent/Face/FxObject.h"

namespace OC3Ent
{
namespace Face
{

// The policy FxSDKStartup installs (copied in by 0x00A08650) and the small-object pools.
FxMemoryAllocationPolicy gAllocationPolicy(0, 0, 0, 0, 0);
FxUnknown_00A084E0 gMemoryPools[16];

void *FUN_00A084A0(size_t size);
void *FUN_00A084B0(size_t size);
void *FUN_00A084C0(size_t size);
void FUN_00A084D0(void *p, size_t size);
void *FUN_0041CDD0(size_t size);
void FUN_0041CDE0(void *p, size_t size);

static __forceinline void InitializePool(FxUnknown_00A084E0 &pool, unsigned int stride, unsigned char count)
{
    pool.stride = stride;
    pool.count = count;
    pool.head = static_cast<FxUnknown_00A08540 *>(gAllocationPolicy.unk08(sizeof(FxUnknown_00A08540)));
    pool.head->next = 0;
    pool.head->Initialize(pool.stride, pool.count);
}

static __forceinline void *AllocateFromBlock(FxUnknown_00A08540 *block, unsigned int stride)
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
    p = (FxUnknown_00A08540 *)gAllocationPolicy.unk08(16);
    p->next = 0;
    last->next = p;
    p->Initialize(pool.stride, pool.count);
    return AllocateFromBlock(p, pool.stride);
}

static __forceinline void LinkFreeElements(unsigned char *entry, unsigned int stride, unsigned char count)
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
        gAllocationPolicy.unk10(node->data, node->size);
        node->data = 0;
        node->size = 0;
        node->first = 0;
        node->freeCount = 0;
        FxUnknown_00A08540 *old = node;
        node = node->next;
        gAllocationPolicy.unk10(old, 16);
    }
    head = 0;
    stride = 0;
    count = 0;
}

// FUNCTION: 0x00A08540
void FxUnknown_00A08540::Initialize(unsigned int stride, unsigned char count)
{
    size = count * stride;
    data = static_cast<unsigned char *>(gAllocationPolicy.unk08(size));
    first = 0;
    freeCount = count;
    LinkFreeElements(data, stride, count);
}

// FUNCTION: 0x00A08590
void FUN_00A08590()
{
    if (gAllocationPolicy.unk04)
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
        if (gAllocationPolicy.unk04)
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
        gAllocationPolicy.unk10(p, size);
    }
}

// FUNCTION: 0x00A08650
void FUN_00A08650(const FxMemoryAllocationPolicy *policy)
{
    if (policy != &gAllocationPolicy)
    {
        gAllocationPolicy.unk00 = policy->unk00;
        gAllocationPolicy.unk04 = policy->unk04;
        gAllocationPolicy.unk08 = policy->unk08;
        gAllocationPolicy.unk0C = policy->unk0C;
        gAllocationPolicy.unk10 = policy->unk10;
    }
    switch (gAllocationPolicy.unk00)
    {
    case 0:
        gAllocationPolicy.unk08 = FUN_00A084B0;
        gAllocationPolicy.unk0C = FUN_00A084C0;
        gAllocationPolicy.unk10 = FUN_00A084D0;
        break;
    case 1:
        gAllocationPolicy.unk08 = FUN_00A084A0;
        gAllocationPolicy.unk0C = FUN_0041CDD0;
        gAllocationPolicy.unk10 = FUN_0041CDE0;
        break;
    }
    if (gAllocationPolicy.unk04)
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
    if (gAllocationPolicy.unk04)
    {
        for (unsigned int i = 0; i < 16; ++i)
        {
            if (gMemoryPools[i].stride >= size)
            {
                return AllocateFromPool(gMemoryPools[i]);
            }
        }
    }
    return gAllocationPolicy.unk08(size);
}

} // namespace Face
} // namespace OC3Ent
