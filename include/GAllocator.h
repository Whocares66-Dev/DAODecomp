#pragma once
class GAllocator {
public:
    virtual ~GAllocator() {}
    virtual void* Alloc(unsigned size) = 0;
    virtual void Free(void* p) = 0;
    virtual void* realloc(void* memory, unsigned size) = 0;
    virtual void vf10();
    virtual void* AllocAligned(unsigned size, unsigned alignment, unsigned offset);
    virtual void FreeAligned(void* p);
    static void FUN_00AD52E0();
    GAllocator* DeletingDestructor(unsigned char flags);
};

