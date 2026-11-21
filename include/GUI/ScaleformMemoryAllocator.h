#pragma once

class GAllocator {
public:
    virtual ~GAllocator() {}
    virtual void* Alloc(unsigned int size) = 0;
    virtual void Free(void* block) = 0;
    virtual void* realloc(void* memory, unsigned int size);
    virtual void vf10();
    virtual void* AllocAligned(unsigned int size, unsigned int align, unsigned int extra);
    virtual void FreeAligned(void* block);
};

namespace GUI {
class ScaleformMemoryAllocator : public GAllocator {
public:
    virtual void* Alloc(unsigned int size);
    virtual void Free(void* block);
    virtual void* realloc(void* memory, unsigned int size);
    virtual void* AllocAligned(unsigned int size, unsigned int align, unsigned int extra);
};
}
