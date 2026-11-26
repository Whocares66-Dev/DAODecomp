// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR
#include "gfx/Text/GFxTextEditorKit.h"

// FUNCTION: 0x00998FE0
bool GFxTextEditorKit::CalcCursorRectInLineBuffer
(UPInt charIndexArg, GRectF* cursorRectArg, UInt* lineIndexArg, UInt* glyphIndexArg, bool avoidComposStrArg)
{
    GASSERT(cursorRectArg);
    pDocView->ForceReformat();
    UInt lineIndexVar = pDocView->GetLineIndexOfChar(charIndexArg);

    if (lineIndexVar != ~0u)
    {
        GFxTextLineBuffer::Line& lineVar = pDocView->LineBuffer[lineIndexVar];

        UPInt osInLineVar = charIndexArg - lineVar.GetTextPos();
        SInt xoffsetVar = 0;

        GFxTextLineBuffer::GlyphIterator gitVar = lineVar.Begin();
        UInt nGlyphVar = 0;

        for (; !gitVar.IsFinished(); ++gitVar)
        {
            const GFxTextLineBuffer::GlyphEntry& geVar = gitVar.GetGlyph();
            if (geVar.GetLength() != 0 || geVar.IsNewLineChar())
                break;
            xoffsetVar += geVar.GetAdvance();
            ++nGlyphVar;
        }
        for (UInt iVar = 0; iVar < osInLineVar && !gitVar.IsFinished(); ++gitVar)
        {
            const GFxTextLineBuffer::GlyphEntry& geVar = gitVar.GetGlyph();
            xoffsetVar += geVar.GetAdvance();

            if (!avoidComposStrArg || !geVar.IsComposStrGlyph())
                iVar += geVar.GetLength();
            ++nGlyphVar;
        }
        Float wVar = 0;
        if (!gitVar.IsFinished())
        {
            wVar = Float(gitVar.GetGlyph().GetAdvance());
        }
        cursorRectArg->Left = lineVar.GetOffsetX() + Float(xoffsetVar);
        cursorRectArg->Top = lineVar.GetOffsetY();
        cursorRectArg->Right = cursorRectArg->Left + wVar;
        cursorRectArg->Bottom = cursorRectArg->Top + lineVar.GetHeight();
        if (lineIndexArg)
            *lineIndexArg = lineIndexVar;
        if (glyphIndexArg)
            *glyphIndexArg = nGlyphVar;
        return true;
    }
    return false;
}
