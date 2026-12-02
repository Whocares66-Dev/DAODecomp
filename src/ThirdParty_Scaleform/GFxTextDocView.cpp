// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR /DWIN32 /DNDEBUG /D_WINDOWS
#include "gfx/Text/GFxTextDocView.h"

Float (GFxTextDocView::*EmitTextDocViewGetBlurX)() const = &GFxTextDocView::GetBlurX;
Float (GFxTextDocView::*EmitTextDocViewGetBlurY)() const = &GFxTextDocView::GetBlurY;
Float (GFxTextDocView::*EmitTextDocViewGetBlurStrength)() const = &GFxTextDocView::GetBlurStrength;
Float (GFxTextDocView::*EmitTextDocViewGetShadowBlurX)() const = &GFxTextDocView::GetShadowBlurX;
Float (GFxTextDocView::*EmitTextDocViewGetShadowBlurY)() const = &GFxTextDocView::GetShadowBlurY;
Float (GFxTextDocView::*EmitTextDocViewGetShadowStrength)() const = &GFxTextDocView::GetShadowStrength;
void (GFxTextDocView::*EmitTextDocViewSetKnockOut)(bool) = &GFxTextDocView::SetKnockOut;
void (GFxTextDocView::*EmitTextDocViewSetHideObject)(bool) = &GFxTextDocView::SetHideObject;
void (GFxTextDocView::*EmitTextDocViewSetShadowQuality)(UInt) = &GFxTextDocView::SetShadowQuality;
void (GFxTextDocView::*EmitTextDocViewSetShadowAngle)(Float) = &GFxTextDocView::SetShadowAngle;
Float (GFxTextDocView::*EmitTextDocViewGetShadowAngle)() const = &GFxTextDocView::GetShadowAngle;
void (GFxTextDocView::*EmitTextDocViewSetShadowDistance)(Float) = &GFxTextDocView::SetShadowDistance;
Float (GFxTextDocView::*EmitTextDocViewGetShadowDistance)() const = &GFxTextDocView::GetShadowDistance;
void (GFxTextDocView::*EmitTextDocViewSetShadowColor)(UInt) = &GFxTextDocView::SetShadowColor;
void (GFxTextDocView::*EmitTextDocViewSetBlurX)(Float) = &GFxTextDocView::SetBlurX;
void (GFxTextDocView::*EmitTextDocViewSetBlurY)(Float) = &GFxTextDocView::SetBlurY;
void (GFxTextDocView::*EmitTextDocViewSetBlurStrength)(Float) = &GFxTextDocView::SetBlurStrength;
void (GFxTextDocView::*EmitTextDocViewSetShadowBlurX)(Float) = &GFxTextDocView::SetShadowBlurX;
void (GFxTextDocView::*EmitTextDocViewSetShadowBlurY)(Float) = &GFxTextDocView::SetShadowBlurY;
void (GFxTextDocView::*EmitTextDocViewSetShadowStrength)(Float) = &GFxTextDocView::SetShadowStrength;
void (GFxTextDocView::*EmitTextDocViewSetShadowAlpha)(Float) = &GFxTextDocView::SetShadowAlpha;
#include "gfx/Text/GFxTextEditorKit.h"

#include "gfx/GFxFontManager.h"
template <> void GFxTextDocView::FontCache::container::clear();
template <>
void GTL::garray_base<
    GFxTextDocView::ImageSubstitutor::Element,
    GTL::garray<GFxTextDocView::ImageSubstitutor::Element> >::insert(UPInt,
                                                                     const GFxTextDocView::ImageSubstitutor::Element &);
template <>
template <>
void GFxTextDocView::FontCache::container::add<
    GTL::ghash_node<const GFxTextFormat *, GPtr<GFxFontHandle>, GTL::gidentity_hash<const GFxTextFormat *> > >(
    const GTL::ghash_node<const GFxTextFormat *, GPtr<GFxFontHandle>, GTL::gidentity_hash<const GFxTextFormat *> > &);
extern GFxFontHandle *__fastcall FUN_0099E950(GFxFontManager *);

#define GFX_BULLET_CHAR_CODE 0x25CF
#define GFX_BULLET_CHAR_ADVANCE 15
#define GFX_BULLET_PARA_INDENT 20
#define GFX_LINE_ALLOC_DELTA 100
#define GFX_TEXT_JUSTIFY_CORRECTION 30

#define GFX_MIN_LINE_HEIGHT_FOR_AUTOSIZE PixelsToTwips(6)

#ifdef GFC_BUILD_DEBUG

#endif

GFxTextDocView::GFxTextDocView(GFxFontManager *fontMgrArg, GFxLog *logArg)
    : pFontManager(fontMgrArg), pHighlight(NULL), pLog(logArg)
{
    GPtr<GFxTextAllocator> allocatorVar = *new GFxTextAllocator();
    pDocument = *new DocumentText(this, allocatorVar);
    FormatCounter = 1;
    BeginSelection = EndSelection = GFC_MAX_UPINT;
    SetAlignment(Align_Left);
    SetVAlignment(VAlign_None);
    SetTextAutoSize(TAS_None);
    Flags = RTFlags = 0;
    ViewRect.Clear();
    pImageSubstitutor = NULL;
    SetFontScaleFactor(1);
    MaxLength = 0;

    SetAutoFit();
    SetDefaultShadow();
    TextWidth = TextHeight = 0;
}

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

// FUNCTION: 0x00990A90
void GFxTextDocView::DocumentText::OnParagraphRemoving(const GFxTextParagraph &araArg)
{
    pDocument->OnDocumentParagraphRemoving(araArg);
}

// FUNCTION: 0x00990AA0
void GFxTextDocView::DocumentText::OnTextInserting(UPInt startPosArg, UPInt lengthArg, const wchar_t *textInsertingArg)
{
    GUNUSED3(startPosArg, lengthArg, textInsertingArg);
    pDocument->OnDocumentChanged(ViewNotify_TextChange);
}

void GFxTextDocView::DocumentText::OnTextInserting(UPInt startPosArg, UPInt lengthArg, const char *textInsertingArg)
{
    GUNUSED3(startPosArg, lengthArg, textInsertingArg);
    pDocument->OnDocumentChanged(ViewNotify_TextChange);
}

// FUNCTION: 0x00990AB0
void GFxTextDocView::DocumentText::OnTextRemoving(UPInt startPosArg, UPInt lengthArg)
{
    GUNUSED2(startPosArg, lengthArg);
    pDocument->OnDocumentChanged(ViewNotify_TextChange);
}

void GFxTextDocView::ParseHtml(const wchar_t *wStrArg, UPInt strLenArg, bool condenseWhiteArg,
                               GFxStyledText::HTMLImageTagInfoArray *imgInfoArrArg,
                               const GFxTextStyleManager *styleMgrArg)
{
    pDocument->Clear();
    if (strLenArg == GFC_MAX_UPINT)
        strLenArg = gfc_wcslen(wStrArg);
    pDocument->ParseHtml(wStrArg, strLenArg, imgInfoArrArg, IsMultiline(), condenseWhiteArg, styleMgrArg);
    OnDocumentChanged(ViewNotify_SignificantTextChange | ViewNotify_ScrollingParamsChange);
}

void GFxTextDocView::AppendText(const wchar_t *wStrArg, UPInt strLenArg)
{
    const GFxTextFormat *txtfmtVar;
    const GFxTextParagraphFormat *parafmtVar;
    UPInt lenVar = pDocument->GetLength();
    if (lenVar > 0 && pDocument->GetTextAndParagraphFormat(&txtfmtVar, &parafmtVar, lenVar - 1))
        pDocument->AppendString(wStrArg, strLenArg, GetNewLinePolicy(), txtfmtVar, parafmtVar);
    else
        pDocument->AppendString(wStrArg, strLenArg, GetNewLinePolicy());
    OnDocumentChanged(ViewNotify_TextChange | ViewNotify_ScrollingParamsChange);
}

void GFxTextDocView::AppendHtml(const wchar_t *wStrArg, UPInt strLenArg, bool condenseWhiteArg)
{
    if (strLenArg == GFC_MAX_UPINT)
        strLenArg = gfc_wcslen(wStrArg);

    pDocument->ParseHtml(wStrArg, strLenArg, NULL, IsMultiline(), condenseWhiteArg);
    OnDocumentChanged(ViewNotify_TextChange | ViewNotify_ScrollingParamsChange);
}

UPInt GFxTextDocView::InsertText(const wchar_t *strArg, UPInt startPosArg, UPInt strLenArg)
{
    return pDocument->InsertString(strArg, startPosArg, strLenArg);
}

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

void GFxParagraphFormatter::InitCustomWordWrapping()
{
    HasLineFormatHandler = (pDocView->pDocumentListener && pDocView->pDocumentListener->DoesHandleLineFormat());
    pTextBufForCustomFormat = NULL;

    if (HasLineFormatHandler)
    {

        UPInt reqBufSizeVar = pParagraph->GetLength() + LineCursor.ComposStrLength;
        wchar_t *bufVar;
        if (reqBufSizeVar < sizeof(TextBufForCustomFormat) / sizeof(TextBufForCustomFormat[0]))
            bufVar = TextBufForCustomFormat;
        else
            bufVar = pDocView->GetAllocator()->AllocText(reqBufSizeVar + 1);

        const wchar_t *araTextVar = pParagraph->GetText();
        if (LineCursor.ComposStrLength > 0)
        {
#ifndef GFC_NO_IME_SUPPORT
            memcpy(bufVar, araTextVar, LineCursor.ComposStrPosition * sizeof(wchar_t));
            araTextVar += LineCursor.ComposStrPosition;
            memcpy(bufVar + LineCursor.ComposStrPosition, LineCursor.pComposStr->GetText(),
                   LineCursor.ComposStrLength * sizeof(wchar_t));
            memcpy(bufVar + LineCursor.ComposStrPosition + LineCursor.ComposStrLength, araTextVar,
                   (pParagraph->GetLength() - LineCursor.ComposStrPosition) * sizeof(wchar_t));
#endif
        }
        else
        {
            memcpy(bufVar, araTextVar, reqBufSizeVar * sizeof(wchar_t));
        }
        bufVar[reqBufSizeVar] = 0;
        pTextBufForCustomFormat = bufVar;
        TextBufLen = reqBufSizeVar;
    }
}

Float GFxParagraphFormatter::GetActualFontSize()
{
    Float fontSizeVar = FindFontInfo.pCurrentFormat->GetFontSize();

    if (pDocView->HasFontScaleFactor())
        fontSizeVar *= pDocView->GetFontScaleFactor();
    return fontSizeVar;
}

bool GFxParagraphFormatter::CheckWordWrap()
{

    if ((Pass == 1 && (pDocView->IsWordWrap() && !isSpace &&
                       NewLineWidth + AdjLineWidth + LineCursor.Indent + LineCursor.LeftMargin >
                           TextRectWidth - LineCursor.RightMargin)) ||
        (Pass == 2 && LineCursor.NumChars == RequestedWordWrapPos))
    {
        if (HandleCustomWordWrap())
            return true;

        NewLineWidth = 0;

        UPInt newTextPosVar;
        bool wordWrapVar = false;

        if (!WordWrapPoint.IsFinished())
        {
            GFxTextLineBuffer::GlyphInserter insVar = WordWrapPoint.GlyphIns;
            LineCursor.GlyphIns.ResetTo(insVar);

            LineCursor = WordWrapPoint;
            isSpace = false;
            wordWrapVar = true;
            DeltaText = 0;
        }
        WordWrapPoint = GFxLineCursor();
        newTextPosVar = pParagraph->GetStartIndex() + (*LineCursor).Index;

        if (LineCursor.pPrevGrec)
        {
            LineCursor.pPrevGrec->SetWordWrapSeparator();
        }

        FinalizeLine();

        LineCursor.Reset();
        TabStopsIndex = 0;

        GASSERT(pTempLine);

        pTempLine->SetTextPos((UInt)newTextPosVar);

        if (wordWrapVar)
        {
            LineCursor.LineWidth = 0;
            return true;
        }
    }
    return false;
}

