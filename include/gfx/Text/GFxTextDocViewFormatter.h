#ifndef INC_GFXTEXTDOCVIEWFORMATTER_H
#define INC_GFXTEXTDOCVIEWFORMATTER_H

// The helpers of GFxTextDocView.cpp: the image substitution string comparator,
// and the line cursor and paragraph formatter that GFxTextDocView::Format uses
// (both are its friends).

#include "gfx/Text/GFxTextDocView.h"
#include "gfx/Text/GFxTextEditorKit.h"

struct GFxImageSubstCmp
{
    struct Comparable
    {
        const wchar_t *Str;
        UPInt MaxSize;

        Comparable(const wchar_t *pArg, UPInt szArg) : Str(pArg), MaxSize(szArg)
        {
        }
    };
    struct Comparator
    {
        bool Insertion;
        Comparator(bool insArg = false) : Insertion(insArg)
        {
        }

        int StrCompare(const wchar_t *dstArg, UPInt dstlenArg, const wchar_t *srcArg, UPInt srclenArg) const
        {
            if (dstlenArg)
            {
                int fVar, lVar;
                int slenVar = (int)srclenArg, dlenVar = (int)dstlenArg;
                do
                {
                    fVar = (int)(*(dstArg++));
                    lVar = (int)(*(srcArg++));
                } while (--dstlenArg && fVar && (fVar == lVar) && --srclenArg);

                if (fVar == lVar && srclenArg != 0 && (!Insertion || dstlenArg != 0))
                {
                    return dlenVar - slenVar;
                }
                return fVar - lVar;
            }
            else
                return 0 - (int)srclenArg;
        }
        int Compare(const GFxTextDocView::ImageSubstitutor::Element &p1Arg, const Comparable &p2Arg) const
        {
            return -StrCompare(p2Arg.Str, p2Arg.MaxSize, p1Arg.SubString, p1Arg.SubStringLen);
        }
    };
};

class GFxLineCursor
{
  public:
    GFxTextLineBuffer::GlyphEntry *pPrevGrec;
    GPtr<GFxFontHandle> pLastFont;
    UInt LastCharCode;

    UInt LastGlyphIndex;
    Float LastAdvance;
    SInt LastGlyphWidth;
    UInt32 LastColor;

#ifndef GFC_NO_IME_SUPPORT

    GPtr<GFxTextCompositionString> pComposStr;
#endif
    UPInt ComposStrPosition;
    UPInt ComposStrLength;
    UPInt ComposStrCurPos;

    GFxTextDocView *pDocView;
    const GFxTextParagraph *pParagraph;
    SInt LineWidth;
    SInt LineWidthWithoutTrailingSpaces;
    UInt LineLength;
    Float MaxFontAscent;
    Float MaxFontDescent;
    Float MaxFontLeading;
    GFxTextParagraph::CharactersIterator CharIter;
    GFxTextParagraph::CharacterInfo CharInfoHolder;
    SInt Indent;
    SInt LeftMargin;
    SInt RightMargin;
    GFxTextLineBuffer::GlyphInserter GlyphIns;
    UInt NumOfSpaces;
    UInt NumOfTrailingSpaces;
    Float FontScaleFactor;
    bool LastKerning;
    bool LineHasNewLine;

    UPInt NumChars;

