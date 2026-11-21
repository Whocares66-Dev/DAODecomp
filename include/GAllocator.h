#pragma once
class GAllocator {
public:
    virtual ~GAllocator() {}
    virtual void* Alloc(unsigned size);
    virtual void Free(void* p);
    virtual void vf0C();
    virtual void vf10();
    virtual void* FUN_0041A9E0(unsigned size, unsigned alignment, unsigned offset);
    virtual void FUN_0041AA30(void* p);
    static void FUN_00AD52E0();
    GAllocator* DeletingDestructor(unsigned char flags);
};

