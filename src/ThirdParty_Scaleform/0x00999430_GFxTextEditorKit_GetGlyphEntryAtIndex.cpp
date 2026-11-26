// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR
#include "gfx/Text/GFxTextEditorKit.h"

// FUNCTION: 0x00999430
const GFxTextLineBuffer::GlyphEntry* GFxTextEditorKit::GetGlyphEntryAtIndex(UPInt charIndexArg, UPInt* textPosArg)
{
    UInt lineIndexVar = pDocView->GetLineIndexOfChar(charIndexArg);
    if (lineIndexVar != ~0u)
    {
        GFxTextLineBuffer::Line* lineVar = pDocView->LineBuffer.GetLine(lineIndexVar);
        if (!lineVar)
            return NULL;
        UInt textPosVar = lineVar->GetTextPos();
        UPInt osInLineVar = charIndexArg - textPosVar;

        GFxTextLineBuffer::GlyphIterator gitVar = lineVar->Begin();
        const GFxTextLineBuffer::GlyphEntry* geVar = NULL;

        for (; !gitVar.IsFinished(); ++gitVar)
        {
            const GFxTextLineBuffer::GlyphEntry& gePtrVar = gitVar.GetGlyph();
            if (gePtrVar.GetLength() != 0 || gePtrVar.IsNewLineChar())
                break;
        }
        UInt revLenVar = 0;
        for (UInt iVar = 0; iVar <= osInLineVar; ++gitVar)
        {
            textPosVar += revLenVar;
            if (gitVar.IsFinished())
                break;
            geVar = &gitVar.GetGlyph();

            revLenVar = geVar->GetLength();
            iVar += revLenVar;
        }
        if (textPosArg)
            *textPosArg = textPosVar;
        return geVar;
    }
    return NULL;
}
