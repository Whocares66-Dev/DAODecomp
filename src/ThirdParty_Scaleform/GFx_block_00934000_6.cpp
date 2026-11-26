// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR
#include "gfx/GFxAction.h"

template<> void GASStringHash<GASFunctionRef>::container::check_expand();
template<> template<> void
GASStringHash<GASValue>::container::add<GTL::ghash_node<GASString, GASValue, GASStringHashFunctor> >(const
GTL::ghash_node<GASString, GASValue, GASStringHashFunctor>&);

// From src/ThirdParty_Scaleform/0x00934F30_FUN_00934F30.cpp
// FUNCTION: 0x00934F30 std::ghash_set::add
template void GASStringHash<GASFunctionRef>::container::add<GTL::ghash_node<GASString, GASFunctionRef, GASStringHashFunctor> >(const GTL::ghash_node<GASString, GASFunctionRef, GASStringHashFunctor>&, size_t);

// From src/ThirdParty_Scaleform/0x009350E0_FUN_009350E0.cpp
// FUNCTION: 0x009350E0 std::ghash_set::find_index_core
template ptrdiff_t GASStringHash<GASFunctionRef>::container::find_index_core<GASString>(const GASString&, size_t) const;

// From src/ThirdParty_Scaleform/0x009374A0_FUN_009374A0.cpp
// FUNCTION: 0x009374A0 std::ghash_set::add
template void GASStringHash<GASValue>::container::add<GTL::ghash_node<GASString, GASValue, GASStringHashFunctor>
>(const GTL::ghash_node<GASString, GASValue, GASStringHashFunctor>&, size_t);
