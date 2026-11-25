// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR
#include "gfx/GFxFontManager.h"
// GFxFontManager::CreatedFonts (FontSet): steps an iterator to the next occupied entry.
// FUNCTION: 0x0099E9A0 std::ghash_set::const_iterator::operator++
template void GTL::ghash_set<GFxFontManager::NodePtr, GFxFontManager::NodePtrHashOp>::const_iterator::operator++();
