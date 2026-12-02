// FLAGS: /O2 /Ob2 /Oy /GS /EHsc /Gy /GF /MT /GR-
#include <EASTL/internal/fixed_pool.h>
#include "Fesl/FeslUnknown_0041CE70.h"

// The container allocator's named constructor stores nothing; the pool constructors below inline it.
__forceinline Fesl::FeslUnknown_0041CE70::FeslUnknown_0041CE70(const char *name)
{
}

// Links the nodes of the (aligned) buffer into the free list; the last node ends it.
// FUNCTION: 0x00421070
void eastl::fixed_pool_base::init(void *pMemory, size_t memorySize, size_t nodeSize, size_t alignment, size_t)
{
    if (alignment < 1)
        alignment = 1;
    if (nodeSize < sizeof(Link))
        nodeSize = (alignment + sizeof(Link) - 1) & ~(alignment - 1);

    Link *pLink = reinterpret_cast<Link *>((reinterpret_cast<uintptr_t>(pMemory) + alignment - 1) & ~(alignment - 1));
    mpHead = pLink;
    Link *const pLinkEnd =
        reinterpret_cast<Link *>(static_cast<char *>(pMemory) + (memorySize / nodeSize - 1) * nodeSize);
    while (pLink < pLinkEnd)
    {
        pLink->mpNext = reinterpret_cast<Link *>(reinterpret_cast<char *>(pLink) + nodeSize);
        pLink = pLink->mpNext;
    }
    pLink->mpNext = NULL;
}

// The node pool of ServiceHubImpl's registration map (32 nodes of 0x1C bytes, overflowing to the FESL allocator).
typedef eastl::fixed_node_pool<0x1C, 32, 4, 0, true, Fesl::FeslUnknown_0041CE70> RegistrationPool;

// FUNCTION: 0x004258F0 eastl::fixed_node_pool<28,32,4,0,1,Fesl::FeslUnknown_0041CE70>::fixed_node_pool
template RegistrationPool::fixed_node_pool(void *pNodeBuffer);

// FUNCTION: 0x00421500 eastl::fixed_node_pool<28,32,4,0,1,Fesl::FeslUnknown_0041CE70>::fixed_node_pool
template RegistrationPool::fixed_node_pool(const RegistrationPool &x);
