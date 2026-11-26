// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR
#include "gfx/Text/GFxTextDocView.h"

// FUNCTION: 0x009970C0
bool GFxTextDocView::GetCharBoundaries(GRectF* pCharRectArg, UPInt indexOfCharArg)
{
    GASSERT(pCharRectArg);
    if (!pCharRectArg || indexOfCharArg >= pDocument->GetLength()) return false;
    ForceReformat();

    GFxTextLineBuffer::Iterator itVar = LineBuffer.FindLineByTextPos(indexOfCharArg);
    bool rvVar = false;
    if (!itVar.IsFinished())
    {
        GFxTextLineBuffer::Line& lineVar = *itVar;
        UPInt indexInLineVar = indexOfCharArg - lineVar.GetTextPos();
        GFxTextLineBuffer::GlyphIterator gitVar = lineVar.Begin();
        SInt advanceVar = 0;
        for (UInt iVar = 0; !gitVar.IsFinished(); ++gitVar, ++iVar)
        {
            const GFxTextLineBuffer::GlyphEntry& glyphVar = gitVar.GetGlyph();
            if (iVar == indexInLineVar)
            {
                if (glyphVar.IsNewLineChar())
                    break;
                rvVar = true;

                pCharRectArg->Clear();
                pCharRectArg->Right += Float(glyphVar.GetAdvance());
                pCharRectArg->Top = GFX_TEXT_GUTTER;
                pCharRectArg->Bottom = Float(lineVar.GetHeight());
                (*pCharRectArg) += GPointF(Float(advanceVar) + GFX_TEXT_GUTTER, lineVar.GetOffsetY());
                break;
            }
            advanceVar += glyphVar.GetAdvance();
        }
    }
    return rvVar;
}
