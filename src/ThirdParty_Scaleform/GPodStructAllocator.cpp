// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR
#include "gfx/GFxFontCacheManager.h"

// FUNCTION: 0x00972AB0 GPodStructAllocator<GFxBatchPackage>::FreeAll
template void GPodStructAllocator<GFxBatchPackage>::FreeAll();

// FUNCTION: 0x00972AF0 GPodStructAllocator<GFxBatchPackage>::Allocate
template GFxBatchPackage *GPodStructAllocator<GFxBatchPackage>::Allocate();

// FUNCTION: 0x00972B60 GPodStructAllocator<GFxFontCacheManagerImpl::VectorGlyphShape>::FreeAll
template void GPodStructAllocator<GFxFontCacheManagerImpl::VectorGlyphShape>::FreeAll();

// FUNCTION: 0x00972BA0 GPodStructAllocator<GFxFontCacheManagerImpl::VectorGlyphShape>::Allocate
template GPodStructAllocator<GFxFontCacheManagerImpl::VectorGlyphShape>::ValueType *GPodStructAllocator<
    GFxFontCacheManagerImpl::VectorGlyphShape>::Allocate();
