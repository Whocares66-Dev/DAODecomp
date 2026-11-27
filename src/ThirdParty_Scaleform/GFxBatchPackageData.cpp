// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR
#include "gfx/GFxFontCacheManager.h"

// FUNCTION: 0x009729C0 std::ghash_set<GFxBatchPackageData::BatchInfo>::const_iterator::operator++
template void GTL::ghash<GFxBatchPackageData::BatchInfoKey, GFxBatchPackageData::BatchInfo, GFxBatchPackageData::BatchInfoKey>::container::const_iterator::operator++();

// From src/ThirdParty_Scaleform/0x00973AA0_FUN_00973AA0.cpp
// FUNCTION: 0x00973AA0 std::ghash_set::add
template void GTL::ghash<GFxBatchPackageData::BatchInfoKey, GFxBatchPackageData::BatchInfo,
GFxBatchPackageData::BatchInfoKey>::container::add<GTL::ghash_node<GFxBatchPackageData::BatchInfoKey,
GFxBatchPackageData::BatchInfo, GFxBatchPackageData::BatchInfoKey> >(const
GTL::ghash_node<GFxBatchPackageData::BatchInfoKey, GFxBatchPackageData::BatchInfo, GFxBatchPackageData::BatchInfoKey>&,
size_t);
