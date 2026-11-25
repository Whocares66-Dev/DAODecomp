// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR
#include "gfx/GFxAction.h"
// GASStringHash<SByte> (GASGlobalContext::StandardMemberMap's type): inserts a node with its hash.
// The exe calls check_expand out of line here (0x0097E300).
template<> void GASStringHash<SByte>::container::check_expand();
// FUNCTION: 0x0097DA00 std::ghash_set::add
template void GASStringHash<SByte>::container::add<GTL::ghash_node<GASString, SByte, GASStringHashFunctor> >(const GTL::ghash_node<GASString, SByte, GASStringHashFunctor>&, size_t);
