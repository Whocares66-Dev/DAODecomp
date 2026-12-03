// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR /DWIN32 /DNDEBUG /D_WINDOWS
#include "gfx/GFxFontCompactor.h"

// FUNCTION: 0x009DA110
void GFxFontCompactor::AssignGlyphCode(UInt glyphIndex, UInt code)
{
    if (glyphIndex < GlyphInfoTable.size())
    {
        GlyphInfoTable[glyphIndex].GlyphCode = (UInt16)code;
        if (GlyphCodes.get((UInt16)code) == 0)
            GlyphCodes.add((UInt16)code);
    }
}
