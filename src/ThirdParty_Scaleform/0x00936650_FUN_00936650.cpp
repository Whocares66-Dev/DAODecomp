// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR
#include "gfx/GFxAction.h"
// GASStringHash<GASValue> (GASLocalFrame::Variables's type): resizes the table.
// FUNCTION: 0x00936650 std::ghash_set::set_raw_capacity
template void GASStringHash<GASValue>::container::set_raw_capacity(size_t);