// FUNCTION: 0x00994BC0
void GFxParagraphFormatter::Format(const GFxTextParagraph &aragraphArg)
{
    InitParagraph(aragraphArg);

    if (pParaFormat->IsBullet())
    {

        GFxTextLineBuffer::GlyphEntry &grecVar = LineCursor.GlyphIns.GetGlyph();

        const GFxTextParagraph::CharacterInfo &chInfoVar = *LineCursor;
        FindFontInfo.pCurrentFormat = chInfoVar.pFormat;
        if (FindFontInfo.pCurrentFormat)
        {

            GPtr<GFxFontHandle> fontHandleVar = pDocView->FindFont(&FindFontInfo);
            GASSERT(fontHandleVar);

            int glyphIndexVar = fontHandleVar->GetFont()->GetGlyphIndex(GFX_BULLET_CHAR_CODE);
            grecVar.SetIndex(glyphIndexVar);
            grecVar.SetAdvance(PixelsToTwips(GFX_BULLET_CHAR_ADVANCE));
            Float fontSizeVar = GetActualFontSize() * 2 / 3;
            grecVar.SetFontSize(fontSizeVar);
            grecVar.SetLength(0);

            UInt32 colorVar = FindFontInfo.pCurrentFormat->GetColor32();
            LineCursor.GlyphIns.AddFont(fontHandleVar);
            LineCursor.GlyphIns.AddColor(colorVar);
            ++LineCursor.GlyphIns;

            LineCursor.pLastFont = fontHandleVar;
            LineCursor.LastColor = colorVar;
        }
        LineCursor.Indent = PixelsToTwips(GFX_BULLET_PARA_INDENT);
        LineCursor.LineWidth = PixelsToTwips(GFX_BULLET_CHAR_ADVANCE);
    }
    else
        LineCursor.Indent = PixelsToTwips(pParaFormat->GetIndent());
    LineCursor.LeftMargin = PixelsToTwips(pParaFormat->GetLeftMargin() + pParaFormat->GetBlockIndent());
    LineCursor.RightMargin = PixelsToTwips(pParaFormat->GetRightMargin());
    const UInt *const tabStopsVar = pParaFormat->GetTabStops(&TabStopsNum);

    GPtr<GFxTextImageDesc> imgDescVar;
    for (; !LineCursor.IsFinished(); LineCursor += DeltaText)
    {
        if (Pass == 1 && pDocView->IsWordWrap() && !imgDescVar)
        {
            if (LineCursor.LastCharCode == '-' || isSpace)
            {
                WordWrapPoint = LineCursor;
            }
        }

        if (Pass == 1 && HasLineFormatHandler)
        {
            Float wVar = TextRectWidth;
            if (LineCursor.LineWidth == 0 && !StartPoint.pDocView)
                StartPoint = LineCursor;
            if (LineCursor.LineWidth > wVar / 2)
            {
                if (!HalfPoint.pDocView)
                    HalfPoint = LineCursor;
            }
            GASSERT(!StartPoint.IsFinished() || StartPoint.NumChars == 0);
        }

        const GFxTextParagraph::CharacterInfo &chInfoVar = *LineCursor;
        DeltaText = 1;

        imgDescVar = NULL;
        if (pDocView->pImageSubstitutor)
        {
            UPInt remlenVar;
            const wchar_t *remainingStrVar = LineCursor.CharIter.GetRemainingTextPtr(&remlenVar);
            UPInt textLenVar;
            imgDescVar = pDocView->pImageSubstitutor->FindImageDesc(remainingStrVar, remlenVar, &textLenVar);
            if (imgDescVar)
            {
                DeltaText = (UInt)textLenVar;
            }
        }

        if (!imgDescVar)
        {
            GASSERT(chInfoVar.pFormat);
            if (chInfoVar.pFormat && chInfoVar.pFormat->IsImageDescSet() && chInfoVar.Character != 0)
            {
                imgDescVar = chInfoVar.pFormat->GetImageDesc();
            }
        }

        pFont = NULL;
        Scale = 1.f;
        FontSize = -1;
        if (!imgDescVar)
        {
            isNbsp = (chInfoVar.Character == GFX_NBSP_CHAR_CODE);
            isSpace = (chInfoVar.Character == 0 || (!isNbsp && gfc_iswspace(chInfoVar.Character) != 0));

            if (FindFontInfo.pCurrentFont && FindFontInfo.pCurrentFormat == chInfoVar.pFormat)
            {

                pFontHandle = FindFontInfo.pCurrentFont;
            }
            else
            {
                FindFontInfo.pCurrentFormat = chInfoVar.pFormat;

                pFontHandle = pDocView->FindFont(&FindFontInfo);
                GASSERT(pFontHandle);
                if (!pFontHandle)
                    continue;
            }
            pFont = pFontHandle->GetFont();
            FontSize = GetActualFontSize();
            Scale = PixelsToTwips(FontSize) / 1024.0f;
            if (chInfoVar.Character == pDocView->NewLineChar() || chInfoVar.Character == '\0')
            {

                GlyphIndex = pFont->GetGlyphIndex(' ');
#ifdef GFX_DEBUG_DISPLAY_INVISIBLE_CHARS
                if (chInfoVar.Character == '\0')
                    GlyphIndex = pFont->GetGlyphIndex(0xA4);
                else
                    GlyphIndex = pFont->GetGlyphIndex(0xB6);
#endif
                GlyphAdvance = pFont->GetAdvance(GlyphIndex) / 2 * Scale;
            }
            else
            {
                GlyphIndex = pFont->GetGlyphIndex((UInt16)chInfoVar.Character);
                if (GlyphIndex == -1)
                {

                    if (pLog && !(pDocView->RTFlags & GFxTextDocView::RTFlags_FontErrorDetected))
                    {

                        GFxFontManager::FontSearchPathInfo search(1);
                        const GFxTextFormat *format = FindFontInfo.pCurrentFormat;
                        GPtr<GFxFontHandle> font = *pDocView->GetFontManager()->CreateFontHandle(
                            format->GetFontList().ToCStr(), format->IsBold(), format->IsItalic(),
                            pDocView->DoesUseDeviceFont(), !format->IsSingleFontNameSet(), &search);
                        GFxString path =
                            pDocView->pDocumentListener ? pDocView->pDocumentListener->GetCharacterPath() : GFxString();
                        GFxString ranges = font->GetFont()->GetFont()->GetCharRanges();
                        UInt glyphCount = font->GetFont()->GetGlyphShapeCount();
                        pLog->LogError("Missing \"%s\" glyph '%c' (0x%x) in \"%s\".\n"
                                       "Font has %u glyphs, ranges %s.\nSearch log: \n%s",
                                       FindFontInfo.pCurrentFormat->GetFontList().ToCStr(),
                                       static_cast<char>(chInfoVar.Character), chInfoVar.Character, path.ToCStr(),
                                       glyphCount, ranges.ToCStr(), search.Info.ToCStr());
                        pDocView->RTFlags |= GFxTextDocView::RTFlags_FontErrorDetected;
                    }
                }

                GlyphAdvance = pFont->GetAdvance(GlyphIndex) * Scale;
            }

            if (LineCursor.pPrevGrec)
            {
                Float revGlyphAdvanceAdjVar = 0;
                if (LineCursor.LastKerning)
                    revGlyphAdvanceAdjVar = LineCursor.GetPrevGlyphAdvanceAdj(chInfoVar.Character) * Scale;

                LastAdvance = AlignTwipsToPixel(LineCursor.LastAdvance + revGlyphAdvanceAdjVar);
            }
            else
            {
                LastAdvance = AlignTwipsToPixel(LineCursor.LastAdvance);
            }
            GlyphWidth = AlignTwipsToPixel(GlyphAdvance);

            AdjLineWidth = (isSpace) ? 0 : GlyphWidth;
        }
        else
        {
            FindFontInfo.pCurrentFormat = chInfoVar.pFormat;
            GlyphWidth = AlignTwipsToPixel(imgDescVar->GetScreenWidth());
            GlyphAdvance = GlyphWidth + 40.f;
            LastAdvance = AlignTwipsToPixel(LineCursor.LastAdvance);
            AdjLineWidth = GlyphWidth;
            GlyphIndex = ~0u;
            isSpace = false;
            isNbsp = false;
        }

        NewLineWidth = LineCursor.LineWidth + LastAdvance;

        if (CheckWordWrap())
            continue;

        if (LineCursor.pPrevGrec)
        {
            LineCursor.pPrevGrec->SetAdvance(LastAdvance);
        }

        GFxTextLineBuffer::GlyphEntry &grecVar = LineCursor.GlyphIns.GetGlyph();
        grecVar.SetIndex(GlyphIndex);
        if (LineCursor.IsInsideComposStr())
            grecVar.SetComposStrGlyph();

        if (imgDescVar)
        {
            LineCursor.GlyphIns.AddImage(imgDescVar);
            grecVar.SetLength(DeltaText);
            LineCursor.LastKerning = false;

            GPointF pVar(0, 0);
            pVar = imgDescVar->Matrix.Transform(pVar);
            LineCursor.MaxFontAscent = GTL::gmax(LineCursor.MaxFontAscent, -pVar.y);
            LineCursor.MaxFontDescent = GTL::gmax(LineCursor.MaxFontDescent, imgDescVar->GetScreenHeight() - -pVar.y);

            LineCursor.NumOfTrailingSpaces = 0;
            LineCursor.LineWidthWithoutTrailingSpaces = NewLineWidth + AdjLineWidth;
            if (FindFontInfo.pCurrentFormat->IsUrlSet())
                grecVar.SetUrl();
            else
                grecVar.ClearUrl();
        }
        else
        {
            UInt32 colorVar = FindFontInfo.pCurrentFormat->GetColor32();

            GASSERT(FontSize >= 0);
            grecVar.SetFontSize(FontSize);

            if (pFontHandle != LineCursor.pLastFont)
                LineCursor.GlyphIns.AddFont(pFontHandle);
            if (colorVar != LineCursor.LastColor)
                LineCursor.GlyphIns.AddColor(colorVar);

            if (chInfoVar.Character == pDocView->NewLineChar() || chInfoVar.Character == '\0')
            {

                if (chInfoVar.Character == '\0')
                    grecVar.SetLength(0);
                else
                    grecVar.SetLength(1);
                grecVar.SetInvisibleChar();
#ifdef GFX_DEBUG_DISPLAY_INVISIBLE_CHARS
                grecVar.ClearInvisibleChar();
#endif
                grecVar.SetNewLineChar();
                GlyphWidth = 0;
                LineCursor.LineHasNewLine = true;

                if (chInfoVar.Index == 0)
                    LineCursor.TrackFontParams(pFont, Scale);
            }
            else
            {
                if (isSpace || isNbsp)
                {
                    grecVar.SetInvisibleChar();
                    ++LineCursor.NumOfSpaces;
                    if (isSpace)
                        ++LineCursor.NumOfTrailingSpaces;
                    else
                    {
                        LineCursor.LineWidthWithoutTrailingSpaces = NewLineWidth + AdjLineWidth;
                        LineCursor.NumOfTrailingSpaces = 0;
                    }
                }
                else
                {
                    LineCursor.LineWidthWithoutTrailingSpaces = NewLineWidth + AdjLineWidth;
                    LineCursor.NumOfTrailingSpaces = 0;
                }
                grecVar.SetLength(1);

                LineCursor.TrackFontParams(pFont, Scale);
            }
            if (FindFontInfo.pCurrentFormat->IsUnderline())
                grecVar.SetUnderline();
            else
                grecVar.ClearUnderline();
            if (FindFontInfo.pCurrentFormat->IsUrlSet())
                grecVar.SetUrl();
            else
                grecVar.ClearUrl();

            LineCursor.pLastFont = pFontHandle;
            LineCursor.LastColor = colorVar;
            LineCursor.LastKerning = FindFontInfo.pCurrentFormat->IsKerning();
        }

        if (TabStopsIndex < TabStopsNum && chInfoVar.Character == '\t')
        {
            SInt nextTabStopPosVar = (SInt)PixelsToTwips(tabStopsVar[TabStopsIndex]);
            if (nextTabStopPosVar > NewLineWidth)
            {
                GlyphAdvance = Float(nextTabStopPosVar - NewLineWidth);
            }
            ++TabStopsIndex;
        }

        LineCursor.LineLength += grecVar.GetLength();

        LineCursor.pPrevGrec = &grecVar;
        LineCursor.LastCharCode = chInfoVar.Character;
        LineCursor.LineWidth = NewLineWidth;

        LineCursor.LastGlyphIndex = GlyphIndex;
        LineCursor.LastAdvance = GlyphAdvance;
        if (FindFontInfo.pCurrentFormat->IsLetterSpacingSet())
            LineCursor.LastAdvance += PixelsToTwips(FindFontInfo.pCurrentFormat->GetLetterSpacing());
        LineCursor.LastGlyphWidth = GlyphWidth;

        ++LineCursor.GlyphIns;
    }

    if (pTempLine)
    {

        FinalizeLine();
    }
    if (pTextBufForCustomFormat && pTextBufForCustomFormat != TextBufForCustomFormat)
        pDocView->GetAllocator()->FreeText(pTextBufForCustomFormat);
}

bool GFxTextDocView::SetHScrollOffset(UInt hscrollArg)
{
    bool rvVar = false;
    if (hscrollArg <= GetMaxHScroll() || hscrollArg < GetHScrollOffsetValue())
    {
        if (LineBuffer.GetHScrollOffset() != hscrollArg)
        {
            LineBuffer.SetHScrollOffset(hscrollArg);
            if (GetDocumentListener())
            {
                GetDocumentListener()->View_OnHScroll(*this, hscrollArg);
            }
            rvVar = true;
        }
    }
    return rvVar;
}

bool GFxTextDocView::SetVScrollOffset(UInt vscrollArg)
{
    bool rvVar = false;
    if (vscrollArg <= GetMaxVScroll())
    {
        if (LineBuffer.GetFirstVisibleLineIndex() != vscrollArg)
        {
            LineBuffer.SetFirstVisibleLine(vscrollArg);
            if (GetDocumentListener())
            {
                GetDocumentListener()->View_OnVScroll(*this, vscrollArg);
            }
            rvVar = true;
        }
    }
    return rvVar;
}

UInt GFxTextDocView::GetMaxHScrollValue() const
{
    if (IsWordWrap())
        return 0;
    SInt editorDeltaVar = (HasEditorKit() && !GetEditorKit()->IsReadOnly()) ? GFX_EDIT_HSCROLL_DELTA : 0;
    UInt vVar = UInt(GTL::gmax(0.f, ((TextWidth > 0) ? Float(TextWidth) : 0) - GetTextRect().Width() + editorDeltaVar));
    return vVar;
}

UInt GFxTextDocView::GetMaxVScrollValue() const
{
    return MaxVScroll.Value;
}

UPInt GFxTextDocView::GetCharIndexAtPoint(Float xArg, Float yArg)
{
    ForceReformat();
    xArg -= LineBuffer.Geom.VisibleRect.Left - ViewRect.Left;
    yArg -= LineBuffer.Geom.VisibleRect.Top - ViewRect.Top;
    GFxTextLineBuffer::Iterator itVar = LineBuffer.FindLineAtYOffset(yArg + LineBuffer.GetVScrollOffsetInTwips());
    if (!itVar.IsFinished())
    {
        GFxTextLineBuffer::Line &lineVar = *itVar;

        Float lineOffXVar = lineVar.GetOffsetX();
        if (xArg >= lineOffXVar && xArg <= lineOffXVar + Float(lineVar.GetWidth()))
        {
            Float xoffInLineVar = xArg - lineOffXVar;
            SInt xoffsetVar = 0;

            GFxTextLineBuffer::GlyphIterator gitVar = lineVar.Begin();
            UInt iVar = 0;
            for (; !gitVar.IsFinished(); ++gitVar)
            {
                const GFxTextLineBuffer::GlyphEntry &geVar = gitVar.GetGlyph();
                xoffsetVar += geVar.GetAdvance();

                if (xoffsetVar > xoffInLineVar)
                    break;

                iVar += geVar.GetLength();
            }

            return lineVar.GetTextPos() + iVar;
        }
    }
    return GFC_MAX_UPINT;
}

// FUNCTION: 0x009972C0
bool GFxTextDocView::GetExactCharBoundaries(GRectF *pCharRectArg, UPInt indexOfCharArg)
{
    GASSERT(pCharRectArg);
    UPInt lenVar = pDocument->GetLength();
    if (!pCharRectArg || indexOfCharArg > lenVar)
        return false;
    ForceReformat();

    GFxTextLineBuffer::Iterator itVar = LineBuffer.FindLineByTextPos(indexOfCharArg);
    bool rvVar = false;
    if (!itVar.IsFinished())
    {
        GFxTextLineBuffer::Line &lineVar = *itVar;
        UPInt indexInLineVar = indexOfCharArg - lineVar.GetTextPos();
        GFxTextLineBuffer::GlyphIterator gitVar = lineVar.Begin();
        SInt advanceVar = 0;
        for (UInt iVar = 0; !gitVar.IsFinished(); ++gitVar, ++iVar)
        {
            const GFxTextLineBuffer::GlyphEntry &glyphVar = gitVar.GetGlyph();
            if (iVar == indexInLineVar)
            {
                if (!glyphVar.IsFmtHasImage())
                {
                    rvVar = true;
                    GFxFontResource *fontVar = gitVar.GetFont();
                    Float scaleVar = PixelsToTwips(glyphVar.GetFontSize()) / 1024.0f;

                    fontVar->GetGlyphBounds(glyphVar.GetIndex(), pCharRectArg);
                    if (glyphVar.IsNewLineChar())
                        pCharRectArg->SetWidth(pCharRectArg->Width() / 3);

                    Float textHeightVar = (fontVar->GetAscent() + fontVar->GetDescent()) * scaleVar;
                    pCharRectArg->Left *= scaleVar;
                    pCharRectArg->Right *= scaleVar;
                    pCharRectArg->Top = lineVar.GetBaseLineOffset() - fontVar->GetAscent() * scaleVar + GFX_TEXT_GUTTER;
                    pCharRectArg->Bottom = pCharRectArg->Top + textHeightVar;
                    (*pCharRectArg) += GPointF(Float(advanceVar) + GFX_TEXT_GUTTER, lineVar.GetOffsetY());
                }
                else
                {
                    rvVar = true;
                    GFxTextImageDesc *pimg = gitVar.GetImage();
                    pCharRectArg->Left = -pimg->GetBaseLineX();
                    pCharRectArg->Top = -pimg->GetBaseLineY();
                    pCharRectArg->SetWidth(pimg->GetScreenWidth());
                    pCharRectArg->SetHeight(pimg->GetScreenHeight());
                    (*pCharRectArg) +=
                        GPointF(Float(advanceVar) + GFX_TEXT_GUTTER, Float(lineVar.GetOffsetY()) + GFX_TEXT_GUTTER);
                }
                break;
            }
            advanceVar += glyphVar.GetAdvance();
        }
    }
    return rvVar;
}

