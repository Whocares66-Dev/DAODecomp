// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR
#include "gfx/GFxAction.h"
// GASStringHash<SByte> (GASGlobalContext::StandardMemberMap's type): resizes the table.
// The exe calls clear out of line here (0x009536D0, the code every GASStringHash of a 4-byte value shares).
template<> void GASStringHash<SByte>::container::clear();
// FUNCTION: 0x0097E1A0 std::ghash_set::set_raw_capacity
template void GASStringHash<SByte>::container::set_raw_capacity(size_t);
