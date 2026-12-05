// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR
#include "gfx/GFxFontCacheManager.h"
#include <new>

// FUNCTION: 0x009729C0 std::ghash_set<GFxBatchPackageData::BatchInfo>::const_iterator::operator++
template void GTL::ghash<GFxBatchPackageData::BatchInfoKey, GFxBatchPackageData::BatchInfo,
                         GFxBatchPackageData::BatchInfoKey>::container::const_iterator::operator++();

// From src/ThirdParty_Scaleform/0x00973AA0_FUN_00973AA0.cpp

// FUNCTION: 0x00972A10 std::garray_base<GFxBatchPackageData::GlyphVerifier>::reserve
template void GTL::garray_base<GFxBatchPackageData::GlyphVerifier,
                               GTL::garray<GFxBatchPackageData::GlyphVerifier> >::reserve(size_t);

// FUNCTION: 0x00972C10 std::ghash_set<GFxBatchPackageData::BatchInfo>::clear
template void GFxBatchPackageData::BatchDescHash::container::clear();

// FUNCTION: 0x00973AA0 std::ghash_set::add
template void GTL::ghash<GFxBatchPackageData::BatchInfoKey, GFxBatchPackageData::BatchInfo,
                         GFxBatchPackageData::BatchInfoKey>::container::
    add<GTL::ghash_node<GFxBatchPackageData::BatchInfoKey, GFxBatchPackageData::BatchInfo,
                        GFxBatchPackageData::BatchInfoKey> >(
        const GTL::ghash_node<GFxBatchPackageData::BatchInfoKey, GFxBatchPackageData::BatchInfo,
                              GFxBatchPackageData::BatchInfoKey> &,
        size_t);

// FUNCTION: 0x00973F10 GFxBatchPackageData::RemoveAll
void (GFxBatchPackageData::*EmitRemoveAllBatchData())()
{
    return &GFxBatchPackageData::RemoveAll;
}

// FUNCTION: 0x00974AB0 GFxBatchPackageData::GFxBatchPackageData
#pragma inline_depth(0)
void ConstructBatchPackageData(void *storage)
{
    ::new (storage) GFxBatchPackageData;
}
#pragma inline_depth()
