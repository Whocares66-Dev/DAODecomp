// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR
#include "gfx/GTLTypes.h"
// The hash's owner is not identified; the instantiation is the one whose layout the exe shows (4-byte key and
// value, uncached entries, gfixed_size_hash). Resizes the table.
// FUNCTION: 0x00935940 std::ghash_set::set_raw_capacity
template void GTL::ghash<UInt, UInt>::container::set_raw_capacity(size_t);
