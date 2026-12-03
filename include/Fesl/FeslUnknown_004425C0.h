#pragma once

#include "Fesl/IntrusiveList.h"
#include <stddef.h>

namespace Fesl
{

class PoolNode;

// List at +0x04 in 0x004430B0. Its vftable at 0x00AE59E0 has one slot.
// The derived list is at +0x100 with the one-slot vftable 0x00AE59E4.
class PoolNodeList
{
  public:
    __forceinline PoolNodeList()
    {
        growth = 0;
        count = 0;
        head = 0;
        tail = 0;
        freeHead = 0;
        freeCount = 0;
    }
    // Scalar deleting destructor 0x00442A50.
    virtual __forceinline ~PoolNodeList() throw()
    {
        Clear();
        pool.ReleaseAll();
    }

    void Append(void *value, bool release);    // 0x004425C0
    void Clear();                              // 0x004428E0
    PoolNode *CreateNodes(unsigned count);     // 0x00442A80
    void *SetAt(int index, const void *value); // 0x00442C20

    bool ownsValues;
    bool compareByValue;
    char reserved06[2];
    int count;
    int freeCount;
    int growth;
    PoolNode *head;
    PoolNode *tail;
    PoolNode *freeHead;
    IntrusiveList pool;
};

typedef char FeslUnknown_004425C0_pool_offset[offsetof(PoolNodeList, pool) == 0x20 ? 1 : -1];
typedef char FeslUnknown_004425C0_size[sizeof(PoolNodeList) == 0x2c ? 1 : -1];

} // namespace Fesl
