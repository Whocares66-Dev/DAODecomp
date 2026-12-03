#pragma once

#include <stddef.h>

namespace Fesl
{

// Fixed buffer initialized by 0x00442DD0. Both embeddings in 0x00433970
// leave exactly 0x34 bytes for this member, before the two trailing dwords.
class InlinePtrVector
{
  public:
    __forceinline ~InlinePtrVector()
    {
        if (first)
        {
            allocator.Release(first, limit);
        }
    }
    InlinePtrVector *Reset();                    // 0x00442DD0
    void Insert(void **pos, void *const &value); // 0x00440280

    struct Allocator
    {
        Allocator *Init(const void *source);    // 0x0041CE70
        void Free(void *memory, unsigned size); // 0x0041CEC0

        __forceinline void Release(void **first, void **const &limit)
        {
            if (first != storage)
            {
                Free(first, (limit - first) * sizeof(void *));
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

typedef char FeslUnknown_00442DD0_storage_offset[offsetof(InlinePtrVector, inlineStorage) == 0x14 ? 1 : -1];
typedef char FeslUnknown_00442DD0_size[sizeof(InlinePtrVector) == 0x34 ? 1 : -1];

} // namespace Fesl
