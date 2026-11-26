// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR
#include "gfx/GTLTypes.h"

typedef GTL::ghash_set_uncached<void*, GTL::gidentity_hash<void*> > HashSet8;
template<> template<> void GTL::ghash_identity<UInt16,
UInt16>::container::add<GTL::ghash_node<UInt16, UInt16, GTL::gidentity_hash<UInt16> > >(const GTL::ghash_node<UInt16,
UInt16, GTL::gidentity_hash<UInt16> >&);

// From src/ThirdParty_Scaleform/0x00961140_FUN_00961140.cpp
// FUNCTION: 0x00961140 std::ghash_set::begin
template HashSet8::const_iterator HashSet8::base_class::begin() const;

// From src/ThirdParty_Scaleform/0x009618A0_FUN_009618A0.cpp
// FUNCTION: 0x009618A0 std::ghash_set::add
template void GTL::ghash_identity<UInt16, UInt16>::container::add<GTL::ghash_node<UInt16, UInt16,
GTL::gidentity_hash<UInt16> > >(const GTL::ghash_node<UInt16, UInt16, GTL::gidentity_hash<UInt16> >&, size_t);

// From src/ThirdParty_Scaleform/0x00961C40_FUN_00961C40.cpp
// FUNCTION: 0x00961C40 std::ghash_set::add
template void GTL::ghash_identity<UInt16, UInt16>::container::add<GTL::ghash_node<UInt16, UInt16,
GTL::gidentity_hash<UInt16> >::node_ref>(const GTL::ghash_node<UInt16, UInt16, GTL::gidentity_hash<UInt16>
>::node_ref&, size_t);
