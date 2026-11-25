// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR
#include "gfx/GFxAction.h"
// GASStringHash<GASValue> (GASLocalFrame::Variables's type): inserts a node with its hash.
// The one-argument add is a function of its own.
template<> template<> void
GASStringHash<GASValue>::container::add<GTL::ghash_node<GASString, GASValue, GASStringHashFunctor> >(const
GTL::ghash_node<GASString, GASValue, GASStringHashFunctor>&);
// FUNCTION: 0x009374A0 std::ghash_set::add
template void GASStringHash<GASValue>::container::add<GTL::ghash_node<GASString, GASValue, GASStringHashFunctor>
>(const GTL::ghash_node<GASString, GASValue, GASStringHashFunctor>&, size_t);
