#pragma once
class GDebugAllocator {
public:
    virtual ~GDebugAllocator() {}
    virtual void Free(void*, int, int, int, int);
    virtual void* Alloc(unsigned int, int, int, int, int);
    virtual void* Realloc(void*, unsigned int, int, int, int, int);
    virtual void FUN_0041B4E0(int, int, int, int, int);
    virtual void* AllocAligned(unsigned int, unsigned int, unsigned int, int, int, int, int);
    virtual void FUN_0041B2D0();
    virtual void vfunction8();
    static void FUN_00AD52D0();
    static void FUN_00AD5B90();
    static int vftable;
};