// FUNCTION: 0x00997660
void GFxTextDocView::HighlightDesc::DrawBackground(GFxTextDocView &documentArg, GFxDisplayContext &contextArg,
                                                   const Matrix &matArg, const Cxform &cxArg)
{
    GRenderer *rendererVar = contextArg.GetRenderer();
    GUNUSED4(contextArg, matArg, cxArg, rendererVar);

    Float newHScrollOffsetVar = Float(documentArg.GetHScrollOffsetValue());
    Float newVScrollOffsetVar = Float(documentArg.GetVScrollOffsetValueInTwips());

    if (!IsValid())
    {
        HighlightManager.UpdateGlyphIndices(
            (documentArg.HasEditorKit()) ? documentArg.GetEditorKit()->GetCompositionString() : NULL);
    }

    if (!HighlightManager.IsEmpty() &&
        (!IsValid() || HScrollOffset != newHScrollOffsetVar || VScrollOffset != newVScrollOffsetVar ||
         FormatCounter != documentArg.FormatCounter))
    {
        HScrollOffset = newHScrollOffsetVar;
        VScrollOffset = newVScrollOffsetVar;
        FormatCounter = documentArg.FormatCounter;
        BackgroundDrawing.Clear();

        UPInt firstVisibleCharVar = documentArg.GetLineOffset(documentArg.GetVScrollOffsetValue());

        UInt32 oldColorVar = 0;
        BackgroundDrawing.Clear();
        BackgroundDrawing.SetNonZeroFill(true);
        const GRectF &textRectVar = documentArg.GetTextRect();
        GFxTextHighlighterRangeIterator itVar = HighlightManager.GetRangeIterator(firstVisibleCharVar);
        for (; !itVar.IsFinished(); ++itVar)
        {
            GFxTextHighlightDesc hdescVar = *itVar;

            GFxTextLineBuffer::Iterator litVar = documentArg.LineBuffer.FindLineByTextPos(hdescVar.GlyphIndex);
            bool rvVar = false;
            UPInt indexInLineVar;

            GRectF lineRectVar, revLineRectVar;
            lineRectVar.Clear();
            revLineRectVar.Clear();

            UPInt lenRemainingVar = hdescVar.GlyphNum;
            for (; !litVar.IsFinished() && lenRemainingVar > 0; ++litVar)
            {
                GFxTextLineBuffer::Line &lineVar = *litVar;
                if (!documentArg.LineBuffer.IsLineVisible(litVar.GetIndex()))
                    continue;
                if (lineVar.GetTextPos() < hdescVar.GlyphIndex)
                {
                    GFxTextLineBuffer::GlyphIterator skipVar = lineVar.Begin();
                    indexInLineVar = 0;
                    SInt remainVar = hdescVar.GlyphIndex - lineVar.GetTextPos();
                    for (; remainVar > 0 && !skipVar.IsFinished(); ++skipVar)
                    {
                        remainVar -= skipVar.GetGlyph().GetLength();
                        ++indexInLineVar;
                    }
                }
                else
                {
                    indexInLineVar = 0;
                    lenRemainingVar = hdescVar.GlyphNum - lineVar.GetTextPos() + hdescVar.GlyphIndex;
                }
                GFxTextLineBuffer::GlyphIterator gitVar = lineVar.Begin();
                SInt advanceVar = 0;
                lineRectVar.Clear();
                for (UInt iVar = 0; !gitVar.IsFinished() && lenRemainingVar > 0; ++gitVar)
                {
                    const GFxTextLineBuffer::GlyphEntry &glyphVar = gitVar.GetGlyph();
                    GRectF glyphRectVar;
                    glyphRectVar.Clear();
                    if (iVar >= indexInLineVar)
                    {
                        rvVar = true;

                        glyphRectVar.Right = Float(glyphVar.GetAdvance());

                        glyphRectVar.Top = 0;
                        glyphRectVar.Bottom = Float(lineVar.GetHeight() + lineVar.GetNonNegLeading());

                        glyphRectVar += GPointF(Float(advanceVar), 0);
                        lenRemainingVar -= glyphVar.GetLength();

                        if (iVar == indexInLineVar)
                            lineRectVar = glyphRectVar;
                        else
                            lineRectVar.Union(glyphRectVar);
                    }
                    advanceVar += glyphVar.GetAdvance();
                    if (glyphVar.GetLength() > 0)
                        ++iVar;
                }
                lineRectVar.Offset(-HScrollOffset, -VScrollOffset);
                lineRectVar.Offset(lineVar.GetOffsetX(), lineVar.GetOffsetY());
                lineRectVar.Offset(textRectVar.TopLeft());
                if (!revLineRectVar.IsEmpty())
                {

                    revLineRectVar.Bottom = lineRectVar.Top;
                    revLineRectVar.Intersect(textRectVar);
                    if (!revLineRectVar.IsEmpty())
                    {
                        UInt32 cVar = hdescVar.Info.GetBackgroundColor().ToColor32();
                        if (cVar != oldColorVar)
                            BackgroundDrawing.SetFill(oldColorVar = cVar);
                        BackgroundDrawing.MoveTo(revLineRectVar.Left, revLineRectVar.Top);
                        BackgroundDrawing.LineTo(revLineRectVar.Right, revLineRectVar.Top);
                        BackgroundDrawing.LineTo(revLineRectVar.Right, revLineRectVar.Bottom);
                        BackgroundDrawing.LineTo(revLineRectVar.Left, revLineRectVar.Bottom);
                        BackgroundDrawing.LineTo(revLineRectVar.Left, revLineRectVar.Top);
                        BackgroundDrawing.AddPath();
                    }
                }
                revLineRectVar = lineRectVar;
            }
            if (!lineRectVar.IsEmpty())
            {
                lineRectVar.Intersect(textRectVar);
                if (!lineRectVar.IsEmpty())
                {
                    UInt32 cVar = hdescVar.Info.GetBackgroundColor().ToColor32();
                    if (cVar != oldColorVar)
                        BackgroundDrawing.SetFill(oldColorVar = cVar);
                    BackgroundDrawing.MoveTo(lineRectVar.Left, lineRectVar.Top);
                    BackgroundDrawing.LineTo(lineRectVar.Right, lineRectVar.Top);
                    BackgroundDrawing.LineTo(lineRectVar.Right, lineRectVar.Bottom);
                    BackgroundDrawing.LineTo(lineRectVar.Left, lineRectVar.Bottom);
                    BackgroundDrawing.LineTo(lineRectVar.Left, lineRectVar.Top);
                    BackgroundDrawing.AddPath();
                }
            }
        }
    }
    if (!BackgroundDrawing.IsEmpty())
        BackgroundDrawing.Display(contextArg, matArg, cxArg, GRenderer::Blend_None, false);
}

bool GFxTextDocView::AddHighlight(GFxTextHighlightDesc *descArg)
{
    if (!pHighlight)
        pHighlight = new HighlightDesc;
    return (pHighlight->HighlightManager.CreateNewHighlighter(descArg) != NULL);
}

bool GFxTextDocView::RemoveHighlight(int idArg)
{
    if (pHighlight)
        return pHighlight->HighlightManager.FreeHighlighter(idArg);
    return false;
}

UInt32 GFxTextDocView::GetSelectionBackgroundColor() const
{
    GFxTextHighlightDesc *descVar = GetSelectionHighlighterDesc();
    if (descVar)
        return descVar->Info.GetBackgroundColor().ToColor32();
    return GFX_ACTIVE_SEL_BKCOLOR;
}

UInt32 GFxTextDocView::GetSelectionTextColor() const
{
    GFxTextHighlightDesc *descVar = GetSelectionHighlighterDesc();
    if (descVar)
        return descVar->Info.GetBackgroundColor().ToColor32();
    return GFX_ACTIVE_SEL_TEXTCOLOR;
}

UPInt GFxTextDocView::TextPos2GlyphPos(UPInt textPosArg)
{
    if (pEditorKit)
        return pEditorKit->TextPos2GlyphPos(textPosArg);
    return textPosArg;
}

UPInt GFxTextDocView::GlyphPos2TextPos(UPInt glyphPosArg)
{
    if (pEditorKit)
        return pEditorKit->GlyphPos2TextPos(glyphPosArg);
    return glyphPosArg;
}

// FUNCTION: 0x0092A760 GFxTextDocView::GetBlurX

// FUNCTION: 0x0092A780 GFxTextDocView::GetBlurY

// FUNCTION: 0x0092A7A0 GFxTextDocView::GetBlurStrength

// FUNCTION: 0x0092A7C0 GFxTextDocView::GetShadowBlurX

// FUNCTION: 0x0092A7E0 GFxTextDocView::GetShadowBlurY

// FUNCTION: 0x0092A800 GFxTextDocView::GetShadowStrength

// FUNCTION: 0x0092A820 GFxTextDocView::SetKnockOut

// FUNCTION: 0x0092A840 GFxTextDocView::SetHideObject

// FUNCTION: 0x0092A860 GFxTextDocView::SetShadowQuality

// FUNCTION: 0x0092A880 GFxTextDocView::SetShadowAngle

// FUNCTION: 0x0092A8C0 GFxTextDocView::GetShadowAngle

// FUNCTION: 0x0092A8E0 GFxTextDocView::SetShadowDistance

// FUNCTION: 0x0092A910 GFxTextDocView::GetShadowDistance

// FUNCTION: 0x0092A930 GFxTextDocView::GetShadowAlpha
extern Float (GFxTextDocView::*const EmitGetShadowAlpha)() const = &GFxTextDocView::GetShadowAlpha;

// FUNCTION: 0x0092A950 GFxTextDocView::SetVAlignment
extern void (GFxTextDocView::*const EmitTextDocViewSetVAlignment)(GFxTextDocView::ViewVAlignment) =
    &GFxTextDocView::SetVAlignment;

// FUNCTION: 0x0092AB30 GFxTextDocView::SetShadowColor

// FUNCTION: 0x0092B560 GFxTextDocView::SetBlurX

// FUNCTION: 0x0092B5B0 GFxTextDocView::SetBlurY

// FUNCTION: 0x0092B600 GFxTextDocView::SetBlurStrength

// FUNCTION: 0x0092B650 GFxTextDocView::SetShadowBlurX

// FUNCTION: 0x0092B6A0 GFxTextDocView::SetShadowBlurY

// FUNCTION: 0x0092B6F0 GFxTextDocView::SetShadowStrength

// FUNCTION: 0x0092B740 GFxTextDocView::SetShadowAlpha

// Out-of-line copies of inline members this unit compiles:
// FUNCTION: 0x00985180 std::garray_base<ParagraphPtrWrapper>::iterator::IsFinished

// FUNCTION: 0x00990940 GFxTextLineBuffer::Line::GetNonNegLeading

// FUNCTION: 0x00990970 GFxTextLineBuffer::Line::GetHeight

// FUNCTION: 0x009909D0 GFxTextParagraphFormat::IsRightAlignment

// FUNCTION: 0x00990A10 GFxImageSubstCmp::Comparator::StrCompare

// FUNCTION: 0x00990AC0
void GFxTextDocView::OnDocumentChanged(UInt notifyMaskArg)
{
    if (notifyMaskArg & GFxTextDocView::ViewNotify_SignificantMask)
        SetCompleteReformatReq();
    else
        SetReformatReq();
}

// FUNCTION: 0x00990AE0 GFxLineCursor::Reset

// FUNCTION: 0x00990B20
void GFxTextDocView::PostDisplay(GFxDisplayContext &contextArg, const Matrix &matArg, const Cxform &cxArg,
                                 bool focusedArg)
{
    GUNUSED4(contextArg, matArg, cxArg, focusedArg);
    if (pHighlight)
    {
        pHighlight->HighlightManager.Validate();
    }
}

// FUNCTION: 0x00990B30
void GFxTextDocView::SetAutoSizeX()
{
    if (!IsAutoSizeX())
    {
        Flags |= Flags_AutoSizeX;
        SetCompleteReformatReq();
    }
}

// FUNCTION: 0x00990B50
void GFxTextDocView::SetAutoSizeY()
{
    if (!IsAutoSizeY())
    {
        Flags |= Flags_AutoSizeY;
        SetCompleteReformatReq();
    }
}

// FUNCTION: 0x00990B70
void GFxTextDocView::SetWordWrap()
{
    if (!IsWordWrap())
    {
        Flags |= Flags_WordWrap;
        SetCompleteReformatReq();
    }
}

// FUNCTION: 0x00990B90
void GFxTextDocView::ClearWordWrap()
{
    if (IsWordWrap())
    {
        Flags &= (~Flags_WordWrap);
        SetCompleteReformatReq();
    }
}

// FUNCTION: 0x00990BB0
void GFxTextDocView::UpdateHighlight(const GFxTextHighlightDesc &descArg)
{
    GUNUSED(descArg);
    if (!pHighlight)
        return;
    pHighlight->Invalidate();
}

// FUNCTION: 0x00990C90 GFxTextLineBuffer::Iterator::InsertNewLine

// FUNCTION: 0x00990D60
void GFxTextDocView::SetText(const char *utf8StringArg, UPInt stringSizeArg)
{
    pDocument->SetText(utf8StringArg, stringSizeArg);
    OnDocumentChanged(ViewNotify_SignificantTextChange | ViewNotify_ScrollingParamsChange);
}

// FUNCTION: 0x00990D90
void GFxTextDocView::SetText(const wchar_t *stringArg, UPInt lengthArg)
{
    pDocument->SetText(stringArg, lengthArg);
    OnDocumentChanged(ViewNotify_SignificantTextChange | ViewNotify_ScrollingParamsChange);
}

