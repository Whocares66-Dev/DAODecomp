// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR
#include "gfx/GFxAction.h"
// GASStringHash<SByte> (GASGlobalContext::StandardMemberMap's type): inserts a key and value with their hash.
// FUNCTION: 0x0097EB00 std::ghash_set::add
template void GASStringHash<SByte>::container::add<GTL::ghash_node<GASString, SByte, GASStringHashFunctor>::node_ref>(const GTL::ghash_node<GASString, SByte, GASStringHashFunctor>::node_ref&, size_t);
