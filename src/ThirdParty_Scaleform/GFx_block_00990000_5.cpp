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

// From src/ThirdParty_Scaleform/0x00991B20_FUN_00991B20.cpp
// FUNCTION: 0x00991B20 std::ghash_set::find_index_core
template ptrdiff_t GFxTextDocView::FontCache::container::find_index_core<const GFxTextFormat*>(const GFxTextFormat* const&, size_t) const;

// From src/ThirdParty_Scaleform/0x00991DE0_FUN_00991DE0.cpp
// FUNCTION: 0x00991DE0 std::ghash_set::find_index_core
template ptrdiff_t GFxTextDocView::FontCache::container::find_index_core<GTL::ghash_node<const GFxTextFormat*, GPtr<GFxFontHandle>, GTL::gidentity_hash<const GFxTextFormat*> >::node_ref>(const GTL::ghash_node<const GFxTextFormat*, GPtr<GFxFontHandle>, GTL::gidentity_hash<const GFxTextFormat*> >::node_ref&, size_t) const;

// From src/ThirdParty_Scaleform/0x00991E40_FUN_00991E40.cpp
// FUNCTION: 0x00991E40 GFxTextFormat::GetFontHandle
GFxFontHandle* (GFxTextFormat::*g_emit_GetFontHandle)() const = &GFxTextFormat::GetFontHandle;

// From src/ThirdParty_Scaleform/0x00993BF0_FUN_00993BF0.cpp
// FUNCTION: 0x00993BF0 std::ghash_set::set_raw_capacity
template void GFxTextDocView::FontCache::container::set_raw_capacity(size_t);
