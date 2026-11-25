// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR
#include "gfx/GFxFontCacheManager.h"
// A cached pointer set hashed by (p >> 6) ^ p (GFxFontCacheManagerImpl's font set type): inserts a key with its hash.
// FUNCTION: 0x00972D00 std::ghash_set::add
template void GTL::ghash_set<GFxFontResource*, GFxFontHashOp>::add<GFxFontResource*>(GFxFontResource* const&, size_t);
