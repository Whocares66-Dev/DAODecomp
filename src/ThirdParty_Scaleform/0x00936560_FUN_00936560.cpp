// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR
#include "gfx/GTLTypes.h"
// The hash's owner is not identified; the instantiation is the one whose layout the exe shows (4-byte key and
// value, uncached entries, gfixed_size_hash). Finds a key and value pair's key in its chain.
// FUNCTION: 0x00936560 std::ghash_set::find_index_core
template ptrdiff_t GTL::ghash<UInt, UInt>::container::find_index_core<GTL::ghash_node<UInt, UInt,
GTL::gfixed_size_hash<UInt> >::node_ref>(const GTL::ghash_node<UInt, UInt, GTL::gfixed_size_hash<UInt> >::node_ref&,
size_t) const;
