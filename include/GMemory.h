#pragma once
#include "GTypes.h"

class GAllocator;

// Process-wide memory entry points of the GFx code: every allocation goes through these.
class GMemory
{
public:
    static void __stdcall SetAllocator(GAllocator* allocator);
    static void* __stdcall Alloc(UPInt size);
    static void* __stdcall Realloc(void* block, UPInt newSize);
    static void __stdcall Free(void* block);
};
