// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR-
#include "Fesl/FeslUnknown_00442DD0.h"

// Returns the allocator unchanged when it is copied.
// FUNCTION: 0x0041CE70
Fesl::InlinePtrVector::Allocator *Fesl::InlinePtrVector::Allocator::Init(const void *)
{
    return this;
}
