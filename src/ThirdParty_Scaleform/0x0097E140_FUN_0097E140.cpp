// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR
#include "gfx/GFxAction.h"
// GASStringHash<SByte> (GASGlobalContext::StandardMemberMap's type): looks a key up ignoring case.
// FUNCTION: 0x0097E140 GASStringHash::get_CaseInsensitive
template bool GASStringHash<SByte>::get_CaseInsensitive(const GASString&, SByte*) const;
