// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR
#include "gfx/GFxObject.h"
// GASObject::MemberHash (GASStringHash<GASMember>): looks a case-insensitive key up and copies its value (get_CaseInsensitive's call).
// FUNCTION: 0x0099C290 std::ghash::get_alt
template bool GTL::ghash_uncached<GASString, GASMember, GASStringHashFunctor>::base_class::get_alt<GASString::NoCaseKey>(const GASString::NoCaseKey&, GASMember*) const;
