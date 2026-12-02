#pragma once
#include <EASTL/internal/fixed_pool.h>
#include "Fesl/FeslUnknown_0041CE70.h"

namespace Fesl
{

// Integer array passed in ECX by 0x0042FD90. The compiler-generated
// storage at 0x00430B70 uses three pointers before the inline elements.
class FeslUnknown_0042A320
{
  public:
    __forceinline FeslUnknown_0042A320() : allocator(inlineKeys)
    {
        last = inlineKeys;
        first = inlineKeys;
        end = inlineKeys + 32;
    }

    __forceinline ~FeslUnknown_0042A320()
    {
        if (first)
            allocator.deallocate(first, (end - first) * sizeof(int));
    }

    int *Begin() const
    {
        return first;
    }
    int *End() const
    {
        return last;
    }
    __forceinline void Append(const int &value)
    {
        if (last < end)
        {
            int *position = last++;
            if (position)
                *position = value;
        }
        else
            FUN_0042FD90(last, value);
    }

    int *FUN_0042A320(int count); // 0x0042A320

    void FUN_0042FD90(int *position, const int &value); // 0x0042FD90

  private:
    void FUN_004215A0(int *storage, int capacity); // 0x004215A0

    int *first;
    int *last;
    int *end;
    eastl::fixed_vector_allocator<sizeof(int), 32, sizeof(int), 0, true, FeslUnknown_0041CE70> allocator;
    int inlineKeys[32];
    FeslUnknown_0042A320(const FeslUnknown_0042A320 &);
    FeslUnknown_0042A320 &operator=(const FeslUnknown_0042A320 &);
};

} // namespace Fesl
