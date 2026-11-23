#pragma once

#include "../GAllocator.h"

namespace GUI {
class ScaleformMemoryAllocator : public GAllocator {
public:
    virtual void* Alloc(unsigned int size);
    virtual void Free(void* block);
    virtual void* realloc(void* memory, unsigned int size);
    virtual void* AllocAligned(unsigned int size, unsigned int align, unsigned int extra);
};
}
