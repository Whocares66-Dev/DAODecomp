// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR
#include "gfx/GTLTypes.h"
// A ghash_identity of UInt16 to UInt16: inserts a node with its hash.
// FUNCTION: 0x009618A0 std::ghash_set::add
template void GTL::ghash_identity<UInt16, UInt16>::container::add<GTL::ghash_node<UInt16, UInt16,
GTL::gidentity_hash<UInt16> > >(const GTL::ghash_node<UInt16, UInt16, GTL::gidentity_hash<UInt16> >&, size_t);