// FUNCTION: 0x00990DC0
void GFxTextDocView::SetTextFormat(const GFxTextFormat &fmtArg, UPInt startPosArg, UPInt endPosArg)
{
    RTFlags &= ~RTFlags_FontErrorDetected;
    pDocument->SetTextFormat(fmtArg, startPosArg, endPosArg);
    OnDocumentChanged(ViewNotify_FormatChange);
}

// FUNCTION: 0x00990DF0
void GFxTextDocView::SetParagraphFormat(const GFxTextParagraphFormat &fmtArg, UPInt startPosArg, UPInt endPosArg)
{
    pDocument->SetParagraphFormat(fmtArg, startPosArg, endPosArg);
    OnDocumentChanged(ViewNotify_FormatChange);
}

// FUNCTION: 0x00990E20
GFxString GFxTextDocView::GetText() const
{
    return pDocument->GetText();
}

// FUNCTION: 0x00990E40
GFxString GFxTextDocView::GetHtml() const
{
    return pDocument->GetHtml();
}

// FUNCTION: 0x00990E60
void GFxTextDocView::ParseHtml(const char *utf8StrArg, UPInt utf8LenArg, bool condenseWhiteArg,
                               GFxStyledText::HTMLImageTagInfoArray *imgInfoArrArg,
                               const GFxTextStyleManager *styleMgrArg)
{
    pDocument->Clear();
    if (utf8LenArg == GFC_MAX_UPINT)
        utf8LenArg = gfc_strlen(utf8StrArg);
    pDocument->ParseHtml(utf8StrArg, utf8LenArg, imgInfoArrArg, IsMultiline(), condenseWhiteArg, styleMgrArg);
    OnDocumentChanged(ViewNotify_SignificantTextChange | ViewNotify_ScrollingParamsChange);
}

// FUNCTION: 0x00990F30
void GFxTextDocView::AppendText(const char *utf8StrArg, UPInt utf8LenArg)
{
    const GFxTextFormat *txtfmtVar;
    const GFxTextParagraphFormat *parafmtVar;
    UPInt lenVar = pDocument->GetLength();
    if (lenVar > 0 && pDocument->GetTextAndParagraphFormat(&txtfmtVar, &parafmtVar, lenVar - 1))
        pDocument->AppendString(utf8StrArg, utf8LenArg, GetNewLinePolicy(), txtfmtVar, parafmtVar);
    else
        pDocument->AppendString(utf8StrArg, utf8LenArg, GetNewLinePolicy());
    OnDocumentChanged(ViewNotify_TextChange | ViewNotify_ScrollingParamsChange);
}

// FUNCTION: 0x00990FD0
void GFxTextDocView::AppendHtml(const char *utf8StrArg, UPInt utf8LenArg, bool condenseWhiteArg)
{
    if (utf8LenArg == GFC_MAX_UPINT)
        utf8LenArg = gfc_strlen(utf8StrArg);

    pDocument->ParseHtml(utf8StrArg, utf8LenArg, NULL, IsMultiline(), condenseWhiteArg);
    OnDocumentChanged(ViewNotify_TextChange | ViewNotify_ScrollingParamsChange);
}

// FUNCTION: 0x00991030
UPInt GFxTextDocView::ReplaceText(const wchar_t *strArg, UPInt startPosArg, UPInt endPosArg, UPInt strLenArg)
{
    RemoveText(startPosArg, endPosArg);
    UPInt lenVar = pDocument->InsertString(strArg, startPosArg, strLenArg);

    return lenVar;
}

// FUNCTION: 0x00991070
void GFxTextDocView::Close()
{
    if (pDocument)
    {
        pDocument = NULL;

        SetDocumentListener(NULL);
        pEditorKit = NULL;
        LineBuffer.ClearLines();
    }
}

// FUNCTION: 0x009910E0
void GFxTextDocView::OnDocumentParagraphRemoving(const GFxTextParagraph &araArg)
{

    GFxTextLineBuffer::Iterator linesItVar = LineBuffer.Begin();
    for (bool foundVar = false; !linesItVar.IsFinished(); ++linesItVar)
    {
        GFxTextLineBuffer::Line &curLineVar = *linesItVar;
        if (araArg.GetId() == curLineVar.GetParagraphId())
        {
            foundVar = true;
            curLineVar.SetTextPos(~0u);
        }
        else if (foundVar)
            break;
    }
    SetReformatReq();
}

// FUNCTION: 0x00991180 GFxLineCursor::operator+=

// FUNCTION: 0x00991230 GFxLineCursor::TrackFontParams

// FUNCTION: 0x009913B0
void GFxTextDocView::PreDisplay(GFxDisplayContext &contextArg, const Matrix &matArg, const Cxform &cxArg,
                                bool focusedArg)
{
    if (HasEditorKit() && focusedArg)
        GetEditorKit()->PreDisplay(contextArg, matArg, cxArg);
}

// FUNCTION: 0x009913E0
bool GFxTextDocView::IsReadOnly() const
{
    return !HasEditorKit() || GetEditorKit()->IsReadOnly();
}

// FUNCTION: 0x00991400
void GFxTextDocView::SetFontScaleFactor(Float fArg)
{
    if (fArg == 1)
    {
        RTFlags &= ~RTFlags_HasFontScaleFactor;
        FontScaleFactor = PixelsToTwips(UInt16(1));
    }
    else
    {
        RTFlags |= RTFlags_HasFontScaleFactor;
        FontScaleFactor = (UInt16)PixelsToTwips(fArg);
    }
}

// FUNCTION: 0x00991480
UPInt GFxTextDocView::GetFirstCharInParagraph(UPInt indexOfCharArg)
{
    UPInt indexInParaVar = GFC_MAX_UPINT;
    GFxStyledText::ParagraphsIterator itVar = pDocument->GetParagraphByIndex(indexOfCharArg, &indexInParaVar);
    if (!itVar.IsFinished())
    {
        return indexOfCharArg - indexInParaVar;
    }
    return GFC_MAX_UPINT;
}

// FUNCTION: 0x009914D0
GFxTextEditorKit *GFxTextDocView::CreateEditorKit()
{
    if (!pEditorKit)
        pEditorKit = *new GFxTextEditorKit(this);
    return pEditorKit;
}

// FUNCTION: 0x00991530
GFxTextHighlightDesc *GFxTextDocView::GetSelectionHighlighterDesc() const
{
    if (!pHighlight)
        return NULL;
    GFxTextHighlightDesc *descVar = NULL;
    if ((descVar = pHighlight->HighlightManager.GetHighlighterPtr(GFX_TOPMOST_HIGHLIGHTING_INDEX)) == NULL)
    {
        GFxTextHighlightDesc descPtrVar;
        descPtrVar.StartPos = 0;
        descPtrVar.Length = 0;
        descPtrVar.Id = GFX_TOPMOST_HIGHLIGHTING_INDEX;
        descPtrVar.Info.SetBackgroundColor(GFX_ACTIVE_SEL_BKCOLOR);
        descPtrVar.Info.SetTextColor(GFX_ACTIVE_SEL_TEXTCOLOR);
        descVar = pHighlight->HighlightManager.CreateHighlighter(descPtrVar);
        GASSERT(descVar);
    }
    return descVar;
}

// FUNCTION: 0x009915A0
void GFxTextDocView::SetDefaultTextAndParaFormat(UPInt cursorPosArg)
{
    const GFxTextParagraphFormat *paraFmtVar = NULL;
    const GFxTextFormat *textFmtVar = NULL;

    UPInt indexInParaVar = GetFirstCharInParagraph(cursorPosArg);
    if (indexInParaVar != GFC_MAX_UPINT)
    {
        bool resVar;
        if (indexInParaVar != cursorPosArg)
            resVar = pDocument->GetTextAndParagraphFormat(&textFmtVar, &paraFmtVar, cursorPosArg - 1);
        else
            resVar = pDocument->GetTextAndParagraphFormat(&textFmtVar, &paraFmtVar, cursorPosArg);
        if (resVar)
        {
            SetDefaultParagraphFormat(paraFmtVar);
            SetDefaultTextFormat(textFmtVar);
        }
    }
}

// FUNCTION: 0x00991610
UPInt GFxTextDocView::TextPos2GlyphOffset(UPInt textPosArg)
{
    if (pEditorKit)
        return pEditorKit->TextPos2GlyphOffset(textPosArg);
    return textPosArg;
}

// FUNCTION: 0x00991780
bool GFxTextDocView::ContainsNonLeftAlignment() const
{
    for (UInt iVar = 0, nVar = pDocument->GetParagraphsCount(); iVar < nVar; ++iVar)
    {
        const GFxTextParagraph *paraVar = pDocument->GetParagraph(iVar);
        GASSERT(paraVar);
        if (paraVar->GetFormat()->GetAlignment() != GFxTextParagraphFormat::Align_Left)
            return true;
    }
    return false;
}

// FUNCTION: 0x00991880
UInt GFxTextDocView::GetMaxHScroll()
{

    if (IsReformatReq())
    {
        Format();
        ClearReformatReq();
    }
    return GetMaxHScrollValue();
}

// FUNCTION: 0x009918A0
UInt GFxTextDocView::GetMaxVScroll()
{

    if (IsReformatReq())
    {
        Format();
        ClearReformatReq();
    }
    if (!MaxVScroll.IsValid(FormatCounter))
    {
        if (LineBuffer.size() == 0)
            MaxVScroll.SetValue(0, FormatCounter);
        else
        {
            UInt lVar = 0;
            GFxTextLineBuffer::Iterator linesItVar = LineBuffer.Last();
            GASSERT(!linesItVar.IsFinished());
            const GRectF &textRectVar = GetTextRect();

            const GFxTextLineBuffer::Line *bottomLineVar = linesItVar.GetPtr();
            if (IsReadOnly() && bottomLineVar->GetTextLength() == 0)
            {
                --linesItVar;
                ++lVar;
            }
            if (!linesItVar.IsFinished())
            {
                bottomLineVar = linesItVar.GetPtr();
                SInt lineHVar = bottomLineVar->GetHeight() + bottomLineVar->GetNonNegLeading();
                Float topVar = textRectVar.Top + (bottomLineVar->GetOffsetY() + lineHVar - textRectVar.Bottom);

                for (; !linesItVar.IsFinished(); --linesItVar, ++lVar)
                {
                    const GFxTextLineBuffer::Line &lineVar = *linesItVar;

                    if (lVar > 0 && lineVar.GetOffsetY() < topVar)
                        break;
                }

                MaxVScroll.SetValue(LineBuffer.size() - lVar, FormatCounter);
            }
            else
                MaxVScroll.SetValue(0, FormatCounter);
        }
    }
    return MaxVScroll;
}

// FUNCTION: 0x00991B20 std::ghash_set::find_index_core
template ptrdiff_t GFxTextDocView::FontCache::container::find_index_core<const GFxTextFormat *>(
    const GFxTextFormat *const &, size_t) const;

// FUNCTION: 0x00991B80
GFxTextImageDesc *GFxTextDocView::ImageSubstitutor::FindImageDesc(const wchar_t *strArg, UPInt maxlenArg,
                                                                  UPInt *textLenArg)
{
    static GFxImageSubstCmp::Comparator cmp;
    GFxImageSubstCmp::Comparable eVar(strArg, maxlenArg);
    SPInt iVar = GTL::find_index_in_sorted_array(Elements, eVar, cmp);
    if (iVar != -1)
    {
        if (textLenArg)
            *textLenArg = Elements[(UPInt)iVar].SubStringLen;
        return Elements[(UPInt)iVar].pImageDesc;
    }
    return NULL;
}

// FUNCTION: 0x00991CA0
bool GFxTextDocView::SetBottomVScroll(UInt newBottomMostLineArg)
{
    if (newBottomMostLineArg >= LineBuffer.size())
        newBottomMostLineArg = LineBuffer.size() - 1;
    SPInt lVar = newBottomMostLineArg;
    GFxTextLineBuffer::Iterator linesItVar = LineBuffer.Begin() + newBottomMostLineArg;
    if (!linesItVar.IsFinished())
    {
        const GFxTextLineBuffer::Line &bottomLineVar = *linesItVar;
        const GRectF &textRectVar = GetTextRect();
        SInt lineHVar = bottomLineVar.GetHeight() + bottomLineVar.GetNonNegLeading();
        Float topVar = textRectVar.Top + (bottomLineVar.GetOffsetY() + lineHVar - textRectVar.Bottom);
        UInt topMostLineVar = newBottomMostLineArg;
        for (; lVar >= 0 && !linesItVar.IsFinished(); --linesItVar)
        {
            const GFxTextLineBuffer::Line &lineVar = *linesItVar;
            if (lineVar.GetOffsetY() < topVar)
                break;

            topMostLineVar = (UInt)lVar;
            --lVar;
        }
        return SetVScrollOffset(topMostLineVar);
    }
    return false;
}

// FUNCTION: 0x00991DE0 std::ghash_set::find_index_core
template ptrdiff_t GFxTextDocView::FontCache::container::find_index_core<
    GTL::ghash_node<const GFxTextFormat *, GPtr<GFxFontHandle>, GTL::gidentity_hash<const GFxTextFormat *> >::node_ref>(
    const GTL::ghash_node<const GFxTextFormat *, GPtr<GFxFontHandle>,
                          GTL::gidentity_hash<const GFxTextFormat *> >::node_ref &,
    size_t) const;

// FUNCTION: 0x00991E80
void GFxTextDocView::SetViewRect(const GRectF &rectArg, UseType utArg)
{
    if (rectArg != ViewRect)
    {
        UInt oldWVar = (UInt)ViewRect.Width();
        UInt oldHVar = (UInt)ViewRect.Height();
        ViewRect = rectArg;
        GRectF textRectVar = ViewRect;
        textRectVar.Contract(GFX_TEXT_GUTTER);
        LineBuffer.SetVisibleRect(textRectVar);
        if (utArg == UseExternally)
        {

            if (GetTextAutoSize() != TAS_None ||
                (oldWVar != (UInt)ViewRect.Width() &&
                 (IsWordWrap() || GetAlignment() != Align_Left || ContainsNonLeftAlignment())) ||
                (oldHVar != (UInt)ViewRect.Height() &&
                 (GetVAlignment() != VAlign_None && GetVAlignment() != VAlign_Top)))
            {
                SetCompleteReformatReq();
            }
            else
            {
                ++FormatCounter;
                UInt maxHScrollVar = GetMaxHScroll();
                if (GetHScrollOffsetValue() > maxHScrollVar)
                {
                    SetHScrollOffset(maxHScrollVar);
                }
                UInt maxVScrollVar = GetMaxVScroll();
                if (GetVScrollOffsetValue() > maxVScrollVar)
                {
                    SetVScrollOffset(maxVScrollVar);
                }
                LineBuffer.InvalidateCache();
            }
        }
    }
}

