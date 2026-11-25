// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR
#include "gfx/GFxASString.h"
// GASStringManager::StringSet (GASStringNodeHash): resizes the table.
// FUNCTION: 0x00980180 std::ghash_set::set_raw_capacity
template void GASStringNodeHash::base_class::set_raw_capacity(size_t);
