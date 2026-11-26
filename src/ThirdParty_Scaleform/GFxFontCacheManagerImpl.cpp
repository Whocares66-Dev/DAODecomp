// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR
#include "gfx/GFxFontCacheManager.h"

// From src/ThirdParty_Scaleform/0x00972640_FUN_00972640.cpp
// FUNCTION: 0x00972640
void GFxFontCacheManagerImpl::Init(const GFxFontCacheManager::TextureConfig& config)
{
    Cache.Init(config.TextureWidth,
               config.TextureHeight,
               config.MaxNumTextures,
               config.MaxSlotHeight,
               config.SlotPadding,
               config.TexUpdWidth,
               config.TexUpdHeight);
}

// From src/ThirdParty_Scaleform/0x00972670_FUN_00972670.cpp
// FUNCTION: 0x00972670 GFxFontCacheManagerImpl::snapFontSizeToRamp
UInt GFxFontCacheManagerImpl::snapFontSizeToRamp(UInt fontSize) const
{
    fontSize = fontSize + ((fontSize + 3) >> 2);
    fontSize = (fontSize <= 255) ? FontSizeRamp[FontSizeMap[fontSize] + 1] : 255;
    return fontSize;
}

void GFxFontCacheManagerImpl::UnlockAllGlyphs()
{
    static UInt (GFxFontCacheManagerImpl::* volatile p)(UInt) const =
        &GFxFontCacheManagerImpl::snapFontSizeToRamp;
    (void)p;
}
