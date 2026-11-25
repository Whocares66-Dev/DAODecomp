// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR
#include "gfx/GRefCount.h"
#include "gfx/GFxStringHash.h"
// The hash's owner is not identified; the instantiation is the one whose layout and calls the exe shows.
// GFxStringHash of a GPtr: empties and frees the table.
// FUNCTION: 0x00926310 std::ghash_set::clear
template void GFxStringHash<GPtr<GRefCountBaseImpl> >::container::clear();