// FUNCTION: 0x00992100 GFxLineCursor::GFxLineCursor

// FUNCTION: 0x009921C0 GFxLineCursor::GFxLineCursor

// FUNCTION: 0x009924E0
void GFxTextDocView::ImageSubstitutor::AddImageDesc(const GFxTextDocView::ImageSubstitutor::Element &elemArg)
{
    if (FindImageDesc(elemArg.SubString, elemArg.SubStringLen))
        return;

    static GFxImageSubstCmp::Comparator cmp(true);
    GFxImageSubstCmp::Comparable eVar(elemArg.SubString, elemArg.SubStringLen);
    SPInt iVar = GTL::find_insertion_index_in_sorted_array(Elements, eVar, cmp);
    GASSERT(iVar >= 0);
    Elements.insert((UPInt)iVar, elemArg);
}

// FUNCTION: 0x00992550
UPInt GFxTextDocView::EditCommand(GFxTextDocView::CommandType cmdIdArg, const void *commandArg)
{
    UPInt resVar = 0;
    switch (cmdIdArg)
    {
    case Cmd_InsertChar: {
        GASSERT(commandArg);
        const InsertCharCommand &cmdVar = *reinterpret_cast<const InsertCharCommand *>(commandArg);

        if (!HasMaxLength() || GetLength() + 1 <= GetMaxLength())
            resVar = pDocument->InsertString(&cmdVar.CharCode, cmdVar.PosAt, 1);
        break;
    }
    case Cmd_InsertPlainText: {
        GASSERT(commandArg);
        const InsertPlainTextCommand &cmdVar = *reinterpret_cast<const InsertPlainTextCommand *>(commandArg);
        UPInt lenVar = cmdVar.Length;
        UPInt curLenVar = GetLength();

        if (HasMaxLength() && curLenVar + lenVar > GetMaxLength())
            lenVar = GetMaxLength() - curLenVar;
        resVar = pDocument->InsertString(cmdVar.pStr, cmdVar.PosAt, lenVar, GFxStyledText::NLP_CompressCRLF);
        break;
    }
    case Cmd_InsertStyledText: {
        GASSERT(commandArg);
        const InsertStyledTextCommand &cmdVar = *reinterpret_cast<const InsertStyledTextCommand *>(commandArg);
        GASSERT(cmdVar.pText);

        UPInt lenVar = GFC_MAX_UPINT;

        if (HasMaxLength())
        {
            UPInt curDstLenVar = GetLength();
            UPInt curSrcLenVar = cmdVar.pText->GetLength();
            if (curDstLenVar + curSrcLenVar > GetMaxLength())
                lenVar = GetMaxLength() - curDstLenVar;
        }
        resVar = pDocument->InsertStyledText(*cmdVar.pText, cmdVar.PosAt, lenVar);
        break;
    }
    case Cmd_ReplaceTextByChar: {
        GASSERT(commandArg);
        const ReplaceTextByCharCommand &cmdVar = *reinterpret_cast<const ReplaceTextByCharCommand *>(commandArg);
        UPInt stPosVar, endPosVar;
        if (cmdVar.BeginPos > cmdVar.EndPos)
        {
            stPosVar = cmdVar.EndPos;
            endPosVar = cmdVar.BeginPos;
        }
        else
        {
            stPosVar = cmdVar.BeginPos;
            endPosVar = cmdVar.EndPos;
        }
        UPInt lenVar = 1;

        if (HasMaxLength())
        {
            UPInt curDstLenVar = GetLength() - (endPosVar - stPosVar);
            if (curDstLenVar + 1 > GetMaxLength())
                lenVar = 0;
        }
        if (lenVar > 0)
        {
            resVar = pDocument->InsertString(&cmdVar.CharCode, stPosVar, 1, GFxStyledText::NLP_CompressCRLF);
            RemoveText(stPosVar + 1, endPosVar + 1);
        }
        break;
    }
    case Cmd_ReplaceTextByPlainText: {
        GASSERT(commandArg);
        const ReplaceTextByPlainTextCommand &cmdVar =
            *reinterpret_cast<const ReplaceTextByPlainTextCommand *>(commandArg);
        UPInt stPosVar, endPosVar;
        if (cmdVar.BeginPos > cmdVar.EndPos)
        {
            stPosVar = cmdVar.EndPos;
            endPosVar = cmdVar.BeginPos;
        }
        else
        {
            stPosVar = cmdVar.BeginPos;
            endPosVar = cmdVar.EndPos;
        }
        UPInt lenVar = cmdVar.Length;

        if (HasMaxLength())
        {
            UPInt curDstLenVar = GetLength() - (endPosVar - stPosVar);
            if (curDstLenVar + cmdVar.Length > GetMaxLength())
                lenVar = GetMaxLength() - curDstLenVar;
        }
        resVar = pDocument->InsertString(cmdVar.pStr, stPosVar, lenVar, GFxStyledText::NLP_CompressCRLF);
        RemoveText(stPosVar + resVar, endPosVar + resVar);
        break;
    }
    case Cmd_ReplaceTextByStyledText: {
        GASSERT(commandArg);
        const ReplaceTextByStyledTextCommand &cmdVar =
            *reinterpret_cast<const ReplaceTextByStyledTextCommand *>(commandArg);
        UPInt stPosVar, endPosVar;
        if (cmdVar.BeginPos > cmdVar.EndPos)
        {
            stPosVar = cmdVar.EndPos;
            endPosVar = cmdVar.BeginPos;
        }
        else
        {
            stPosVar = cmdVar.BeginPos;
            endPosVar = cmdVar.EndPos;
        }
        UPInt lenVar = GFC_MAX_UPINT;

        if (HasMaxLength())
        {
            UPInt curDstLenVar = GetLength() - (endPosVar - stPosVar);
            if (curDstLenVar + cmdVar.pText->GetLength() > GetMaxLength())
                lenVar = GetMaxLength() - curDstLenVar;
        }
        resVar = pDocument->InsertStyledText(*cmdVar.pText, stPosVar, lenVar);
        RemoveText(stPosVar + resVar, endPosVar + resVar);
        break;
    }
    case Cmd_BackspaceChar: {
        GASSERT(commandArg);
        resVar = 1;
        const DeleteCharCommand &cmdVar = *reinterpret_cast<const DeleteCharCommand *>(commandArg);

        UPInt indexInParaVar = 0;
        GFxStyledText::ParagraphsIterator araIterVar = pDocument->GetParagraphByIndex(cmdVar.PosAt, &indexInParaVar);
        if (!araIterVar.IsFinished() && indexInParaVar == 0)
        {
            GFxTextParagraph *paraVar = *araIterVar;
            GASSERT(paraVar);
            const GFxTextParagraphFormat *paraFmtVar = paraVar->GetFormat();
            if (paraFmtVar)
            {
                if (paraFmtVar->IsBullet())
                {
                    GFxTextParagraphFormat newFmtVar = *paraFmtVar;
                    newFmtVar.SetBullet(false);
                    paraVar->SetFormat(pDocument->GetAllocator(), newFmtVar);
                    OnDocumentChanged(ViewNotify_TextChange);
                    resVar = 0;
                }
                else if (paraFmtVar->GetIndent() != 0 || paraFmtVar->GetBlockIndent() != 0)
                {
                    GFxTextParagraphFormat newFmtVar = *paraFmtVar;
                    newFmtVar.SetIndent(0);
                    newFmtVar.SetBlockIndent(0);
                    paraVar->SetFormat(pDocument->GetAllocator(), newFmtVar);
                    OnDocumentChanged(ViewNotify_TextChange);
                    resVar = 0;
                }
            }
        }
        if (resVar == 1 && cmdVar.PosAt > 0)
        {
            RemoveText(cmdVar.PosAt - 1, cmdVar.PosAt);
        }
        else
            resVar = 0;
        break;
    }
    case Cmd_DeleteChar: {
        GASSERT(commandArg);
        const DeleteCharCommand &cmdVar = *reinterpret_cast<const DeleteCharCommand *>(commandArg);
        RemoveText(cmdVar.PosAt, cmdVar.PosAt + 1);
        resVar = 1;
        break;
    }
    case Cmd_DeleteText: {
        GASSERT(commandArg);
        const DeleteTextCommand &cmdVar = *reinterpret_cast<const DeleteTextCommand *>(commandArg);
        UPInt stPosVar, endPosVar;
        if (cmdVar.BeginPos > cmdVar.EndPos)
        {
            stPosVar = cmdVar.EndPos;
            endPosVar = cmdVar.BeginPos;
        }
        else
        {
            stPosVar = cmdVar.BeginPos;
            endPosVar = cmdVar.EndPos;
        }

        RemoveText(stPosVar, endPosVar);
        resVar = endPosVar - stPosVar;
        break;
    }
    default:
        break;
    }
    return resVar;
}

// FUNCTION: 0x00992960 GFxParagraphFormatter::InitCustomWordWrapping

// FUNCTION: 0x00992A50
void GFxParagraphFormatter::FinalizeLine()
{
    SInt lastAdvanceVar = AlignTwipsToPixel(LineCursor.LastAdvance);
    if (LineCursor.pPrevGrec)
    {
        LineCursor.pPrevGrec->SetAdvance(lastAdvanceVar);
    }

    if (LineCursor.pLastFont)
        LineCursor.LineWidth += LineCursor.LastGlyphWidth;
    else
        LineCursor.LineWidth += lastAdvanceVar;

    if (pParaFormat->IsRightAlignment() || pParaFormat->IsCenterAlignment())
    {

        LineCursor.LineWidth += LineCursor.RightMargin;
        LineCursor.LineWidthWithoutTrailingSpaces += LineCursor.RightMargin;
    }

    Float fleadingVar =
        (pParaFormat->IsLeadingSet()) ? PixelsToTwips(pParaFormat->GetLeading()) : LineCursor.MaxFontLeading;
    Float lineHeightVar = LineCursor.MaxFontAscent + LineCursor.MaxFontDescent;
    SInt leadingVar = RoundTwips(fleadingVar);

    GFxTextLineBuffer::Line *curLineVar;

    UInt glyphsCountVar = LineCursor.GlyphIns.GetGlyphIndex();
    UInt formatDataElemCountVar = LineCursor.GlyphIns.GetFormatDataElementsCount();
    if (pDocView->GetTextAutoSize() == GFxTextDocView::TAS_None && LineCursor.LineLength <= 255 &&
        glyphsCountVar <= 255 && (leadingVar >= -128 && leadingVar <= 127) &&
        (lineHeightVar >= -32768 && lineHeightVar < 32768) &&
        (LineCursor.LineWidth >= -32768 && LineCursor.LineWidth < 32768))
    {

        curLineVar = pLinesIter->InsertNewLine(glyphsCountVar, formatDataElemCountVar, GFxTextLineBuffer::Line8);
    }
    else
    {
        curLineVar = pLinesIter->InsertNewLine(glyphsCountVar, formatDataElemCountVar, GFxTextLineBuffer::Line32);
    }
    curLineVar->SetParagraphId(LineCursor.pParagraph->GetId());
    curLineVar->SetParagraphModId(LineCursor.pParagraph->GetModCounter());

    memcpy(curLineVar->GetGlyphs(), pTempLine->GetGlyphs(), glyphsCountVar * sizeof(GFxTextLineBuffer::GlyphEntry));
    memcpy(curLineVar->GetFormatData(), pTempLine->GetFormatData(),
           formatDataElemCountVar * sizeof(GFxTextLineBuffer::GFxFormatDataEntry));

    curLineVar->SetTextPos(pTempLine->GetTextPos());
    curLineVar->SetTextLength(LineCursor.LineLength);

    curLineVar->SetBaseLineOffset(LineCursor.MaxFontAscent);

    if (!LineCursor.LineHasNewLine && pDocView->IsWordWrap() &&
        LineCursor.NumOfSpaces - LineCursor.NumOfTrailingSpaces > 0 && pParaFormat->IsJustifyAlignment())
    {

        SInt deltaWVar = (SInt(TextRectWidth - GFX_TEXT_JUSTIFY_CORRECTION) - LineCursor.RightMargin) -
                         (LineCursor.LineWidthWithoutTrailingSpaces + LineCursor.Indent + LineCursor.LeftMargin);
        if (deltaWVar > 0)
        {
            SInt advDeltaVar = deltaWVar / (LineCursor.NumOfSpaces - LineCursor.NumOfTrailingSpaces);

            GFxTextLineBuffer::GlyphIterator gitVar = curLineVar->Begin();
            for (; !gitVar.IsFinished(); ++gitVar)
            {
                GFxTextLineBuffer::GlyphEntry &geVar = gitVar.GetGlyph();
                if (geVar.IsCharInvisible() && !geVar.IsNewLineChar() && geVar.GetLength() > 0)
                    geVar.SetAdvance(geVar.GetAdvance() + advDeltaVar);
            }
            LineCursor.LineWidth += deltaWVar;
        }
    }

    SInt lineOffsetXVar = LineCursor.Indent + LineCursor.LeftMargin;
    curLineVar->SetOffset(GPointF((Float)lineOffsetXVar, NextOffsetY));
    curLineVar->SetDimensions(LineCursor.LineWidth, SInt(lineHeightVar));
    curLineVar->SetLeading(leadingVar);

    switch (pParaFormat->GetAlignment())
    {
    case GFxTextParagraphFormat::Align_Right:
        curLineVar->SetAlignment(GFxTextLineBuffer::Line::Align_Right);

        curLineVar->SetOffsetX(GTL::gmax(0.f, TextRectWidth - LineCursor.LineWidthWithoutTrailingSpaces));

        if (pDocView->IsAutoSizeX() || pDocView->GetTextAutoSize() != GFxTextDocView::TAS_None)
        {
            NeedRecenterLines = true;
        }
        break;
    case GFxTextParagraphFormat::Align_Center: {
        curLineVar->SetAlignment(GFxTextLineBuffer::Line::Align_Center);

        Float adjTextRectVar = TextRectWidth - Float(LineCursor.LeftMargin);
        curLineVar->SetOffsetX(GTL::gmax(0.f, adjTextRectVar / 2 - LineCursor.LineWidthWithoutTrailingSpaces / 2) +
                               LineCursor.LeftMargin);

        if (pDocView->IsAutoSizeX() || pDocView->GetTextAutoSize() != GFxTextDocView::TAS_None)
        {
            NeedRecenterLines = true;
        }
        break;
    }
    default:
        curLineVar->SetAlignment(GFxTextLineBuffer::Line::Align_Left);
        break;
    }

    ParaWidth = GTL::gmax(ParaWidth, lineOffsetXVar + LineCursor.LineWidth);
    ParaHeight = SInt(NextOffsetY + lineHeightVar - ParaYOffset);
    NextOffsetY += lineHeightVar + leadingVar;
    LineCursor.Indent = 0;
    LineCursor.GlyphIns.Reset();
    LineCursor.LastColor = 0;
    LineCursor.pLastFont = NULL;
}