    GFxLineCursor()
        : pPrevGrec(NULL), pLastFont(NULL), LastCharCode(0), LastGlyphIndex(0), LastAdvance(0), LastGlyphWidth(0),
          LastColor(0), ComposStrPosition(GFC_MAX_UPINT), ComposStrLength(0), ComposStrCurPos(0), pDocView(NULL),
          pParagraph(NULL), LineWidth(0), LineWidthWithoutTrailingSpaces(0), LineLength(0), MaxFontAscent(0),
          MaxFontDescent(0), MaxFontLeading(0), Indent(0), LeftMargin(0), RightMargin(0), NumOfSpaces(0),
          NumOfTrailingSpaces(0), FontScaleFactor(1.f), LastKerning(false), LineHasNewLine(false), NumChars(0)
    {
    }
    GFxLineCursor(GFxTextDocView *viewArg, const GFxTextParagraph *paraArg)
        : pPrevGrec(NULL), pLastFont(NULL), LastCharCode(0), LastGlyphIndex(0), LastAdvance(0), LastGlyphWidth(0),
          LastColor(0), ComposStrPosition(GFC_MAX_UPINT), ComposStrLength(0), ComposStrCurPos(0), pDocView(viewArg),
          pParagraph(paraArg), LineWidth(0), LineWidthWithoutTrailingSpaces(0), LineLength(0), MaxFontAscent(0),
          MaxFontDescent(0), MaxFontLeading(0), CharIter(paraArg->GetCharactersIterator(0)), Indent(0), LeftMargin(0),
          RightMargin(0), NumOfSpaces(0), NumOfTrailingSpaces(0), FontScaleFactor(1.f), LastKerning(false),
          LineHasNewLine(false), NumChars(0)
    {
    }

    bool IsFinished() const
    {
        return CharIter.IsFinished();
    }

    void operator++()
    {
        (*this) += 1;
    }
    void operator+=(UInt nArg)
    {
#ifndef GFC_NO_IME_SUPPORT
        if (pComposStr && pComposStr->GetLength() > 0)
        {
            UPInt newNVar = nArg;
            UPInt curTextPosVar = CharIter.GetCurTextIndex() + pParagraph->GetStartIndex();
            if (curTextPosVar <= pComposStr->GetPosition() && curTextPosVar + nArg >= pComposStr->GetPosition())
            {

                newNVar = GTL::gpmin(pComposStr->GetPosition() - curTextPosVar, (UPInt)nArg);

                if (ComposStrCurPos + (nArg - newNVar) > pComposStr->GetLength())
                {
                    newNVar += ComposStrCurPos + (nArg - newNVar) - pComposStr->GetLength();
                    ComposStrCurPos = pComposStr->GetLength();
                    NumChars += ComposStrCurPos;
                }
                else
                {
                    ComposStrCurPos += (nArg - newNVar);
                    NumChars += (nArg - newNVar);
                }
                nArg = (UInt)newNVar;
            }
        }
#endif
        if (nArg > 0)
        {
            CharIter += nArg;
            NumChars += nArg;
        }
    }
    bool IsInsideComposStr() const
    {
#ifndef GFC_NO_IME_SUPPORT
        if (pComposStr && pComposStr->GetLength() > 0)
        {
            UPInt curTextPosVar = CharIter->Index + pParagraph->GetStartIndex();
            if (curTextPosVar >= pComposStr->GetPosition())
            {
                if (ComposStrCurPos < pComposStr->GetLength())
                {
                    return true;
                }
            }
        }
#endif
        return false;
    }
    const GFxTextParagraph::CharacterInfo &operator*()
    {
        CharInfoHolder.Index = CharIter->Index;
#ifndef GFC_NO_IME_SUPPORT
        if (pComposStr && pComposStr->GetLength() > 0)
        {
            UPInt curTextPosVar = CharInfoHolder.Index + pParagraph->GetStartIndex();
            if (curTextPosVar >= pComposStr->GetPosition())
            {
                if (curTextPosVar == pComposStr->GetPosition() && ComposStrCurPos < pComposStr->GetLength())
                {
                    CharInfoHolder.Index = CharIter->Index + ComposStrCurPos;
                    CharInfoHolder.Character = pComposStr->GetText()[ComposStrCurPos];
                    CharInfoHolder.pFormat = *pComposStr->GetAllocator()->AllocateTextFormat(
                        CharIter->pFormat->Merge(*pComposStr->GetTextFormat(ComposStrCurPos)));
                    return CharInfoHolder;
                }
                else
                {
                    CharInfoHolder.Index = CharIter->Index + pComposStr->GetLength();
                }
            }
        }
#endif

        CharInfoHolder.pFormat = CharIter->pFormat;
        if (pDocView->IsPasswordMode() && CharIter->Character != '\0')
            CharInfoHolder.Character = '*';
        else
            CharInfoHolder.Character = CharIter->Character;

        return CharInfoHolder;
    }

