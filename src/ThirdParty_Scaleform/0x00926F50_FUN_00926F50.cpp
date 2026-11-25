// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR
#include "gfx/GRefCount.h"
#include "gfx/GFxStringHash.h"
// The hash's owner is not identified; the instantiation is the one whose layout and calls the exe shows.
// GFxStringHash of a GPtr: resizes the table.
// FUNCTION: 0x00926F50 std::ghash_set::set_raw_capacity
template void GFxStringHash<GPtr<GRefCountBaseImpl> >::container::set_raw_capacity(size_t);
