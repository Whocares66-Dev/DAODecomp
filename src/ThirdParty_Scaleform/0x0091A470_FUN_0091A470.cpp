// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR
#include "gfx/GFxStringHash.h"
// GFxStringHash<UInt>: inserts a node with its hash.
// FUNCTION: 0x0091A470 std::ghash_set::add
template void GFxStringHash<UInt>::container::add<GTL::ghash_node<GFxString, UInt, GFxString::NoCaseHashFunctor> >(const GTL::ghash_node<GFxString, UInt, GFxString::NoCaseHashFunctor>&, size_t);
