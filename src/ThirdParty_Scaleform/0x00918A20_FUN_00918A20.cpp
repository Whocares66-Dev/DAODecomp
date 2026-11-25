// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR
#include "gfx/GFxStringHash.h"
// The hash's owner is not identified; the instantiation is the one whose layout and calls the exe shows.
// GFxStringHash<UInt>: finds a case-insensitive key in its chain.
// FUNCTION: 0x00918A20 std::ghash_set::find_index_core
template ptrdiff_t GFxStringHash<UInt>::container::find_index_core<GFxString::NoCaseKey>(const GFxString::NoCaseKey&, size_t) const;
