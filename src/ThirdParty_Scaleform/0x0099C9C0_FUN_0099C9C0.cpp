// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR
#include "gfx/GFxObject.h"
// GASObject::MemberHash (GASStringHash<GASMember>): replaces a key's value or inserts the pair.
// FUNCTION: 0x0099C9C0 std::ghash_set::set
template void GASObject::MemberHash::container::set<GTL::ghash_node<GASString, GASMember, GASStringHashFunctor>::node_ref>(const GTL::ghash_node<GASString, GASMember, GASStringHashFunctor>::node_ref&);
