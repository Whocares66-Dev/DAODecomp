#pragma once

#include "../GAllocator.h"

namespace GUI
{
class ScaleformMemoryAllocator : public GAllocator
{
  public:
    virtual void *Alloc(unsigned int size);
    virtual void Free(void *block);
    virtual void *Realloc(void *memory,
                          unsigned int size); // slot 3: 0x008192C0, folded with
                                              // Physics::PhysicsAllocator::realloc
    virtual void *AllocAligned(unsigned int size, unsigned int align, unsigned int extra);
};
} // namespace GUI
