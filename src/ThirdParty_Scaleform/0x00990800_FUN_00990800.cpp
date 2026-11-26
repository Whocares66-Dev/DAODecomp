// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR
#include "gfx/GFxFontManager.h"

// Packs bold/italic/device flags and forwards to GFxFontManager::CreateFontHandle (0x009A00F0).
// FUNCTION: 0x00990800 GFxFontManager::CreateFontHandle
GFxFontHandle* GFxFontManager::CreateFontHandle(const char* fontNameArg, bool boldArg, bool italicArg,
                                                bool deviceArg, bool allowListOfFonts,
                                                FontSearchPathInfo* psearchInfo)
{
    UInt matchFontFlagsVar = ((boldArg) ? GFxFont::FF_Bold : 0) |
                             ((italicArg) ? GFxFont::FF_Italic : 0) |
                             ((deviceArg) ? GFxFont::FF_DeviceFont : 0);
    return CreateFontHandle(fontNameArg, matchFontFlagsVar, allowListOfFonts, psearchInfo);
}
