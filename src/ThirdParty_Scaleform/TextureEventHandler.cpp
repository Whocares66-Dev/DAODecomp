#include "../../include/GFxGlyphRasterCache/TextureEventHandler.h"

// From src/ThirdParty_Scaleform/0x009E0190_FUN_009E0190.cpp
// FUNCTION: 0x009E0190
void GFxGlyphRasterCache::TextureEventHandler::vfunction2(int, int event)
{
    if (event == 1)
        ChangeHandler_data->FUN_009E0030(unk8, 0);
    if (event == 2)
        ChangeHandler_data->FUN_009E0030(unk8, 1);
}
GFxGlyphRasterCache::TextureEventHandler* CreateTextureEventHandler() { return new GFxGlyphRasterCache::TextureEventHandler; }