    Float GetPrevGlyphAdvanceAdj(wchar_t cArg) const
    {
        if (pPrevGrec)
        {
            GASSERT(pLastFont);
            return pLastFont->GetFont()->GetKerningAdjustment(LastCharCode, cArg);
        }
        return 0;
    }
    void Reset()
    {
        pPrevGrec = NULL;
        MaxFontAscent = MaxFontDescent = MaxFontLeading = 0;
        LastAdvance = 0;
        LastKerning = LineHasNewLine = false;
        LineWidthWithoutTrailingSpaces = 0;
        LineLength = 0;
        NumOfSpaces = NumOfTrailingSpaces = 0;
        NumChars = 0;
        LastCharCode = 0;
    }

    void TrackFontParams(GFxFontResource *fontArg, Float scaleArg)
    {
        Float ascentVar = fontArg->GetAscent();
        Float descentVar = fontArg->GetDescent();

        if (ascentVar == 0)
            ascentVar = 960.f;
        if (descentVar == 0)
            descentVar = 1024.f - 960.f;
        MaxFontAscent = GTL::gmax(MaxFontAscent, ascentVar * scaleArg);
        MaxFontDescent = GTL::gmax(MaxFontDescent, descentVar * scaleArg);
        MaxFontLeading = GTL::gmax(MaxFontLeading, fontArg->GetLeading() * scaleArg);
    }
};

class GFxParagraphFormatter
{
    GFxTextDocView *pDocView;
    const GFxTextParagraph *pParagraph;
    const GFxTextParagraphFormat *pParaFormat;
    GFxTextLineBuffer::Line *pTempLine;
    GFxLineCursor LineCursor;
    GFxTextDocView::FontCache FontCache;
    GFxTextDocView::FindFontInfo FindFontInfo;
    GFxLineCursor StartPoint, HalfPoint, WordWrapPoint;
    Float TextRectWidth;

    UInt TabStopsNum, TabStopsIndex;
    UInt DeltaText;
    int Pass;
    bool HyphenationRequested;
    UInt RequestedWordWrapPos;
    bool HasLineFormatHandler;

    wchar_t TextBufForCustomFormat[256];
    wchar_t *pTextBufForCustomFormat;
    UPInt TextBufLen;

    GFxFontResource *pFont;
    GPtr<GFxFontHandle> pFontHandle;
    Float Scale;
    int GlyphIndex;
    Float GlyphAdvance;
    SInt LastAdvance;
    SInt GlyphWidth;
    SInt AdjLineWidth;
    SInt NewLineWidth;
    Float FontSize;
    bool isSpace;
    bool isNbsp;

  public:
    GFxTextLineBuffer::Iterator *pLinesIter;
    UByte TempLineBuff[1024];
    GFxTextLineBuffer::Line *pDynLine;
    Float NextOffsetY;

    Float ParaYOffset;
    GFxLog *pLog;

    SInt ParaWidth;
    SInt ParaHeight;
    UInt ParaLines;
    bool NeedRecenterLines;
    bool ForceVerticalCenterAutoSize;

    void FinalizeLine();
    void InitParagraph(const GFxTextParagraph &paragraph);
    void InitCustomWordWrapping();
    Float GetActualFontSize();
    bool CheckWordWrap();
    bool HandleCustomWordWrap();

  public:
    GFxParagraphFormatter(GFxTextDocView *, GFxLog *plog);
    ~GFxParagraphFormatter();
    void Format(const GFxTextParagraph &paragraph);
};

#endif
