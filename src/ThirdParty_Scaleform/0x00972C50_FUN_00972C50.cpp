// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR
#include "gfx/GFxFontCacheManager.h"
// A cached pointer set hashed by (p >> 6) ^ p (GFxFontCacheManagerImpl's font set type; the code serves every such
// set, GThread's included): removes a key.
// FUNCTION: 0x00972C50 std::ghash_set::remove_alt
template void GTL::ghash_set<GFxFontResource*, GFxFontHashOp>::remove_alt<GFxFontResource*>(GFxFontResource* const&);
