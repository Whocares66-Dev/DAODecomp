// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR
#include "gfx/GTLTypes.h"
// A ghash_identity of UInt16 to UInt16: inserts a key and value with their hash.
// The one-argument add is a function of its own.
template<> template<> void GTL::ghash_identity<UInt16,
UInt16>::container::add<GTL::ghash_node<UInt16, UInt16, GTL::gidentity_hash<UInt16> > >(const GTL::ghash_node<UInt16,
UInt16, GTL::gidentity_hash<UInt16> >&);
// FUNCTION: 0x00961C40 std::ghash_set::add
template void GTL::ghash_identity<UInt16, UInt16>::container::add<GTL::ghash_node<UInt16, UInt16,
GTL::gidentity_hash<UInt16> >::node_ref>(const GTL::ghash_node<UInt16, UInt16, GTL::gidentity_hash<UInt16>
>::node_ref&, size_t);
