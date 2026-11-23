#pragma once
#include "GRefCountBaseImpl.h"

__forceinline void* GRefCountAlloc(unsigned size, void* (__stdcall *allocate)(unsigned)) {
    GRefCountBaseImpl* memory = static_cast<GRefCountBaseImpl*>(allocate(size));
    if (memory) {
        memory->unk4 = 0x56471e89;
        memory->unk8 = 0x9fe1234a;
    }
    return memory;
}
