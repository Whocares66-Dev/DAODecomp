// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR
#include "gfx/GFxFontCacheManager.h"

// Initializes the underlying glyph raster cache from the given texture configuration.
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
