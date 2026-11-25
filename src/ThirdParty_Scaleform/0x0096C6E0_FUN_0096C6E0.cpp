// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR
#include "gfx/GFxStringHash.h"
// GFxStringHash<UInt>: replaces a key's value or inserts the pair.
// FUNCTION: 0x0096C6E0 std::ghash_set::set
template void GFxStringHash<UInt>::container::set<GTL::ghash_node<GFxString, UInt,
GFxString::NoCaseHashFunctor>::node_ref>(const GTL::ghash_node<GFxString, UInt,
GFxString::NoCaseHashFunctor>::node_ref&);
