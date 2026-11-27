// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR
#include "gfx/GFxFontManager.h"
#include "gfx/Text/GFxTextDocView.h"
#include "gfx/Text/GFxTextCore.h"

template<> void GFxTextDocView::FontCache::container::clear();

// From src/ThirdParty_Scaleform/0x00990800_FUN_00990800.cpp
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

// From src/ThirdParty_Scaleform/0x00993BF0_FUN_00993BF0.cpp
// FUNCTION: 0x00993BF0 std::ghash_set::set_raw_capacity
template void GFxTextDocView::FontCache::container::set_raw_capacity(size_t);
