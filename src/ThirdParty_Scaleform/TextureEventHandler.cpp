#include "GFxGlyphRasterCache/TextureEventHandler.h"

// FUNCTION: 0x009DCF50
bool GFxGlyphRasterCache::TextureEventHandler::Recreate(GRenderer *)
{
    return cache->RecreateTexture(textureId);
}

// FUNCTION: 0x009E0190
void GFxGlyphRasterCache::TextureEventHandler::OnChange(GRenderer *, EventType event)
{
    if (event == Event_DataLost)
        cache->CleanUpTexture(textureId, false);
    if (event == Event_RendererReleased)
        cache->CleanUpTexture(textureId, true);
}

GFxGlyphRasterCache::TextureEventHandler *CreateTextureEventHandler()
{
    return new GFxGlyphRasterCache::TextureEventHandler;
}
