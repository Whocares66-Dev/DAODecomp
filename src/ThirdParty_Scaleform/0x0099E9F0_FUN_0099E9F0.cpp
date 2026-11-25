// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR
#include "gfx/GFxFontManager.h"
// GFxFontManager::CreatedFonts (FontSet): removes a handle (GFxFontManager::RemoveFontHandle's call).
// FUNCTION: 0x0099E9F0 std::ghash_set::remove_alt
template void GTL::ghash_set<GFxFontManager::NodePtr, GFxFontManager::NodePtrHashOp>::remove_alt<GFxFontHandle*>(GFxFontHandle* const&);
