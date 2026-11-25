// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR
#include "gfx/GFxStringHash.h"
// GFxStringHash<UInt>: looks a key up ignoring case.
// FUNCTION: 0x00919FA0 GFxStringHash::get_CaseInsensitive
template bool GFxStringHash<UInt>::get_CaseInsensitive(const GFxString&, UInt*) const;
