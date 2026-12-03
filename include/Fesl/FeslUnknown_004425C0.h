#pragma once

#include <Fesl/IntrusiveList.h>
#include <stddef.h>

namespace Fesl
{

class FeslUnknown_00422490;

// List at +0x04 in 0x004430B0. Its vftable at 0x00AE59E0 has one slot.
// The derived list is at +0x100 with the one-slot vftable 0x00AE59E4.
class FeslUnknown_004425C0
{
  public:
    __forceinline FeslUnknown_004425C0()
    {
        growth = 0;
        count = 0;
        head = 0;
        tail = 0;
        freeHead = 0;
        freeCount = 0;
    }
    // Scalar deleting destructor 0x00442A50.
    virtual __forceinline ~FeslUnknown_004425C0() throw()
    {
        Clear();
        pool.FUN_00425620();
    }

    void FUN_004425C0(void *value, bool release);      // 0x004425C0
    void Clear();                                      // 0x004428E0
    FeslUnknown_00422490 *CreateNodes(unsigned count); // 0x00442A80
    void *FUN_00442C20(int index, const void *value);  // 0x00442C20

    bool ownsValues;
    bool compareByValue;
    char reserved06[2];
    int count;
    int freeCount;
    int growth;
    FeslUnknown_00422490 *head;
    FeslUnknown_00422490 *tail;
    FeslUnknown_00422490 *freeHead;
    IntrusiveList pool;
};

typedef char FeslUnknown_004425C0_pool_offset[offsetof(FeslUnknown_004425C0, pool) == 0x20 ? 1 : -1];
typedef char FeslUnknown_004425C0_size[sizeof(FeslUnknown_004425C0) == 0x2c ? 1 : -1];

} // namespace Fesl
