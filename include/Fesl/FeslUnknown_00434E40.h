#pragma once
#include "Fesl/ContainerAllocator.h"

namespace Fesl
{

// The array created by 0x00435990 and 0x00436160 occupies 0x10 bytes.
// Both sites construct its allocator at +0x0C before reserving space.
class PtrVector
{
  public:
    void Reserve(unsigned count);                 // 0x00434E40
    void Insert(int *position, const int &value); // 0x00434ED0

    int *first;
    int *last;
    int *end;
    ContainerAllocator allocator;
};

typedef char FeslUnknown_00434E40_size[sizeof(PtrVector) == 0x10 ? 1 : -1];

} // namespace Fesl
