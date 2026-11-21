#pragma once
#include <windows.h>
#include <stddef.h>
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
class GStandardBlockAllocator : public GAllocator {
public:
    virtual ~GStandardBlockAllocator();
    virtual void* Alloc(unsigned int size);
    virtual void Free(void* block);
    virtual void* realloc(void* memory, unsigned int size);
    virtual void vf10();
    void* Allocate(unsigned int size);
    static void* __stdcall FUN_0041AA90(void* address, SIZE_T size);
    GStandardBlockAllocator();
    int unk4;
    int data[16];
};

