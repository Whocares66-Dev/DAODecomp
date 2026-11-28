#pragma once
#include "DefaultSet.h"

namespace Graphics
{
class MemoryFootprintTally
{
  public:
    void Add(unsigned int key, int bytes);
    int counts[5];
    DefaultSet<unsigned int> seen; // +0x14 (the set at +0x14, its default value pointer at +0x20)
    unsigned int flags;            // +0x24 own, 1 files
};
} // namespace Graphics
