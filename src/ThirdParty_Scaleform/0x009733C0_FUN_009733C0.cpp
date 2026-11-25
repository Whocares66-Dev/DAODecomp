// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR
#include "gfx/GFxFontCacheManager.h"
// GFxBatchPackageData::BatchDescHash: resizes the table.
// FUNCTION: 0x009733C0 std::ghash_set::set_raw_capacity
template void GTL::ghash<GFxBatchPackageData::BatchInfoKey, GFxBatchPackageData::BatchInfo,
GFxBatchPackageData::BatchInfoKey>::container::set_raw_capacity(size_t);
