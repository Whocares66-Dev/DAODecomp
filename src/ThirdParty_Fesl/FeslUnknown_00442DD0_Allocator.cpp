// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR-
#include <Fesl/FeslUnknown_00442DD0.h>

// Returns the allocator unchanged when it is copied.
// FUNCTION: 0x0041CE70
Fesl::FeslUnknown_00442DD0::Allocator *Fesl::FeslUnknown_00442DD0::Allocator::FUN_0041CE70(const void *)
{
    return this;
}