// FUNCTION: 0x00992F70
bool GFxParagraphFormatter::HandleCustomWordWrap()
{

    if (Pass == 1 && HasLineFormatHandler)
    {
        Float lwBeforeWWVar;
        GFxFontResource *fontVar;
        UPInt wordWrapPosVar;
        if (WordWrapPoint.IsFinished())
        {
            lwBeforeWWVar = (Float)LineCursor.LineWidth;
            fontVar = LineCursor.pLastFont->pFont;
            wordWrapPosVar = LineCursor.NumChars;
        }
        else
        {
            lwBeforeWWVar = (Float)WordWrapPoint.LineWidth;
            fontVar = WordWrapPoint.pLastFont->pFont;
            wordWrapPosVar = WordWrapPoint.NumChars;
        }

        GFxTextDocView::LineFormatDesc descVar;
        descVar.pParaText = pTextBufForCustomFormat;
        descVar.ParaTextLen = TextBufLen;
        descVar.LineStartPos = pTempLine->GetTextPos() - pParagraph->GetStartIndex();
        descVar.NumCharsInLine = LineCursor.NumChars;

        descVar.VisibleRectWidth = (Float)TextRectWidth;
        descVar.CurrentLineWidth = (Float)LineCursor.LineWidth;
        descVar.LineWidthBeforeWordWrap = lwBeforeWWVar;
        int dashGlyphIndexVar = fontVar->GetGlyphIndex('-');
        if (dashGlyphIndexVar > 0)
            descVar.DashSymbolWidth = fontVar->GetGlyphWidth(dashGlyphIndexVar);

        descVar.ProposedWordWrapPoint = wordWrapPosVar;
        Float widthsVar[256], *widthsPtrVar = widthsVar;
        if (descVar.NumCharsInLine + 1 > sizeof(widthsVar) / sizeof(widthsVar[0]))
        {
            widthsPtrVar = (Float *)pDocView->GetAllocator()->AllocRaw(sizeof(Float) * (descVar.NumCharsInLine + 1));
        }
        UInt iVar = 0;
        UInt numGlyphsVar;
        GFxTextLineBuffer::GlyphEntry *glyphsVar = LineCursor.GlyphIns.GetReadyGlyphs(&numGlyphsVar);
        Float deltaWVar = 0;

        for (; iVar < numGlyphsVar; ++iVar)
        {
            if (glyphsVar[iVar].GetLength() == 0)
                deltaWVar += glyphsVar[iVar].GetAdvance();
            else
                break;
        }
        descVar.pWidths = widthsPtrVar;
        descVar.VisibleRectWidth -= deltaWVar;
        descVar.CurrentLineWidth -= deltaWVar;
        descVar.LineWidthBeforeWordWrap -= deltaWVar;

        Float curWVar = 0;
        UPInt pVar;
        for (pVar = 0; iVar < numGlyphsVar; ++iVar)
        {
            widthsPtrVar[pVar] = curWVar;
            curWVar += (Float)glyphsVar[iVar].GetAdvance();
            UInt lVar = glyphsVar[iVar].GetLength();
            if (lVar > 1)
            {
                for (UInt jVar = 0; jVar < lVar; ++jVar)
                {
                    pTextBufForCustomFormat[pVar + jVar] = GFX_NBSP_CHAR_CODE;
                    widthsPtrVar[pVar + jVar] = 0;
                }
            }
            pVar += lVar;
        }
        widthsPtrVar[pVar] = curWVar;
        descVar.UseHyphenation = false;
        bool handlerSucceededVar = pDocView->pDocumentListener->View_OnLineFormat(*pDocView, descVar);
        if (handlerSucceededVar)
        {

            HyphenationRequested = descVar.UseHyphenation;

            if (descVar.ProposedWordWrapPoint != wordWrapPosVar)
            {
                if (!WordWrapPoint.IsFinished() && descVar.ProposedWordWrapPoint > WordWrapPoint.NumChars)
                {
                    LineCursor.GlyphIns.ResetTo(WordWrapPoint.GlyphIns);
                    LineCursor = WordWrapPoint;
                }
                else if (!HalfPoint.IsFinished() && descVar.ProposedWordWrapPoint > HalfPoint.NumChars)
                {
                    LineCursor.GlyphIns.ResetTo(HalfPoint.GlyphIns);
                    LineCursor = HalfPoint;
                }
                else
                {
                    LineCursor.GlyphIns.ResetTo(StartPoint.GlyphIns);
                    LineCursor = StartPoint;
                }
                Pass = 2;
                RequestedWordWrapPos = (UInt)descVar.ProposedWordWrapPoint;
                DeltaText = 0;
            }
        }
        if (widthsPtrVar != widthsVar)
            pDocView->GetAllocator()->FreeRaw(widthsPtrVar);
        StartPoint = HalfPoint = GFxLineCursor();

        if (handlerSucceededVar && Pass == 2)
            return true;
    }
    else if (Pass == 2)
    {
        WordWrapPoint = GFxLineCursor();
        Pass = 1;
    }

    if (HyphenationRequested)
    {
        GFxTextLineBuffer::GlyphEntry &grecVar = LineCursor.GlyphIns.GetGlyph();
        SInt lastAdvanceVar = AlignTwipsToPixel(LineCursor.LastAdvance);
        if (LineCursor.pPrevGrec)
        {
            LineCursor.pPrevGrec->SetAdvance(lastAdvanceVar);
        }
        int dashGlyphIndexVar = LineCursor.pLastFont->pFont->GetGlyphIndex('-');
        grecVar.SetIndex(dashGlyphIndexVar);
        grecVar.SetLength(0);
        grecVar.SetFontSize(FontSize);

        LineCursor.LineWidth = NewLineWidth;
        Float dashGlyphAdvanceVar = LineCursor.pLastFont->pFont->GetAdvance(dashGlyphIndexVar) * Scale;
        GRectF dashGlyphBoundsVar;
        SInt dashGlyphWidthVar = AlignTwipsToPixel(GTL::gmax(
            pFont->GetGlyphBounds(dashGlyphIndexVar, &dashGlyphBoundsVar).Right * Scale + 20, dashGlyphAdvanceVar));
        LineCursor.LastGlyphWidth = (SInt)(LineCursor.pLastFont->pFont->GetGlyphWidth(dashGlyphIndexVar) * Scale);
        LineCursor.LastAdvance = (Float)dashGlyphWidthVar;
        LineCursor.LastGlyphWidth = dashGlyphWidthVar;
        LineCursor.LastGlyphIndex = dashGlyphIndexVar;
        LineCursor.NumOfTrailingSpaces = 0;
        LineCursor.LineWidthWithoutTrailingSpaces = NewLineWidth + dashGlyphWidthVar;
        HyphenationRequested = false;
        LineCursor.pPrevGrec = &grecVar;
        ++LineCursor.GlyphIns;
    }
    return false;
}

