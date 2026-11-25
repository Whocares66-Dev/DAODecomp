// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR
#include "gfx/GFxObject.h"
// GASObject::MemberHash: empties and frees the table.
// FUNCTION: 0x00924F90 std::ghash_set::clear
template void GASObject::MemberHash::container::clear();
