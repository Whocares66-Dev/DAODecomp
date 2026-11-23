#pragma once
#include <windows.h>
#include <stddef.h>
#include "GAllocator.h"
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

