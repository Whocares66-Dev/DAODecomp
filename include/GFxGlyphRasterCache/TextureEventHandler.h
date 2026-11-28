#pragma once
#include "gfx/GRenderer.h"

class GFxGlyphRasterCache
{
  public:
    GFxGlyphRasterCache();
    void CleanUpTexture(unsigned int textureId, bool release); // 0x009E0030
    bool RecreateTexture(unsigned int textureId);              // 0x009DC9D0

    class TextureEventHandler : public GTexture::ChangeHandler
    {
      public:
        virtual void OnChange(GRenderer *renderer, GTexture::ChangeHandler::EventType event); // 0x009E0190
        virtual bool Recreate(GRenderer *renderer);                                           // 0x009DCF50
        GFxGlyphRasterCache *cache;
        unsigned int textureId;
        int unk0C;
        int unk10;
    };
};
