// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR /DWIN32 /DNDEBUG /D_WINDOWS
#include "gfx/GUTF8Util.h"
#include "gfx/GRenderer.h"
#include "gfx/GFxDisplayContext.h"
#include "gfx/GFxFontCacheManager.h"
#include "gfx/GFxTextLineBuffer.h"
#include "gfx/GFxShapeCharacterDef.h"

// FUNCTION: 0x009B23F0
void GFxTextLineBuffer::Scale(Float scaleFactorArg)
{
    Iterator itVar = Begin();
    for (; !itVar.IsFinished(); ++itVar)
    {
        Line& lineVar = *itVar;
        GASSERT(lineVar.IsData32());

        Float newLeadingVar = Float(lineVar.GetLeading()) * scaleFactorArg;
        Float newWVar = Float(lineVar.GetWidth()) * scaleFactorArg;
        Float newHVar = Float(lineVar.GetHeight()) * scaleFactorArg;
        lineVar.SetLeading(SInt(newLeadingVar));
        lineVar.SetDimensions(SInt(newWVar), SInt(newHVar));
        lineVar.SetBaseLineOffset(lineVar.GetBaseLineOffset() * scaleFactorArg);
        lineVar.SetOffsetX(lineVar.GetOffsetX() * scaleFactorArg);
        lineVar.SetOffsetY(lineVar.GetOffsetY() * scaleFactorArg);

        GlyphIterator gitVar = lineVar.Begin();
        for (; !gitVar.IsFinished(); ++gitVar)
        {
            GlyphEntry& geVar = gitVar.GetGlyph();
            Float newAdvVar = Float(geVar.GetAdvance()) * scaleFactorArg;
            geVar.SetAdvance(SInt(newAdvVar));
            geVar.SetFontSize(geVar.GetFontSize() * scaleFactorArg);
        }
    }
    InvalidateCache();
}
