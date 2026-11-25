// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR
#include "gfx/GFxFontCacheManager.h"
// GFxBatchPackageData::BatchDescHash: inserts a node with its hash.
// FUNCTION: 0x00973AA0 std::ghash_set::add
template void GTL::ghash<GFxBatchPackageData::BatchInfoKey, GFxBatchPackageData::BatchInfo,
GFxBatchPackageData::BatchInfoKey>::container::add<GTL::ghash_node<GFxBatchPackageData::BatchInfoKey,
GFxBatchPackageData::BatchInfo, GFxBatchPackageData::BatchInfoKey> >(const
GTL::ghash_node<GFxBatchPackageData::BatchInfoKey, GFxBatchPackageData::BatchInfo, GFxBatchPackageData::BatchInfoKey>&,
size_t);
