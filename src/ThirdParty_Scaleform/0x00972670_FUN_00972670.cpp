// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR
#include "gfx/GFxFontCacheManager.h"

// Snaps a requested font size to the nearest entry in FontSizeRamp via FontSizeMap.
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
