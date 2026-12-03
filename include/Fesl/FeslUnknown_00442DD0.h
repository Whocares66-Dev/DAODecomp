#pragma once

#include <stddef.h>

namespace Fesl
{

// Fixed buffer initialized by 0x00442DD0. Both embeddings in 0x00433970
// leave exactly 0x34 bytes for this member, before the two trailing dwords.
class FeslUnknown_00442DD0
{
  public:
    __forceinline ~FeslUnknown_00442DD0()
    {
        if (first)
        {
            allocator.Release(first, limit);
        }
    }
    FeslUnknown_00442DD0 *Reset();                     // 0x00442DD0
    void FUN_00440280(void **pos, void *const &value); // 0x00440280

    struct Allocator
    {
        Allocator *FUN_0041CE70(const void *source);    // 0x0041CE70
        void FUN_0041CEC0(void *memory, unsigned size); // 0x0041CEC0

        __forceinline void Release(void **first, void **const &limit)
        {
            if (first != storage)
            {
                FUN_0041CEC0(first, (limit - first) * sizeof(void *));
            }
        }

        unsigned int unk00;
        void **storage;
    };

    void **first;
    void **last;
    void **limit;
    Allocator allocator;
    void *inlineStorage[8];
};

typedef char FeslUnknown_00442DD0_storage_offset[offsetof(FeslUnknown_00442DD0, inlineStorage) == 0x14 ? 1 : -1];
typedef char FeslUnknown_00442DD0_size[sizeof(FeslUnknown_00442DD0) == 0x34 ? 1 : -1];

} // namespace Fesl
