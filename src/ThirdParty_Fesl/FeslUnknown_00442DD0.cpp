// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR-
#include <Fesl/FeslUnknown_00442DD0.h>

// Resets the buffer pointers to the inline storage.
// FUNCTION: 0x00442DD0
Fesl::FeslUnknown_00442DD0 *Fesl::FeslUnknown_00442DD0::Reset()
{
    void *empty = 0;
    Allocator initialAllocator;
    initialAllocator.FUN_0041CE70(empty);
    void **begin = inlineStorage;
    first = static_cast<void **>(empty);
    last = static_cast<void **>(empty);
    limit = static_cast<void **>(empty);
    Allocator *target = &allocator;
    initialAllocator.storage = begin;
    target->FUN_0041CE70(&initialAllocator);
    target->storage = initialAllocator.storage;
    last = begin;
    first = begin;
    limit = begin + 8;
    return this;
}
