// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR /DWIN32 /DNDEBUG /D_WINDOWS
#include "gfx/GFxFontCacheManager.h"

// FUNCTION: 0x00973830 find_index_core
GFxShapeCharacterDef* GFxFontCacheManagerImpl::GetGlyphShape_NoLock(
    GFxFontResource* fontArg, UInt indexArg, UInt sizeArg,
    bool fauxBoldArg, bool fauxItalicArg, GFxLog* logArg)
{
    GUNUSED(logArg);
    UInt flagsVar = (fauxBoldArg ? GFxFont::FF_Bold : 0) |
        (fauxItalicArg ? GFxFont::FF_Italic : 0);
    VectorGlyphShape** shapePtrVar = VectorGlyphCache.get(VectorGlyphKey(fontArg, indexArg, sizeArg, flagsVar));
    return shapePtrVar ? (GFxShapeCharacterDef*)(*shapePtrVar)->pShape : 0;
}
