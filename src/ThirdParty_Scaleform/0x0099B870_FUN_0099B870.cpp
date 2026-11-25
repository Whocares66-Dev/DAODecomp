// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR
#include "gfx/GFxObject.h"
// GASObject::MemberHash (GASStringHash<GASMember>): finds a key and value pair's key in its chain.
// FUNCTION: 0x0099B870 std::ghash_set::find_index_core
template ptrdiff_t GASObject::MemberHash::container::find_index_core<GTL::ghash_node<GASString, GASMember, GASStringHashFunctor>::node_ref>(const GTL::ghash_node<GASString, GASMember, GASStringHashFunctor>::node_ref&, size_t) const;
