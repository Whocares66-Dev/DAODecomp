// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR
#include "../../include/GFxFontCacheManager.h"
#include "gfx/GFxFontCacheManager.h"

// The game's GFxFontCacheManagerImpl is 0xA10 bytes, the SDK header's 0xA08: the allocation is the game's size.
static __forceinline GFxFontCacheManagerImpl* NewImpl()
{
    void* memory = GMemory::Alloc(0xA10);
    return memory ? ::new(memory) GFxFontCacheManagerImpl() : 0;
}

// From src/ThirdParty_Scaleform/0x009746B0_FUN_009746B0.cpp
// FUNCTION: 0x009746B0
GFxFontCacheManager::GFxFontCacheManager(bool enableDynamicCacheArg) : GFxState(GFxState::State_FontCacheManager),
    DynamicCacheEnabled(enableDynamicCacheArg),
    MaxRasterScale(1),
    MaxVectorCacheSize(512),
    FauxItalicAngle(0.28f),
    FauxBoldRatio(0.045f),
    unk48(1),
    pCache(NewImpl())
{
    SetTextureConfig(TextureConfig());
}

// From src/ThirdParty_Scaleform/0x009778A0_FUN_009778A0.cpp
// FUNCTION: 0x009778A0
GFxFontCacheManager::~GFxFontCacheManager() { delete pCache; }
