// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR
#include "gfx/GFxObject.h"
// GASObject::MemberHash (GASStringHash<GASMember>): finds a case-insensitive key in its chain.
// FUNCTION: 0x0099BA40 std::ghash_set::find_index_core
template ptrdiff_t GASObject::MemberHash::container::find_index_core<GASString::NoCaseKey>(const GASString::NoCaseKey&, size_t) const;
