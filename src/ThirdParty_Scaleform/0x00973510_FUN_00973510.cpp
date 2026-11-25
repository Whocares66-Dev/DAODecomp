// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR
#include "gfx/GFxFontCacheManager.h"
// A cached pointer set hashed by (p >> 6) ^ p (GFxFontCacheManagerImpl's font set type): resizes the table.
// FUNCTION: 0x00973510 std::ghash_set::set_raw_capacity
template void GTL::ghash_set<GFxFontResource*, GFxFontHashOp>::set_raw_capacity(size_t);
