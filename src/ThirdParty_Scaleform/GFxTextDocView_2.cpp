// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR
#include "gfx/Text/GFxTextDocView.h"

// From src/ThirdParty_Scaleform/0x00993520_GFxTextDocView_GetCursorPosInLineByOffset.cpp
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

// From src/ThirdParty_Scaleform/0x009969D0_GFxTextDocView_IsUrlAtPoint.cpp
// FUNCTION: 0x009969D0
bool GFxTextDocView::IsUrlAtPoint(Float xArg, Float yArg, GRange* urlPosRangeArg)
{
    ForceReformat();
    xArg -= LineBuffer.Geom.VisibleRect.Left - ViewRect.Left;
    yArg -= LineBuffer.Geom.VisibleRect.Top - ViewRect.Top;
    GFxTextLineBuffer::Iterator itVar = LineBuffer.FindLineAtYOffset(yArg + LineBuffer.GetVScrollOffsetInTwips());
    bool rvVar = false;
    if (!itVar.IsFinished())
    {
        GFxTextLineBuffer::Line& lineVar = *itVar;

        Float lineOffXVar = lineVar.GetOffsetX();
        if (xArg >= lineOffXVar && xArg <= lineOffXVar + Float(lineVar.GetWidth()))
        {
            Float xoffInLineVar = xArg - lineOffXVar + LineBuffer.GetHScrollOffset();
            SInt xoffsetVar = 0;

            GFxTextLineBuffer::GlyphIterator gitVar = lineVar.Begin();
            UInt iVar = 0;
            for (; !gitVar.IsFinished(); ++gitVar)
            {
                const GFxTextLineBuffer::GlyphEntry& geVar = gitVar.GetGlyph();
                UInt advanceVar = geVar.GetAdvance();

                if (xoffsetVar + advanceVar > xoffInLineVar)
                {
                    rvVar = geVar.IsUrl();
                    break;
                }

                xoffsetVar += advanceVar;
                iVar += geVar.GetLength();
            }
            if (rvVar && urlPosRangeArg)
            {
                urlPosRangeArg->Index = 0;
                urlPosRangeArg->Length = 0;

                UPInt osInDocVar = iVar + lineVar.GetTextPos();
                UPInt indexInParaVar = 0;
                GFxStyledText::ParagraphsIterator araIterVar = pDocument->GetParagraphByIndex(osInDocVar, &indexInParaVar);
                if (!araIterVar.IsFinished())
                {
                    GFxTextParagraph* paraVar = *araIterVar;
                    GASSERT(paraVar);
                    GFxTextFormat formatAtThePointVar = paraVar->GetTextFormat(indexInParaVar, indexInParaVar + 1);
                    GASSERT(formatAtThePointVar.IsUrlSet());
                    GFxTextParagraph::FormatRunIterator itVar = paraVar->GetIterator();
                    for (; !itVar.IsFinished(); ++itVar)
                    {
                        UPInt indexInDocVar = (UPInt)itVar->Index + paraVar->GetStartIndex();
                        if (itVar->pFormat->IsUrlSet() && itVar->pFormat->GetUrl() == formatAtThePointVar.GetUrl())
                        {
                            if ((UPInt)urlPosRangeArg->Index + urlPosRangeArg->Length < indexInDocVar)
                            {
                                if (indexInDocVar > osInDocVar)
                                    break;
                                urlPosRangeArg->Index = indexInDocVar;
                                urlPosRangeArg->Length = itVar->Length;
                            }
                            else
                            {
                                urlPosRangeArg->Length += itVar->Length;
                            }
                        }
                        else
                        {
                            if (indexInDocVar > osInDocVar)
                                break;
                            urlPosRangeArg->Index = 0;
                            urlPosRangeArg->Length = 0;
                        }
                    }
                }
            }
        }
    }
    return rvVar;
}

// From src/ThirdParty_Scaleform/0x009970C0_GFxTextDocView_GetCharBoundaries.cpp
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
