// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR
#include "gfx/GFxStringHash.h"
// GFxStringHash<UInt>: resizes the table.
// FUNCTION: 0x00919500 std::ghash_set::set_raw_capacity
template void GFxStringHash<UInt>::container::set_raw_capacity(size_t);
