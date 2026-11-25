// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR
#include "gfx/GFxStringHash.h"
// GFxStringHash<UInt>: inserts a key and value with their hash.
// FUNCTION: 0x0091B2F0 std::ghash_set::add
template void GFxStringHash<UInt>::container::add<GTL::ghash_node<GFxString, UInt, GFxString::NoCaseHashFunctor>::node_ref>(const GTL::ghash_node<GFxString, UInt, GFxString::NoCaseHashFunctor>::node_ref&, size_t);
