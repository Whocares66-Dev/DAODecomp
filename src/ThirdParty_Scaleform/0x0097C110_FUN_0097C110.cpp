// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR
#include "gfx/GFxAction.h"
// GASStringHash<SByte> (GASGlobalContext::StandardMemberMap's type): finds a case-insensitive key in its chain.
// FUNCTION: 0x0097C110 std::ghash_set::find_index_core
template ptrdiff_t GASStringHash<SByte>::container::find_index_core<GASString::NoCaseKey>(const GASString::NoCaseKey&,
size_t) const;
