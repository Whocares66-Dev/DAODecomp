// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR
#include "gfx/GFxFontResource.h"
// GFxFontData::KerningPairs: resizes the table.
// FUNCTION: 0x009616A0 std::ghash_set::set_raw_capacity
template void GTL::ghash<GFxFontData::KerningPair, Float>::container::set_raw_capacity(size_t);
