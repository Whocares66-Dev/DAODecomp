// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR
#include "gfx/Text/GFxTextDocView.h"

// FUNCTION: 0x00993520
UPInt GFxTextDocView::GetCursorPosInLineByOffset(UInt lineIndexArg, Float relativeOffsetXArg)
{
    if (lineIndexArg >= LineBuffer.size())
        return GFC_MAX_UPINT;
    GFxTextLineBuffer::Line& lineVar = LineBuffer[lineIndexArg];

    {
        Float xoffInLineVar = relativeOffsetXArg - lineVar.GetOffsetX() + LineBuffer.GetHScrollOffset();
        SInt xoffsetVar = 0;

        GFxTextLineBuffer::GlyphIterator gitVar = lineVar.Begin();
        UInt iVar = 0;
        for (; !gitVar.IsFinished(); ++gitVar)
        {
            const GFxTextLineBuffer::GlyphEntry& geVar = gitVar.GetGlyph();
            UInt advanceVar = geVar.GetAdvance();

            if (xoffsetVar + advanceVar > xoffInLineVar)
            {
                if (xoffInLineVar - xoffsetVar > advanceVar / 2)
                {
                    iVar += geVar.GetLength();
                }
                break;
            }

            xoffsetVar += advanceVar;
            if (!geVar.IsNewLineChar())
                iVar += geVar.GetLength();
        }

        return lineVar.GetTextPos() + iVar;
    }
}
