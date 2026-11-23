#pragma once

#include "../GDebugAllocator.h"

namespace GUI {
class ScaleformDebugMemoryAllocator : public GDebugAllocator {
public:
    virtual void Free(void* p, int a2, int a3, int a4, int a5);  // override slot 1, matched, 0x00510F40
    virtual void* Alloc(unsigned int size, int a2, int a3, int a4, int a5);  // override slot 2, matched, 0x00510F50
    virtual void* Realloc(void* p, unsigned int size, int a3, int a4, int a5, int a6);  // override slot 3, matched, 0x00510F60
    virtual void* AllocAligned(unsigned int size, unsigned int align, unsigned int extra, int a4, int a5, int a6, int a7);  // override slot 5, matched, 0x00510F80
};
}