// From
// src/ThirdParty_Scaleform/0x00993520_GFxTextDocView_GetCursorPosInLineByOffset.cpp
// FUNCTION: 0x00993520
UPInt GFxTextDocView::GetCursorPosInLineByOffset(UInt lineIndexArg, Float relativeOffsetXArg)
{
    if (lineIndexArg >= LineBuffer.size())
        return GFC_MAX_UPINT;
    GFxTextLineBuffer::Line &lineVar = LineBuffer[lineIndexArg];

    {
        Float xoffInLineVar = relativeOffsetXArg - lineVar.GetOffsetX() + LineBuffer.GetHScrollOffset();
        SInt xoffsetVar = 0;

        GFxTextLineBuffer::GlyphIterator gitVar = lineVar.Begin();
        UInt iVar = 0;
        for (; !gitVar.IsFinished(); ++gitVar)
        {
            const GFxTextLineBuffer::GlyphEntry &geVar = gitVar.GetGlyph();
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

// FUNCTION: 0x009936E0
void GFxTextDocView::ImageSubstitutor::RemoveImageDesc(GFxTextImageDesc *imgDescArg)
{
    for (UPInt iVar = 0, nVar = Elements.size(); iVar < nVar;)
    {
        if (Elements[iVar].pImageDesc == imgDescArg)
            Elements.remove(iVar);
        else
            ++iVar;
    }
}

// FUNCTION: 0x00993770
void GFxParagraphFormatter::InitParagraph(const GFxTextParagraph &aragraphArg)
{
    pParagraph = &aragraphArg;
    pParaFormat = pParagraph->GetFormat();
    GASSERT(pParagraph && pParaFormat);
    LineCursor = GFxLineCursor(pDocView, &aragraphArg);
    StartPoint = HalfPoint = WordWrapPoint = GFxLineCursor();
    LineCursor.FontScaleFactor = pDocView->GetFontScaleFactor();

    if (pDocView->HasEditorKit() && pDocView->GetEditorKit()->HasCompositionString())
    {
#ifndef GFC_NO_IME_SUPPORT
        LineCursor.pComposStr = pDocView->GetEditorKit()->GetCompositionString();
        LineCursor.ComposStrPosition = LineCursor.pComposStr->GetPosition();
        LineCursor.ComposStrLength = LineCursor.pComposStr->GetLength();
#endif
    }

    InitCustomWordWrapping();

    UPInt maxGlyphCountVar = aragraphArg.GetSize() + LineCursor.ComposStrLength;
    if (pParaFormat->IsBullet())
        ++maxGlyphCountVar;
    UInt lineszVar =
        GFxTextLineBuffer::CalcLineSize((UInt)maxGlyphCountVar, (UInt)maxGlyphCountVar * 2, GFxTextLineBuffer::Line32);
    if (lineszVar < sizeof(TempLineBuff))
    {
        pTempLine = reinterpret_cast<GFxTextLineBuffer::Line *>(TempLineBuff);
        pTempLine->SetMemSize(lineszVar);
    }
    else if (pDynLine)
    {
        if (lineszVar >= pDynLine->GetMemSize())
        {
            pDocView->LineBuffer.LineAllocator.FreeLine(pDynLine);
            pDynLine = pDocView->LineBuffer.LineAllocator.AllocLine(lineszVar + GFX_LINE_ALLOC_DELTA,
                                                                    GFxTextLineBuffer::Line32);
        }
        pTempLine = pDynLine;
    }
    else
        pTempLine = pDynLine =
            pDocView->LineBuffer.LineAllocator.AllocLine(lineszVar + GFX_LINE_ALLOC_DELTA, GFxTextLineBuffer::Line32);
    pTempLine->InitLine32();
    pTempLine->ClearInitialized();
    pTempLine->SetNumGlyphs((UInt)maxGlyphCountVar);

    GASSERT(pTempLine);
    pTempLine->SetTextPos(UInt(pDocView->TextPos2GlyphOffset(aragraphArg.GetStartIndex())));

    LineCursor.GlyphIns =
        GFxTextLineBuffer::GlyphInserter(pTempLine->GetGlyphs(), pTempLine->GetNumGlyphs(), pTempLine->GetFormatData());

    ParaHeight = ParaWidth = 0;
    ParaLines = 0;

    DeltaText = 1;
    Pass = 1;
    HyphenationRequested = false;
    RequestedWordWrapPos = 0;
    isSpace = false;
    TextRectWidth = pDocView->GetTextRect().Width();
    TabStopsNum = 0, TabStopsIndex = 0;
}

// FUNCTION: 0x009940B0
GFxTextHighlighter *GFxTextDocView::CreateHighlighterManager()
{
    if (!pHighlight)
        pHighlight = new HighlightDesc;
    return &pHighlight->HighlightManager;
}

// FUNCTION: 0x00994110
GFxTextHighlightDesc *GFxTextDocView::GetSelectionHighlighterDesc()
{
    if (!pHighlight)
        pHighlight = new HighlightDesc;
    return const_cast<const GFxTextDocView *>(this)->GetSelectionHighlighterDesc();
}

// FUNCTION: 0x00994170
void GFxTextDocView::SetSelection(UPInt startPos, UPInt endPos)
{
    BeginSelection = startPos;
    EndSelection = endPos;

    if (!pHighlight)
        pHighlight = new HighlightDesc;
    if (endPos < startPos)
    {
        UPInt t = endPos;
        endPos = startPos;
        startPos = t;
    }
    GFxTextHighlightDesc *pdesc = GetSelectionHighlighterDesc();
    GASSERT(pdesc);

    UPInt newLen = endPos - startPos;
    if (pdesc->StartPos != startPos || pdesc->Length != newLen)
    {
        pdesc->StartPos = startPos;
        pdesc->Length = newLen;

        pHighlight->Invalidate();
    }
}

// FUNCTION: 0x00994200
void GFxTextDocView::SetSelectionBackgroundColor(UInt32 colorArg)
{
    GFxTextHighlightDesc *descVar = GetSelectionHighlighterDesc();
    GASSERT(descVar);
    if (descVar->Info.GetBackgroundColor() != colorArg)
    {
        descVar->Info.SetBackgroundColor(colorArg);
        pHighlight->Invalidate();
    }
}

// FUNCTION: 0x00994250
void GFxTextDocView::SetSelectionTextColor(UInt32 colorArg)
{
    GFxTextHighlightDesc *descVar = GetSelectionHighlighterDesc();
    GASSERT(descVar);
    if (descVar->Info.GetTextColor() != colorArg)
    {
        descVar->Info.SetTextColor(colorArg);
        pHighlight->Invalidate();
    }
}

// FUNCTION: 0x009942A0 std::ghash_set<ghash_node<GPtr<GFxFontHandle>>>::add
template void GFxTextDocView::FontCache::container::add<
    GTL::ghash_node<const GFxTextFormat *, GPtr<GFxFontHandle>, GTL::gidentity_hash<const GFxTextFormat *> > >(
    const GTL::ghash_node<const GFxTextFormat *, GPtr<GFxFontHandle>, GTL::gidentity_hash<const GFxTextFormat *> > &,
    size_t);

// FUNCTION: 0x00994400
GFxTextDocView::~GFxTextDocView()
{
    Close();
    ClearImageSubstitutor();
    delete pHighlight;
}

// FUNCTION: 0x009946C0
GFxParagraphFormatter::GFxParagraphFormatter(GFxTextDocView *docArg, GFxLog *logArg)
    : pDocView(docArg), pParagraph(NULL), pParaFormat(NULL), pTempLine(NULL), FindFontInfo(&FontCache), pDynLine(NULL)
{
    ParaYOffset = 0;
    NextOffsetY = 0;
    NeedRecenterLines = false;
    ForceVerticalCenterAutoSize = false;
    pLog = logArg;
}

// FUNCTION: 0x00994770
GFxParagraphFormatter::~GFxParagraphFormatter()
{
    if (pDynLine)
        pDocView->LineBuffer.LineAllocator.FreeLine(pDynLine);
}

// FUNCTION: 0x009948E0
GFxFontHandle *GFxTextDocView::FindFont(FindFontInfo *pfontInfo)
{
    GASSERT(pfontInfo);
    GASSERT(pfontInfo->pCurrentFormat);

    if (!pfontInfo->pCurrentFont || !pfontInfo->pPrevFormat ||
        !pfontInfo->pCurrentFormat->IsFontSame(*pfontInfo->pPrevFormat))
    {
        GPtr<GFxFontHandle> *pcachedFont =
            (pfontInfo->pFontCache) ? pfontInfo->pFontCache->get(pfontInfo->pCurrentFormat) : NULL;
        if (pcachedFont)
        {
            pfontInfo->pCurrentFont = *pcachedFont;
        }
        else
        {
            if (pfontInfo->pCurrentFormat->IsFontHandleSet())
            {
                pfontInfo->pCurrentFont = pfontInfo->pCurrentFormat->GetFontHandle();
            }
            else
            {
                GFxFontManager *pfontMgr = GetFontManager();
                if (pfontInfo->pCurrentFormat->IsFontListSet())
                {
                    pfontInfo->pCurrentFont = *pfontMgr->CreateFontHandle(
                        pfontInfo->pCurrentFormat->GetFontList().ToCStr(), pfontInfo->pCurrentFormat->IsBold(),
                        pfontInfo->pCurrentFormat->IsItalic(), DoesUseDeviceFont(),
                        !pfontInfo->pCurrentFormat->IsSingleFontNameSet(), NULL);
                }
                if (!pfontInfo->pCurrentFont)
                {
                    if (!(RTFlags & RTFlags_FontErrorDetected) && pLog)
                    {
                        GFxFontManager::FontSearchPathInfo searchInfo(1);
                        GPtr<GFxFontHandle> pfont = *pfontMgr->CreateFontHandle(
                            pfontInfo->pCurrentFormat->GetFontList().ToCStr(), pfontInfo->pCurrentFormat->IsBold(),
                            pfontInfo->pCurrentFormat->IsItalic(), DoesUseDeviceFont(),
                            !pfontInfo->pCurrentFormat->IsSingleFontNameSet(), &searchInfo);
                        GFxString path = (pDocumentListener) ? pDocumentListener->GetCharacterPath() : GFxString();
                        pLog->LogError("Missing font \"%s\" in \"%s\". Search log:\n%s",
                                       pfontInfo->pCurrentFormat->GetFontList().ToCStr(), path.ToCStr(),
                                       searchInfo.Info.ToCStr());
                        RTFlags |= RTFlags_FontErrorDetected;
                    }
                    pfontInfo->pCurrentFont = *FUN_0099E950(pfontMgr);
                }
            }

            if (pfontInfo->pFontCache)
                pfontInfo->pFontCache->set(pfontInfo->pCurrentFormat, pfontInfo->pCurrentFont);
        }
    }

    pfontInfo->pPrevFormat = pfontInfo->pCurrentFormat;
    return pfontInfo->pCurrentFont;
}

// FUNCTION: 0x00995980
void GFxTextDocView::Format()
{
    GFxStyledText *styledTextVar = GetStyledText();

    UInt oldMaxHScrollVar = GetMaxHScrollValue();
    UInt oldMaxVScrollVar = GetMaxVScrollValue();

    if (GetTextAutoSize() != TAS_None)
        SetCompleteReformatReq();

    GFxStyledText::ParagraphsIterator araIterVar = styledTextVar->GetParagraphIterator();
    GFxTextLineBuffer::Iterator linesItVar = LineBuffer.Begin();

    GFxParagraphFormatter formatterVar(this, pLog);
    SInt textWidthVar = 0, textHeightVar = 0;

    while (!araIterVar.IsFinished())
    {
        const GFxTextParagraph *paraVar = *araIterVar;
        GASSERT(paraVar);
        if (!linesItVar.IsFinished())
        {
            GFxTextLineBuffer::Line &curLineVar = *linesItVar;

            if (!IsCompleteReformatReq() && paraVar->GetId() == curLineVar.GetParagraphId() &&
                paraVar->GetModCounter() == curLineVar.GetParagraphModId())
            {

                UPInt osVar = TextPos2GlyphOffset(paraVar->GetStartIndex());
                for (; !linesItVar.IsFinished(); ++linesItVar)
                {
                    GFxTextLineBuffer::Line &curLineVar = *linesItVar;
                    if (paraVar->GetId() != curLineVar.GetParagraphId())
                        break;
                    curLineVar.SetTextPos((UInt)osVar);
                    SInt oldXVar = (SInt)curLineVar.GetOffsetX();
                    SInt oldYVar = (SInt)curLineVar.GetOffsetY();

                    osVar += curLineVar.GetTextLength();
                    curLineVar.SetOffsetY(formatterVar.NextOffsetY);

                    textWidthVar = GTL::gmax(textWidthVar, curLineVar.GetWidth());

                    if (paraVar->GetLength() != 0 || (HasEditorKit() && !GetEditorKit()->IsReadOnly()))
                        textHeightVar = SInt(formatterVar.NextOffsetY + curLineVar.GetHeight());

                    formatterVar.NextOffsetY += curLineVar.GetHeight() + curLineVar.GetLeading();

                    if (IsAutoSizeX())
                    {
                        switch (curLineVar.GetAlignment())
                        {
                        case GFxTextLineBuffer::Line::Align_Right:
                            curLineVar.SetOffsetX(GTL::gmax(0.f, GetTextRect().Width() - curLineVar.GetWidth()));

                            formatterVar.NeedRecenterLines = true;
                            break;
                        case GFxTextLineBuffer::Line::Align_Center:
                            curLineVar.SetOffsetX(
                                GTL::gmax(0.f, GetTextRect().Width() / 2 - curLineVar.GetWidth() / 2));

                            formatterVar.NeedRecenterLines = true;
                            break;

                        default:
                            break;
                        }
                    }
                    if (oldXVar != (SInt)curLineVar.GetOffsetX() || oldYVar != (SInt)curLineVar.GetOffsetY())
                        LineBuffer.InvalidateCache();
                }
                ++araIterVar;
                continue;
            }
            else
            {
                bool araWasRemovedVar = (curLineVar.GetTextPos() == ~0u);

                if (araWasRemovedVar)
                {
                    UInt lVar = 0;
                    UInt32 araIdVar = curLineVar.GetParagraphId();
                    for (GFxTextLineBuffer::Iterator itVar = linesItVar; !itVar.IsFinished(); ++lVar, ++itVar)
                    {
                        GFxTextLineBuffer::Line &curLineVar = *itVar;
                        if (curLineVar.GetParagraphId() != araIdVar)
                            break;
                    }
                    if (lVar > 0)
                    {
                        linesItVar.Remove(lVar);
                        LineBuffer.InvalidateCache();
                    }

                    continue;
                }
                else if ((paraVar->GetId() == curLineVar.GetParagraphId() &&
                          paraVar->GetModCounter() != curLineVar.GetParagraphModId()))
                {

                    UInt lVar = 0;
                    for (GFxTextLineBuffer::Iterator itVar = linesItVar; !itVar.IsFinished(); ++lVar, ++itVar)
                    {
                        GFxTextLineBuffer::Line &curLineVar = *itVar;
                        if (curLineVar.GetParagraphId() != paraVar->GetId())
                            break;
                    }
                    linesItVar.Remove(lVar);
                    LineBuffer.InvalidateCache();
                }
            }
        }

        formatterVar.pLinesIter = &linesItVar;
        formatterVar.ParaYOffset = formatterVar.NextOffsetY;
        formatterVar.Format(*paraVar);
        LineBuffer.InvalidateCache();

        textWidthVar = GTL::gmax(textWidthVar, formatterVar.ParaWidth);

        if (paraVar->GetLength() != 0 || (HasEditorKit() && !GetEditorKit()->IsReadOnly()))
            textHeightVar = SInt(formatterVar.ParaYOffset + formatterVar.ParaHeight);

        ++araIterVar;
    }

    if (!linesItVar.IsFinished())
    {
        linesItVar.Remove(LineBuffer.size() - linesItVar.GetIndex());
        LineBuffer.InvalidateCache();
    }

    GASSERT(textWidthVar >= 0 && textHeightVar >= 0);
    TextWidth = (UInt32)textWidthVar;
    TextHeight = (UInt32)textHeightVar;

    ++FormatCounter;

    ClearReformatReq();

    bool valignAppliedVar = false;
    ViewVAlignment valignVar = GetVAlignment();
    if (IsAutoSizeX() || IsAutoSizeY() || formatterVar.ForceVerticalCenterAutoSize)
    {
        GRectF newViewRectVar = ViewRect;
        if (IsAutoSizeX())
        {
            Float newWVar = TextWidth + GFX_TEXT_GUTTER * 2;

            switch (GetAlignment())
            {
            case Align_Center:
                newViewRectVar.Left += newViewRectVar.Width() / 2 - newWVar / 2;
                break;
            case Align_Right:
                newViewRectVar.Left = newViewRectVar.Right - newWVar;
                break;

            default:
                break;
            }
            newViewRectVar.SetWidth(newWVar);
        }

        if (IsAutoSizeY() || formatterVar.ForceVerticalCenterAutoSize)
        {
            Float newHVar = TextHeight + GFX_TEXT_GUTTER * 2;
            if ((valignVar == VAlign_None && formatterVar.ForceVerticalCenterAutoSize) || valignVar == VAlign_Center)
            {
                newViewRectVar.Top += newViewRectVar.Height() / 2 - newHVar / 2;
            }
            else if (valignVar == VAlign_Bottom)
            {
                newViewRectVar.Top = newViewRectVar.Bottom - newHVar;
            }
            newViewRectVar.SetHeight(newHVar);
            valignAppliedVar = true;
        }

        if (newViewRectVar != ViewRect)
        {
            SetViewRect(newViewRectVar, UseInternally);
        }
    }

    ViewTextAutoSize tasVar;
    if ((tasVar = GetTextAutoSize()) != TAS_None)
    {
        GRectF maxTextRectVar = ViewRect;
        maxTextRectVar.Contract(GFX_TEXT_GUTTER);

        if (!IsMultiline() && valignVar == VAlign_None)
        {

            valignVar = VAlign_Center;
        }
        Float scaleVar = 1.f;
        Float hscaleVar = 1.f, vscaleVar = 1.f;
        if (tasVar == TAS_Shrink)
        {

            if (textWidthVar > maxTextRectVar.Width())
            {
                hscaleVar = maxTextRectVar.Width() / textWidthVar;
            }
            if (textHeightVar > maxTextRectVar.Height())
            {
                vscaleVar = maxTextRectVar.Height() / textHeightVar;
            }
            scaleVar = GTL::gmin(vscaleVar, hscaleVar);
        }
        else if (tasVar == TAS_Fit)
        {

            hscaleVar = maxTextRectVar.Width() / textWidthVar;
            vscaleVar = maxTextRectVar.Height() / textHeightVar;
            scaleVar = GTL::gmin(vscaleVar, hscaleVar);
        }
        if (scaleVar != 1.f)
        {

            SInt minLineHVar = LineBuffer.GetMinLineHeight();
            if (minLineHVar > 0)
            {
                Float fmlhVar = Float(minLineHVar);
                if (fmlhVar * scaleVar < GFX_MIN_LINE_HEIGHT_FOR_AUTOSIZE)
                    scaleVar = GFX_MIN_LINE_HEIGHT_FOR_AUTOSIZE / fmlhVar;
            }
            TextWidth = (UInt32)(textWidthVar * scaleVar);
            TextHeight = (UInt32)(textHeightVar * scaleVar);
            LineBuffer.Scale(scaleVar);
        }
    }

    if (!valignAppliedVar && valignVar != VAlign_None && !IsAutoSizeY())
    {
        GRectF maxTextRectVar = ViewRect;
        maxTextRectVar.Contract(GFX_TEXT_GUTTER);

        GRectF newTextRectVar = GetTextRect();
        Float textHeightVar = Float(TextHeight);
        if (textHeightVar < maxTextRectVar.Height())
        {
            switch (valignVar)
            {
            case VAlign_Center:
                newTextRectVar.Top = maxTextRectVar.Height() / 2 - textHeightVar / 2;
                break;
            case VAlign_Bottom:
                newTextRectVar.Top = maxTextRectVar.Bottom - textHeightVar;
                break;
            default:
                break;
            }
            LineBuffer.SetVisibleRect(newTextRectVar);
        }
        else
        {
            LineBuffer.SetVisibleRect(maxTextRectVar);
        }
    }

    if (formatterVar.NeedRecenterLines)
    {

        GFxTextLineBuffer::Iterator linesItVar = LineBuffer.Begin();
        for (; !linesItVar.IsFinished(); ++linesItVar)
        {
            GFxTextLineBuffer::Line &curLineVar = *linesItVar;
            switch (curLineVar.GetAlignment())
            {
            case GFxTextLineBuffer::Line::Align_Right:
                curLineVar.SetOffsetX(GTL::gmax(0.f, GetTextRect().Width() - curLineVar.GetWidth()));
                break;
            case GFxTextLineBuffer::Line::Align_Center:
                curLineVar.SetOffsetX(GTL::gmax(0.f, GetTextRect().Width() / 2 - curLineVar.GetWidth() / 2));
                break;

            default:
                break;
            }
        }
    }

    GASSERT(!IsReformatReq());

    UInt maxHScrollVar = GetMaxHScroll();
    bool needOnScrollerVar = false;
    if (GetHScrollOffsetValue() > maxHScrollVar)
    {
        SetHScrollOffset(maxHScrollVar);
    }
    else if (maxHScrollVar != oldMaxHScrollVar)
    {
        needOnScrollerVar = true;
    }
    UInt maxVScrollVar = GetMaxVScroll();
    if (GetVScrollOffsetValue() > maxVScrollVar)
    {
        SetVScrollOffset(maxVScrollVar);
    }
    else if (maxVScrollVar != oldMaxVScrollVar)
    {
        needOnScrollerVar = true;
    }
    if (pDocumentListener)
    {
        if (needOnScrollerVar && pDocumentListener->DoesHandleOnMaxScrollChanged())
            pDocumentListener->View_OnMaxScrollChanged(*this);
        if (pDocumentListener->DoesHandleOnViewChanged())
            pDocumentListener->View_OnChanged(*this);
    }

    GASSERT(!IsReformatReq());
    LineBuffer.CheckIntegrity();

    if (pHighlight)
    {
        pHighlight->HighlightManager.UpdateGlyphIndices((HasEditorKit()) ? GetEditorKit()->GetCompositionString()
                                                                         : NULL);
    }
}

// FUNCTION: 0x009965E0
UInt GFxTextDocView::GetHScrollOffset()
{

    if (IsReformatReq())
    {
        Format();
        ClearReformatReq();
    }
    return GetHScrollOffsetValue();
}

// FUNCTION: 0x00996600
UInt GFxTextDocView::GetVScrollOffset()
{

    if (IsReformatReq())
    {
        Format();
        ClearReformatReq();
    }
    return GetVScrollOffsetValue();
}

// FUNCTION: 0x00996620
Float GFxTextDocView::GetTextWidth()
{

    if (IsReformatReq())
    {
        Format();
        ClearReformatReq();
    }
    if (TextWidth > 0)
        return Float(TextWidth);
    return 0;
}

// FUNCTION: 0x00996660
Float GFxTextDocView::GetTextHeight()
{

    if (IsReformatReq())
    {
        Format();
        ClearReformatReq();
    }
    if (TextHeight > 0)
        return Float(TextHeight);
    return 0;
}

// FUNCTION: 0x009966A0
UInt GFxTextDocView::GetLinesCount()
{

    if (IsReformatReq())
    {
        Format();
        ClearReformatReq();
    }
    return LineBuffer.size();
}

// FUNCTION: 0x009966C0
bool GFxTextDocView::ForceReformat()
{
    if (IsReformatReq())
    {
        Format();
        ClearReformatReq();
        return true;
    }
    return false;
}

// FUNCTION: 0x009966E0
const GRectF &GFxTextDocView::GetViewRect()
{
    ForceReformat();
    return ViewRect;
}

// FUNCTION: 0x009968A0
UPInt GFxTextDocView::GetCursorPosInLine(UInt lineIndexArg, Float xArg)
{
    if (lineIndexArg >= LineBuffer.size())
        return GFC_MAX_UPINT;
    ForceReformat();

    return GetCursorPosInLineByOffset(lineIndexArg, xArg);
}

// FUNCTION: 0x009968D0
UPInt GFxTextDocView::GetCursorPosAtPoint(Float xArg, Float yArg)
{
    ForceReformat();
    xArg -= LineBuffer.Geom.VisibleRect.Left - ViewRect.Left;
    yArg -= LineBuffer.Geom.VisibleRect.Top - ViewRect.Top;
    GFxTextLineBuffer::Iterator itVar = LineBuffer.FindLineAtYOffset(yArg + LineBuffer.GetVScrollOffsetInTwips());
    if (itVar.IsFinished())
    {
        if (yArg <= 0)
            itVar = LineBuffer.Begin();
        else

            itVar = LineBuffer.Begin() + LineBuffer.size() - 1;
    }
    if (!itVar.IsFinished())
    {
        return GetCursorPosInLineByOffset(itVar.GetIndex(), xArg);
    }
    return (LineBuffer.size() == 0) ? 0 : GFC_MAX_UPINT;
}

// From src/ThirdParty_Scaleform/0x009969D0_GFxTextDocView_IsUrlAtPoint.cpp
// FUNCTION: 0x009969D0
bool GFxTextDocView::IsUrlAtPoint(Float xArg, Float yArg, GRange *urlPosRangeArg)
{
    ForceReformat();
    xArg -= LineBuffer.Geom.VisibleRect.Left - ViewRect.Left;
    yArg -= LineBuffer.Geom.VisibleRect.Top - ViewRect.Top;
    GFxTextLineBuffer::Iterator itVar = LineBuffer.FindLineAtYOffset(yArg + LineBuffer.GetVScrollOffsetInTwips());
    bool rvVar = false;
    if (!itVar.IsFinished())
    {
        GFxTextLineBuffer::Line &lineVar = *itVar;

        Float lineOffXVar = lineVar.GetOffsetX();
        if (xArg >= lineOffXVar && xArg <= lineOffXVar + Float(lineVar.GetWidth()))
        {
            Float xoffInLineVar = xArg - lineOffXVar + LineBuffer.GetHScrollOffset();
            SInt xoffsetVar = 0;

            GFxTextLineBuffer::GlyphIterator gitVar = lineVar.Begin();
            UInt iVar = 0;
            for (; !gitVar.IsFinished(); ++gitVar)
            {
                const GFxTextLineBuffer::GlyphEntry &geVar = gitVar.GetGlyph();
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
                GFxStyledText::ParagraphsIterator araIterVar =
                    pDocument->GetParagraphByIndex(osInDocVar, &indexInParaVar);
                if (!araIterVar.IsFinished())
                {
                    GFxTextParagraph *paraVar = *araIterVar;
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

// FUNCTION: 0x00996D50
UInt GFxTextDocView::GetLineIndexAtPoint(Float xArg, Float yArg)
{
    GUNUSED(xArg);
    ForceReformat();
    GFxTextLineBuffer::Iterator itVar = LineBuffer.FindLineAtYOffset(yArg + LineBuffer.GetVScrollOffsetInTwips());
    if (!itVar.IsFinished())
    {
        return itVar.GetIndex();
    }
    return ~0u;
}

// FUNCTION: 0x00996DC0
UInt GFxTextDocView::GetLineIndexOfChar(UPInt indexOfCharArg)
{
    ForceReformat();
    GFxTextLineBuffer::Iterator itVar = LineBuffer.FindLineByTextPos(indexOfCharArg);
    if (!itVar.IsFinished())
    {
        return itVar.GetIndex();
    }
    return ~0u;
}

// FUNCTION: 0x00996E00
UPInt GFxTextDocView::GetLineOffset(UInt lineIndexArg)
{
    ForceReformat();
    GFxTextLineBuffer::Iterator itVar = LineBuffer.Begin() + lineIndexArg;
    if (!itVar.IsFinished())
    {
        return itVar->GetTextPos();
    }
    return GFC_MAX_UPINT;
}

// FUNCTION: 0x00996E50
UPInt GFxTextDocView::GetLineLength(UInt lineIndexArg, bool *hasNewLineArg)
{
    ForceReformat();
    GFxTextLineBuffer::Iterator itVar = LineBuffer.Begin() + lineIndexArg;
    if (!itVar.IsFinished())
    {
        if (hasNewLineArg)
            *hasNewLineArg = itVar->HasNewLine();
        return itVar->GetTextLength();
    }
    if (hasNewLineArg)
        *hasNewLineArg = false;
    return GFC_MAX_UPINT;
}

// FUNCTION: 0x00996EC0
const wchar_t *GFxTextDocView::GetLineText(UInt lineIndexArg, UPInt *lenArg)
{
    if (!lenArg)
        return NULL;
    ForceReformat();
    GFxTextLineBuffer::Iterator itVar = LineBuffer.Begin() + lineIndexArg;
    if (!itVar.IsFinished())
    {
        UInt osVar = itVar->GetTextPos();
        UPInt indexInParaVar = 0;
        GFxStyledText::ParagraphsIterator itPtrVar = pDocument->GetParagraphByIndex(osVar, &indexInParaVar);
        if (!itPtrVar.IsFinished())
        {
            *lenArg = itVar->GetTextLength();
            return itPtrVar->GetPtr()->GetText() + indexInParaVar;
        }
    }
    return NULL;
}

// FUNCTION: 0x00996F90
bool GFxTextDocView::GetLineMetrics(UInt lineIndexArg, GFxTextDocView::LineMetrics *metricsArg)
{
    if (!metricsArg)
        return false;
    ForceReformat();
    GFxTextLineBuffer::Iterator itVar = LineBuffer.Begin() + lineIndexArg;
    if (!itVar.IsFinished())
    {
        GFxTextLineBuffer::Line &lineVar = *itVar;
        metricsArg->Ascent = (UInt)lineVar.GetAscent();
        metricsArg->Descent = (UInt)lineVar.GetDescent();
        metricsArg->Width = (UInt)lineVar.GetWidth();
        metricsArg->Height = (UInt)lineVar.GetHeight();
        metricsArg->Leading = lineVar.GetLeading();
        metricsArg->FirstCharXOff = (SInt)lineVar.GetOffsetX();
        return true;
    }
    return false;
}

// From src/ThirdParty_Scaleform/0x009970C0_GFxTextDocView_GetCharBoundaries.cpp
// FUNCTION: 0x009970C0
bool GFxTextDocView::GetCharBoundaries(GRectF *pCharRectArg, UPInt indexOfCharArg)
{
    GASSERT(pCharRectArg);
    if (!pCharRectArg || indexOfCharArg >= pDocument->GetLength())
        return false;
    ForceReformat();

    GFxTextLineBuffer::Iterator itVar = LineBuffer.FindLineByTextPos(indexOfCharArg);
    bool rvVar = false;
    if (!itVar.IsFinished())
    {
        GFxTextLineBuffer::Line &lineVar = *itVar;
        UPInt indexInLineVar = indexOfCharArg - lineVar.GetTextPos();
        GFxTextLineBuffer::GlyphIterator gitVar = lineVar.Begin();
        SInt advanceVar = 0;
        for (UInt iVar = 0; !gitVar.IsFinished(); ++gitVar, ++iVar)
        {
            const GFxTextLineBuffer::GlyphEntry &glyphVar = gitVar.GetGlyph();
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

// FUNCTION: 0x009975E0
UInt GFxTextDocView::GetBottomVScroll()
{
    ForceReformat();
    GFxTextLineBuffer::Iterator itVar = LineBuffer.BeginVisible(-Float(LineBuffer.GetVScrollOffsetInTwips()));
    UInt indexVar = 0;
    for (; itVar.IsVisible(); ++itVar)
    {
        indexVar = itVar.GetIndex();
    }
    return indexVar;
}

// FUNCTION: 0x00998420
void GFxTextDocView::Display(GFxDisplayContext &contextArg, const Matrix &matArg, const Cxform &cxArg,
                             bool nextFrameArg)
{
    if (IsReformatReq())
    {
        Format();
    }

    GFxTextFieldParam aramVar;
    aramVar.LoadFromTextFilter(Filter);

    if (IsAAForReadability())
    {
        aramVar.TextParam.SetOptRead(true);
        aramVar.ShadowParam.SetOptRead(true);
    }
    if (IsAutoFit())
    {
        aramVar.TextParam.SetAutoFit(true);
        aramVar.ShadowParam.SetAutoFit(true);
    }
    if (pHighlight)
    {
        pHighlight->DrawBackground(*this, contextArg, matArg, cxArg);
        LineBuffer.Display(contextArg, matArg, cxArg, nextFrameArg, aramVar, &pHighlight->HighlightManager);
    }
    else
    {
        LineBuffer.Display(contextArg, matArg, cxArg, nextFrameArg, aramVar);
    }
}

// FUNCTION: 0x00998530
GFxTextDocView::GFxTextDocView(GFxTextAllocator *allocatorVar, GFxFontManager *fontMgrArg, GFxLog *logArg)
    : pFontManager(fontMgrArg), pHighlight(NULL), pLog(logArg)
{
    pDocument = *new DocumentText(this, allocatorVar);
    FormatCounter = 1;
    BeginSelection = EndSelection = GFC_MAX_UPINT;
    SetAlignment(Align_Left);
    SetVAlignment(VAlign_None);
    SetTextAutoSize(TAS_None);
    Flags = RTFlags = 0;
    ViewRect.Clear();
    pImageSubstitutor = NULL;
    SetFontScaleFactor(1);
    MaxLength = 0;

    SetAutoFit();
    SetDefaultShadow();
    TextWidth = TextHeight = 0;
}

// FUNCTION: 0x00920660 GFxTextDocView::RemoveText

// FUNCTION: 0x00979560 std::garray_base<GFxTextHighlightDesc,std::garray<GFxTextHighlightDesc> >::reserve
// FUNCTION: 0x00990990 GFxTextLineBuffer::IsLineVisible
// FUNCTION: 0x009909F0 GFxTextParagraphFormat::IsCenterAlignment
// FUNCTION: 0x00990BD0 AlignTwipsToPixel<float>
// FUNCTION: 0x00990BE0 RoundTwips<float>
// FUNCTION: 0x00990C10 PixelsToTwips<unsigned short>
// FUNCTION: 0x00990CD0 GFxTextDocView::SetDefaultShadow
// FUNCTION: 0x00990D40 GFxTextEditorKit::HasCompositionString
// FUNCTION: 0x00991160 GFxFontManager::FontSearchPathInfo::~FontSearchPathInfo
// FUNCTION: 0x00991630 std::find_insertion_index_in_sorted_primitive_array<GFxImageSubstCmp::Comparator,std::garray<GFxTextDocView::ImageSubstitutor::Element>,GFxImageSubstCmp::Comparable>
// FUNCTION: 0x009916E0 std::find_index_in_sorted_primitive_array<GFxImageSubstCmp::Comparator,std::garray<GFxTextDocView::ImageSubstitutor::Element>,GFxImageSubstCmp::Comparable>
// FUNCTION: 0x00991A30 std::garray<GFxTextHighlightDesc>::resize_impl
// FUNCTION: 0x00991AE0 std::find_insertion_index_in_sorted_array<GFxImageSubstCmp::Comparator,std::garray<GFxTextDocView::ImageSubstitutor::Element>,GFxImageSubstCmp::Comparable>
// FUNCTION: 0x00991B00 std::find_index_in_sorted_array<GFxImageSubstCmp::Comparator,std::garray<GFxTextDocView::ImageSubstitutor::Element>,GFxImageSubstCmp::Comparable>
// FUNCTION: 0x00991DA0 std::ghash_node<GFxTextFormat const *,GPtr<GFxFontHandle>,std::gidentity_hash<GFxTextFormat const *> >::operator=
// FUNCTION: 0x00992280 GFxLineCursor::~GFxLineCursor
// FUNCTION: 0x009922D0 GFxLineCursor::operator=
// FUNCTION: 0x00993B80 GFxTextDocView::HighlightDesc::~HighlightDesc
// FUNCTION: 0x00993D90 GFxLineCursor::operator*
// FUNCTION: 0x00993F00 GFxParagraphFormatter::CheckWordWrap
// FUNCTION: 0x00994650 std::ghash_set<std::ghash_node<GFxTextFormat const *,GPtr<GFxFontHandle>,std::gidentity_hash<GFxTextFormat const *> >,std::ghash_node<GFxTextFormat const *,GPtr<GFxFontHandle>,std::gidentity_hash<GFxTextFormat const *> >::node_hashf,std::ghash_node<GFxTextFormat const *,GPtr<GFxFontHandle>,std::gidentity_hash<GFxTextFormat const *> >::node_althashf,std::ghashset_entry<std::ghash_node<GFxTextFormat const *,GPtr<GFxFontHandle>,std::gidentity_hash<GFxTextFormat const *> >,std::ghash_node<GFxTextFormat const *,GPtr<GFxFontHandle>,std::gidentity_hash<GFxTextFormat const *> >::node_hashf> >::set<std::ghash_node<GFxTextFormat const *,GPtr<GFxFontHandle>,std::gidentity_hash<GFxTextFormat const *> >::node_ref>
// FUNCTION: 0x009966F0 GFxTextDocView::GetCharIndexAtPoint

// FUNCTION: 0x00990ED0 GFxTextDocView::ParseHtml
