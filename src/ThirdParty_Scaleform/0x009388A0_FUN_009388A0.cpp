// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR
#include "gfx/GFxAction.h"
// GASStringHash<GASValue> (GASLocalFrame::Variables's type): inserts a key and value with their hash.
// FUNCTION: 0x009388A0 std::ghash_set::add
template void GASStringHash<GASValue>::container::add<GTL::ghash_node<GASString, GASValue,
GASStringHashFunctor>::node_ref>(const GTL::ghash_node<GASString, GASValue, GASStringHashFunctor>::node_ref&, size_t);
