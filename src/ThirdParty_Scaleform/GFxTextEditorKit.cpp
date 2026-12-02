// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR /DWIN32 /DNDEBUG /D_WINDOWS
#include "gfx/Text/GFxTextEditorKit.h"

#define GFX_CLAUSE_HIGHLIGHTING_INDEX (GFX_TOPMOST_HIGHLIGHTING_INDEX - 2)

UPInt GFxTextEditorKit::GetCursorPos() const
{
    return CursorPos;
}

UPInt GFxTextEditorKit::PasteFromClipboard(UPInt startPosArg, UPInt endPosArg, bool useRichClipboardArg)
{
    UPInt newPosVar = GFC_MAX_UPINT;
    if (!IsReadOnly() && pClipboard)
    {
        if (endPosArg < startPosArg)
        {
            UPInt tVar = endPosArg;
            endPosArg = startPosArg;
            startPosArg = tVar;
        }

        if (useRichClipboardArg && pClipboard->ContainsRichText())
        {

            GPtr<GFxStyledText> strVar = pClipboard->GetStyledText();
            if (strVar && strVar->GetLength() > 0)
            {
                ClearShiftPressed();
                if (startPosArg == endPosArg)
                {
                    GFxTextDocView::InsertStyledTextCommand cmdVar(startPosArg, strVar);
                    UPInt lenVar = pDocView->EditCommand(GFxTextDocView::Cmd_InsertStyledText, &cmdVar);
                    newPosVar = startPosArg + lenVar;
                }
                else
                {

                    GFxTextDocView::ReplaceTextByStyledTextCommand cmdVar(startPosArg, endPosArg, strVar);
                    UPInt lenVar = pDocView->EditCommand(GFxTextDocView::Cmd_ReplaceTextByStyledText, &cmdVar);
                    newPosVar = startPosArg + lenVar;
                }
            }
        }
        else
        {

            const GFxWStringBuffer &strPtrVar = pClipboard->GetText();
            if (strPtrVar.GetLength() > 0)
            {
                ClearShiftPressed();
                if (startPosArg == endPosArg)
                {
                    GFxTextDocView::InsertPlainTextCommand cmdVar(startPosArg, strPtrVar.ToWStr(),
                                                                  strPtrVar.GetLength());
                    UPInt lenVar = pDocView->EditCommand(GFxTextDocView::Cmd_InsertPlainText, &cmdVar);
                    newPosVar = startPosArg + lenVar;
                }
                else
                {

                    GFxTextDocView::ReplaceTextByPlainTextCommand cmdVar(startPosArg, endPosArg, strPtrVar.ToWStr(),
                                                                         strPtrVar.GetLength());
                    UPInt lenVar = pDocView->EditCommand(GFxTextDocView::Cmd_ReplaceTextByPlainText, &cmdVar);
                    newPosVar = startPosArg + lenVar;
                }
            }
        }
    }
    return newPosVar;
}

#ifndef GFC_NO_IME_SUPPORT
GFxTextCompositionString *GFxTextEditorKit::CreateCompositionString()
{
    pComposStr = *new GFxTextCompositionString(this);
    return pComposStr;
}

#endif

UPInt GFxTextEditorKit::TextPos2GlyphPos(UPInt textPosArg)
{
#ifndef GFC_NO_IME_SUPPORT
    if (HasCompositionString())
    {
        if (textPosArg >= pComposStr->GetPosition())
        {
            return textPosArg + pComposStr->GetLength();
        }
    }
#endif
    return textPosArg;
}

UPInt GFxTextEditorKit::GlyphPos2TextPos(UPInt glyphPosArg)
{
#ifndef GFC_NO_IME_SUPPORT
    if (HasCompositionString())
    {
        if (glyphPosArg <= pComposStr->GetPosition())
            return glyphPosArg;
        if (glyphPosArg >= pComposStr->GetPosition() + pComposStr->GetLength())
        {
            return glyphPosArg - pComposStr->GetLength();
        }
        else
            return pComposStr->GetPosition();
    }
#endif
    return glyphPosArg;
}

#if 0

GFxTextCompositionString::GFxTextCompositionString(GFxTextEditorKit* peditorKit) :
pEditorKit(peditorKit), pAllocator(pEditorKit->GetDocument()->GetAllocator()),
String(peditorKit->GetDocument()->GetAllocator()),
CursorPos(0), HasHighlightingFlag(false), HighlightIdsUsed(0)
{
    GFxTextFormat fmt;
    const GFxTextFormat* pdefFmt = peditorKit->GetDocument()->GetDefaultTextFormat();
    if (!pdefFmt)
    pdefFmt = &fmt;
    pDefaultFormat = *GetAllocator()->AllocateTextFormat(*pdefFmt);

    String.AppendTermNull(GetAllocator(), pDefaultFormat);

    GFxTextHighlighter* phighlighter = pEditorKit->GetDocument()->CreateHighlighterManager();
    GASSERT(phighlighter);
    for (UPInt i = 0; i < sizeof(HighlightIds)/sizeof(HighlightIds[0]); i++)
    {
        GFxTextHighlightDesc* pdesc;
        GFxTextHighlightDesc desc;
        desc.StartPos = 0;
        desc.Offset = 0;
        desc.Length = 0;
        pdesc = phighlighter->CreateNewHighlighter(&desc);
        GASSERT(pdesc);
        HighlightIds[i] = pdesc->Id;
    }

    Styles = GetDefaultStyles();
}

GFxTextCompositionString::~GFxTextCompositionString()
{
    GFxTextHighlighter* phighlighter = pEditorKit->GetDocument()->CreateHighlighterManager();
    GASSERT(phighlighter);
    for (UPInt i = 0; i < sizeof(HighlightIds)/sizeof(HighlightIds[0]); i++)
    {
        phighlighter->FreeHighlighter(HighlightIds[i]);
    }
    String.FreeText(GetAllocator());
}

GFxTextIMEStyle GFxTextCompositionString::GetDefaultStyles()
{
    GFxTextIMEStyle styles;
    styles.SetElement(GFxTextIMEStyle::SC_CompositionSegment,
    GFxTextHighlightInfo(GFxTextHighlightInfo::Underline_Dotted));
    styles.SetElement(GFxTextIMEStyle::SC_ClauseSegment,
    GFxTextHighlightInfo(GFxTextHighlightInfo::Underline_Thick));
    styles.SetElement(GFxTextIMEStyle::SC_ConvertedSegment,
    GFxTextHighlightInfo(GFxTextHighlightInfo::Underline_Single));
    GFxTextHighlightInfo plainfo;
    plainfo.SetBackgroundColor(GFX_ACTIVE_SEL_BKCOLOR);
    plainfo.SetTextColor(GFX_ACTIVE_SEL_TEXTCOLOR);
    styles.SetElement(GFxTextIMEStyle::SC_PhraseLengthAdj, plainfo);
    GFxTextHighlightInfo lcsinfo(GFxTextHighlightInfo::Underline_Single);
    lcsinfo.SetUnderlineColor(GColor(0,255,0));
    styles.SetElement(GFxTextIMEStyle::SC_LowConfSegment, lcsinfo);
    return styles;
}

GFxTextParagraph* GFxTextCompositionString::GetSourceParagraph()
{
    UPInt pos = GetPosition();
    GFxStyledText::ParagraphsIterator it =
    pEditorKit->GetDocument()->GetStyledText()->GetParagraphByIndex(pos, NULL);
    if (!it.IsFinished())
    return *it;
    return NULL;
}

void GFxTextCompositionString::Reformat()
{
    GFxTextParagraph* ppara = GetSourceParagraph();
    if (ppara)
    {
        ppara->MarkToReformat();
        pEditorKit->GetDocument()->SetReformatReq();
    }
}

void GFxTextCompositionString::SetText(const wchar_t* pwstr, UPInt nchars)
{
    ClearHighlighting();
    String.Clear();
    String.SetText(GetAllocator(), pwstr, nchars);
    String.SetTextFormat(GetAllocator(), *pDefaultFormat, 0, String.GetSize());
    String.AppendTermNull(GetAllocator(), pDefaultFormat);

    String.CheckIntegrity();
    Reformat();
}

void GFxTextCompositionString::SetPosition(UPInt pos)
{
    String.SetStartIndex(pos);

    Reformat();
}

void GFxTextCompositionString::SetCursorPosition(UPInt pos)
{
    CursorPos = pos;
    pEditorKit->CursorRect.Invalidate();
    pEditorKit->ResetBlink(1);
    pEditorKit->ScrollToPosition(GetPosition() + CursorPos, false, pEditorKit->IsWideCursor());
}

void GFxTextCompositionString::HighlightText(UPInt pos, UPInt len, GFxTextIMEStyle::Category styleCategory)
{
    HasHighlightingFlag = true;
    GASSERT(HighlightIdsUsed < sizeof(HighlightIds)/sizeof(HighlightIds[0]));
    if (HighlightIdsUsed < sizeof(HighlightIds)/sizeof(HighlightIds[0]))
    {
        GFxTextHighlighter* phighlighter = pEditorKit->GetDocument()->CreateHighlighterManager();
        GASSERT(phighlighter);
        GFxTextHighlightDesc* pdesc = phighlighter->GetHighlighterPtr(HighlightIds[HighlightIdsUsed++]);
        GASSERT(pdesc);
        pdesc->StartPos = GetPosition();
        pdesc->Offset = pos;
        pdesc->Length = len;
        pdesc->Info = Styles.GetElement(styleCategory);
        pEditorKit->GetDocument()->UpdateHighlight(*pdesc);

        if (len > 0)
        {
            pEditorKit->ScrollToPosition(GetPosition() + pos + len, false, pEditorKit->IsWideCursor());
            pEditorKit->ScrollToPosition(GetPosition() + pos, false, pEditorKit->IsWideCursor());
        }
        String.CheckIntegrity();
    }
}

void GFxTextCompositionString::UseStyles(const GFxTextIMEStyle& styles)
{
    Styles.Unite(styles);
}

void GFxTextCompositionString::ClearHighlighting()
{
    HasHighlightingFlag = false;

    GFxTextHighlighter* phighlighter = pEditorKit->GetDocument()->CreateHighlighterManager();
    GASSERT(phighlighter);
    for (UPInt i = 0; i < HighlightIdsUsed; i++)
    {
        GFxTextHighlightDesc* pdesc = phighlighter->GetHighlighterPtr(HighlightIds[i]);
        GASSERT(pdesc);
        pdesc->StartPos = 0;
        pdesc->Length = 0;
        pEditorKit->GetDocument()->UpdateHighlight(*pdesc);
    }
    HighlightIdsUsed = 0;
}
#endif

#ifndef GFC_NO_IME_SUPPORT

GFxTextCompositionString::GFxTextCompositionString(GFxTextEditorKit *peditorKit)
    : pEditorKit(peditorKit), pAllocator(pEditorKit->GetDocument()->GetAllocator()),
      String(peditorKit->GetDocument()->GetAllocator()), CursorPos(0), HasHighlightingFlag(false), HighlightIdsUsed(0)
{
    GFxTextFormat fmt;
    const GFxTextFormat *pdefFmt = peditorKit->GetDocument()->GetDefaultTextFormat();
    if (!pdefFmt)
        pdefFmt = &fmt;
    pDefaultFormat = *GetAllocator()->AllocateTextFormat(*pdefFmt);

    String.AppendTermNull(GetAllocator(), pDefaultFormat);

    GFxTextHighlighter *phighlighter = pEditorKit->GetDocument()->CreateHighlighterManager();
    GASSERT(phighlighter);
    for (UPInt i = 0; i < sizeof(HighlightIds) / sizeof(HighlightIds[0]); i++)
    {
        GFxTextHighlightDesc *pdesc;
        GFxTextHighlightDesc desc;
        desc.StartPos = 0;
        desc.Offset = 0;
        desc.Length = 0;
        pdesc = phighlighter->CreateNewHighlighter(&desc);
        GASSERT(pdesc);
        HighlightIds[i] = pdesc->Id;
    }

    Styles = GetDefaultStyles();
}

GFxTextParagraph *GFxTextCompositionString::GetSourceParagraph()
{
    UPInt osVar = GetPosition();
    GFxStyledText::ParagraphsIterator itVar =
        pEditorKit->GetDocument()->GetStyledText()->GetParagraphByIndex(osVar, NULL);
    if (!itVar.IsFinished())
        return *itVar;
    return NULL;
}

void GFxTextCompositionString::SetText(const wchar_t *wstrArg, UPInt ncharsArg)
{
    String.Clear();
    String.SetText(GetAllocator(), wstrArg, ncharsArg);
    String.SetTextFormat(GetAllocator(), *pDefaultFormat, 0, String.GetSize());
    String.AppendTermNull(GetAllocator(), pDefaultFormat);

    String.CheckIntegrity();
    Reformat();

    if (HasHighlighting())
    {
        GFxTextHighlighter *highlighterVar = pEditorKit->GetDocument()->CreateHighlighterManager();
        GASSERT(highlighterVar);
        GFxTextHighlightDesc *descVar = highlighterVar->GetHighlighterPtr(GFX_COMPOSSTR_HIGHLIGHTING_INDEX);
        GASSERT(descVar);
        descVar->StartPos = GetPosition();
        descVar->Offset = 0;
        descVar->Length = String.GetLength();
        pEditorKit->GetDocument()->UpdateHighlight(*descVar);
    }
    HighlightText(0, 0, GFxTextIMEStyle::SC_CompositionSegment);
}

void GFxTextCompositionString::SetText(const char *strArg, UPInt ncharsArg)
{
    GUNUSED2(strArg, ncharsArg);
    GASSERT(0);
}

// Takes the next free highlighter for a clause of the composition string.
// FUNCTION: 0x009997B0
void GFxTextCompositionString::HighlightText(UPInt pos, UPInt len, GFxTextIMEStyle::Category styleCategory)
{
    HasHighlightingFlag = true;
    if (HighlightIdsUsed < sizeof(HighlightIds) / sizeof(HighlightIds[0]))
    {
        GFxTextHighlighter *highlighter = pEditorKit->GetDocument()->CreateHighlighterManager();
        GFxTextHighlightDesc *desc = highlighter->GetHighlighterPtr(HighlightIds[HighlightIdsUsed++]);
        desc->StartPos = GetPosition();
        desc->Offset = pos;
        desc->Length = len;
        desc->Info = Styles.GetElement(styleCategory);
        pEditorKit->GetDocument()->UpdateHighlight(*desc);
        if (len > 0)
        {
            pEditorKit->ScrollToPosition(GetPosition() + pos + len, false, pEditorKit->IsWideCursor());
            pEditorKit->ScrollToPosition(GetPosition() + pos, false, pEditorKit->IsWideCursor());
        }
    }
}

// Empties every highlighter the composition string has used.
// FUNCTION: 0x00998C80
void GFxTextCompositionString::ClearHighlighting()
{
    HasHighlightingFlag = false;
    GFxTextHighlighter *highlighter = pEditorKit->GetDocument()->CreateHighlighterManager();
    for (UInt i = 0; i < HighlightIdsUsed; ++i)
    {
        GFxTextHighlightDesc *desc = highlighter->GetHighlighterPtr(HighlightIds[i]);
        desc->StartPos = 0;
        desc->Length = 0;
        pEditorKit->GetDocument()->UpdateHighlight(*desc);
    }
    HighlightIdsUsed = 0;
}

void GFxTextCompositionString::SetStyle(GFxTextIMEStyle::Category styleCategoryArg)
{
    GFxTextHighlighter *highlighterVar = pEditorKit->GetDocument()->CreateHighlighterManager();
    GASSERT(highlighterVar);
    GFxTextHighlightDesc *descVar = highlighterVar->GetHighlighterPtr(GFX_COMPOSSTR_HIGHLIGHTING_INDEX);
    GASSERT(descVar);
    descVar->Info = Styles.GetElement(styleCategoryArg);
}

void GFxTextCompositionString::UseStyles(const GFxTextIMEStyle &stylesArg)
{
    Styles.Unite(stylesArg);
}

void GFxTextCompositionString::SetNoHighlighting(bool vArg)
{
    HasHighlightingFlag = !vArg;

    if (!HasHighlightingFlag)
    {
        GFxTextHighlighter *highlighterVar = pEditorKit->GetDocument()->CreateHighlighterManager();
        GASSERT(highlighterVar);
        GFxTextHighlightDesc *descVar = highlighterVar->GetHighlighterPtr(GFX_COMPOSSTR_HIGHLIGHTING_INDEX);
        GASSERT(descVar);
        descVar->StartPos = 0;
        descVar->Length = 0;
    }
}
#endif

// FUNCTION: 0x00998740
void GFxTextEditorKit::ResetBlink(bool stateArg, bool blockedArg)
{
    if (!IsReadOnly())
    {
        if (stateArg)
            SetCursorBlink();
        else
            ClearCursorBlink();
    }
    else
    {
        ClearCursorBlink();
    }
    CursorTimer = 0.0f;
    if (blockedArg)
        SetCursorTimerBlocked();
}

// FUNCTION: 0x00998770
void GFxTextEditorKit::OnMouseUp(Float xArg, Float yArg, int buttonsArg)
{
    GUNUSED2(xArg, yArg);
    if (!(buttonsArg & 1))
    {
        if (IsSelectable() && IsMouseCaptured())
        {
            ClearMouseCaptured();
        }
    }
}

// FUNCTION: 0x009987B0
GFxTextEditorKit::~GFxTextEditorKit()
{
}

// FUNCTION: 0x00998810
void GFxTextEditorKit::PreDisplay(GFxDisplayContext &contextArg, const Matrix &matArg, const Cxform &cxArg)
{
    GUNUSED3(contextArg, matArg, cxArg);

    if (HasCursor() && IsWideCursor())
    {
        bool cursorBlinkStateVar;
        GFxTextHighlighter *highlighterVar = pDocView->CreateHighlighterManager();
        GASSERT(highlighterVar);

        GFxTextHighlightDesc *descVar = NULL;
        if ((descVar = highlighterVar->GetHighlighterPtr(GFX_WIDECURSOR_HIGHLIGHTING_INDEX)) == NULL)
        {
            GFxTextHighlightDesc descPtrVar;
            descPtrVar.StartPos = 0;
            descPtrVar.Length = 0;
            descPtrVar.Offset = 0;
            descPtrVar.Id = GFX_WIDECURSOR_HIGHLIGHTING_INDEX;
            descPtrVar.Info.SetBackgroundColor(GFX_ACTIVE_SEL_BKCOLOR);
            descPtrVar.Info.SetTextColor(GFX_ACTIVE_SEL_TEXTCOLOR);
            descVar = highlighterVar->CreateHighlighter(descPtrVar);
            GASSERT(descVar);
            cursorBlinkStateVar = false;
        }
        else
            cursorBlinkStateVar = (descVar->Length == 0) ? 0 : 1;
        if (descVar->StartPos != CursorPos || cursorBlinkStateVar != IsCursorBlink())
        {
            descVar->StartPos = CursorPos;
            descVar->Length = IsCursorBlink() ? 1 : 0;
            pDocView->UpdateHighlight(*descVar);
        }
    }
}

// FUNCTION: 0x009988D0
void GFxTextEditorKit::ClearWideCursor()
{
    Flags &= (~Flags_WideCursor);

    GFxTextHighlighter *highlighterVar = pDocView->GetHighlighterManager();
    if (highlighterVar)
    {
        GFxTextHighlightDesc *descVar = NULL;
        if ((descVar = highlighterVar->GetHighlighterPtr(GFX_WIDECURSOR_HIGHLIGHTING_INDEX)) != NULL)
        {
            if (descVar->Length)
            {
                descVar->Length = 0;
                pDocView->UpdateHighlight(*descVar);
            }
        }
    }
}

// FUNCTION: 0x00998910
bool GFxTextEditorKit::OnKeyUp(int keyCodeArg, const GFxSpecialKeysState &specKeysStateArg)
{
    GUNUSED(specKeysStateArg);

    if (pKeyMap)
    {
        const GFxTextKeyMap::KeyMapEntry *keVar = pKeyMap->Find(keyCodeArg, specKeysStateArg, GFxTextKeyMap::State_Up);
        if (keVar)
        {
            switch (keVar->Action)
            {
            case GFxTextKeyMap::KeyAct_LeaveSelectionMode:
                if (IsSelectable() && IsShiftPressed())
                {
                    ClearShiftPressed();
                }
                break;
            default:
                break;
            }
        }
    }
    return true;
}

// FUNCTION: 0x00998960
void GFxTextEditorKit::OnSetFocus()
{
    pDocView->SetSelectionTextColor(ActiveSelectionTextColor);
    pDocView->SetSelectionBackgroundColor(ActiveSelectionBkColor);
}

// FUNCTION: 0x00998980
void GFxTextEditorKit::OnKillFocus()
{
    pDocView->SetSelectionTextColor(InactiveSelectionTextColor);
    pDocView->SetSelectionBackgroundColor(InactiveSelectionBkColor);
    ClearShiftPressed();
    ClearMouseCaptured();
}

// FUNCTION: 0x009989B0
void GFxTextEditorKit::CopyToClipboard(UPInt startPosArg, UPInt endPosArg, bool useRichClipboardArg)
{
    if (pClipboard && !pDocView->IsPasswordMode())
    {
        if (endPosArg < startPosArg)
        {
            UPInt tVar = endPosArg;
            endPosArg = startPosArg;
            startPosArg = tVar;
        }

        GFxWStringBuffer wbufVar;
        pDocView->GetStyledText()->GetText(&wbufVar, startPosArg, endPosArg);
        if (useRichClipboardArg)
        {
            GPtr<GFxStyledText> textVar = *pDocView->GetStyledText()->CopyStyledText(startPosArg, endPosArg);
            pClipboard->SetTextAndStyledText(wbufVar.ToWStr(), wbufVar.GetLength(), textVar);
        }
        else
            pClipboard->SetText(wbufVar.ToWStr(), wbufVar.GetLength());
    }
}

// FUNCTION: 0x00998A90
void GFxTextEditorKit::CutToClipboard(UPInt startPosArg, UPInt endPosArg, bool useRichClipboardArg)
{
    if (pClipboard)
    {
        if (endPosArg < startPosArg)
        {
            UPInt tVar = endPosArg;
            endPosArg = startPosArg;
            startPosArg = tVar;
        }
        CopyToClipboard(startPosArg, endPosArg, useRichClipboardArg);
        if (!IsReadOnly())
            pDocView->RemoveText(startPosArg, endPosArg);
    }
}

// FUNCTION: 0x00998AF0 GFxTextEditorKit::PasteFromClipboard

// FUNCTION: 0x00998C40
UPInt GFxTextEditorKit::TextPos2GlyphOffset(UPInt textPosArg)
{
#ifndef GFC_NO_IME_SUPPORT
    if (HasCompositionString())
    {
        if (textPosArg > pComposStr->GetPosition())
        {
            return textPosArg + pComposStr->GetLength();
        }
    }
#endif
    return textPosArg;
}

// FUNCTION: 0x00998D60 GFxTextCompositionString::GetSourceParagraph

// FUNCTION: 0x00998DA0
void GFxTextCompositionString::Reformat()
{
    GFxTextParagraph *paraVar = GetSourceParagraph();
    if (paraVar)
    {
        paraVar->MarkToReformat();
        pEditorKit->GetDocument()->SetReformatReq();
    }
}

// FUNCTION: 0x00998E30
void GFxTextCompositionString::SetPosition(UPInt osArg)
{
    String.SetStartIndex(osArg);

    Reformat();
}

// FUNCTION: 0x00998E40
GFxTextEditorKit::GFxTextEditorKit(GFxTextDocView *docviewArg) : pDocView(docviewArg), Flags(0)
{
    CursorTimer = 0.0f;
    CursorPos = 0;
    CursorColor = 0xFF000000;
    LastAdvanceTime = 0.0f;
    LastHorizCursorPos = -1;

    CursorRect->Clear();
    ActiveSelectionBkColor = GFX_ACTIVE_SEL_BKCOLOR;
    ActiveSelectionTextColor = GFX_ACTIVE_SEL_TEXTCOLOR;
    InactiveSelectionBkColor = GFX_INACTIVE_SEL_BKCOLOR;
    InactiveSelectionTextColor = GFX_INACTIVE_SEL_TEXTCOLOR;
}

// FUNCTION: 0x00998ED0
void GFxTextEditorKit::ReleaseCompositionString()
{
    if (pComposStr)
    {
        GPtr<GFxTextCompositionString> csVar = pComposStr;
        pComposStr = NULL;
        csVar->Reformat();
    }
}

// FUNCTION: 0x00998F20
GFxTextIMEStyle GFxTextCompositionString::GetDefaultStyles()
{
    GFxTextIMEStyle stylesVar;
    stylesVar.SetElement(GFxTextIMEStyle::SC_CompositionSegment,
                         GFxTextHighlightInfo(GFxTextHighlightInfo::Underline_Dotted));
    stylesVar.SetElement(GFxTextIMEStyle::SC_ClauseSegment,
                         GFxTextHighlightInfo(GFxTextHighlightInfo::Underline_Thick));
    stylesVar.SetElement(GFxTextIMEStyle::SC_ConvertedSegment,
                         GFxTextHighlightInfo(GFxTextHighlightInfo::Underline_Single));
    GFxTextHighlightInfo lainfoVar;
    lainfoVar.SetBackgroundColor(GFX_ACTIVE_SEL_BKCOLOR);
    lainfoVar.SetTextColor(GFX_ACTIVE_SEL_TEXTCOLOR);
    stylesVar.SetElement(GFxTextIMEStyle::SC_PhraseLengthAdj, lainfoVar);
    GFxTextHighlightInfo lcsinfoVar(GFxTextHighlightInfo::Underline_Single);
    lcsinfoVar.SetUnderlineColor(GColor(0, 255, 0));
    stylesVar.SetElement(GFxTextIMEStyle::SC_LowConfSegment, lcsinfoVar);
    return stylesVar;
}

// FUNCTION: 0x00998FE0
bool GFxTextEditorKit::CalcCursorRectInLineBuffer(UPInt charIndexArg, GRectF *cursorRectArg, UInt *lineIndexArg,
                                                  UInt *glyphIndexArg, bool avoidComposStrArg)
{
    GASSERT(cursorRectArg);
    pDocView->ForceReformat();
    UInt lineIndexVar = pDocView->GetLineIndexOfChar(charIndexArg);

    if (lineIndexVar != ~0u)
    {
        GFxTextLineBuffer::Line &lineVar = pDocView->LineBuffer[lineIndexVar];

        UPInt osInLineVar = charIndexArg - lineVar.GetTextPos();
        SInt xoffsetVar = 0;

        GFxTextLineBuffer::GlyphIterator gitVar = lineVar.Begin();
        UInt nGlyphVar = 0;

        for (; !gitVar.IsFinished(); ++gitVar)
        {
            const GFxTextLineBuffer::GlyphEntry &geVar = gitVar.GetGlyph();
            if (geVar.GetLength() != 0 || geVar.IsNewLineChar())
                break;
            xoffsetVar += geVar.GetAdvance();
            ++nGlyphVar;
        }
        for (UInt iVar = 0; iVar < osInLineVar && !gitVar.IsFinished(); ++gitVar)
        {
            const GFxTextLineBuffer::GlyphEntry &geVar = gitVar.GetGlyph();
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

// FUNCTION: 0x009992E0
bool GFxTextEditorKit::CalcCursorRectOnScreen(UPInt charIndexArg, GRectF *cursorRectArg, UInt *lineIndexArg,
                                              UInt *glyphIndexArg, bool avoidComposStrArg)
{
    bool rvVar =
        CalcCursorRectInLineBuffer(charIndexArg, cursorRectArg, lineIndexArg, glyphIndexArg, avoidComposStrArg);
    if (rvVar)
    {
        cursorRectArg->Offset(GPointF(-Float(pDocView->LineBuffer.GetHScrollOffset()),
                                      -Float(pDocView->LineBuffer.GetVScrollOffsetInTwips())));
        const GRectF &rectVar = pDocView->GetViewRect();
        cursorRectArg->SetTopLeft(pDocView->LineBuffer.BufferToView(rectVar, cursorRectArg->TopLeft()));
        cursorRectArg->SetBottomRight(pDocView->LineBuffer.BufferToView(rectVar, cursorRectArg->BottomRight()));
        cursorRectArg->Offset(GPointF(rectVar.Left, rectVar.Top));
    }
    return rvVar;
}

// FUNCTION: 0x00999430
const GFxTextLineBuffer::GlyphEntry *GFxTextEditorKit::GetGlyphEntryAtIndex(UPInt charIndexArg, UPInt *textPosArg)
{
    UInt lineIndexVar = pDocView->GetLineIndexOfChar(charIndexArg);
    if (lineIndexVar != ~0u)
    {
        GFxTextLineBuffer::Line *lineVar = pDocView->LineBuffer.GetLine(lineIndexVar);
        if (!lineVar)
            return NULL;
        UInt textPosVar = lineVar->GetTextPos();
        UPInt osInLineVar = charIndexArg - textPosVar;

        GFxTextLineBuffer::GlyphIterator gitVar = lineVar->Begin();
        const GFxTextLineBuffer::GlyphEntry *geVar = NULL;

        for (; !gitVar.IsFinished(); ++gitVar)
        {
            const GFxTextLineBuffer::GlyphEntry &gePtrVar = gitVar.GetGlyph();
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

// FUNCTION: 0x009995F0
bool GFxTextEditorKit::ScrollToPosition(UPInt osArg, bool avoidComposStrArg, bool wideCursorArg)
{
    GRectF newCursorRectVar;
    UInt lineIndexVar;
    bool rvVar = false;

    if (CalcCursorRectOnScreen(osArg, &newCursorRectVar, &lineIndexVar, NULL, avoidComposStrArg))
    {
        const GRectF &textRectVar = pDocView->GetTextRect();

        if (!wideCursorArg)
            newCursorRectVar.SetWidth(20.f);

        if (!textRectVar.Contains(newCursorRectVar) && pDocView->GetTextAutoSize() == GFxTextDocView::TAS_None)
        {

            SInt hscrollVar = (SInt)pDocView->LineBuffer.GetHScrollOffset();
            SInt revHScrollVar = hscrollVar;
            if (newCursorRectVar.Right > textRectVar.Right)
            {

                hscrollVar += SInt(newCursorRectVar.Right - textRectVar.Right + GFX_EDIT_HSCROLL_DELTA - 20.f);
            }
            else if (newCursorRectVar.Left < textRectVar.Left)
            {
                hscrollVar -= SInt(textRectVar.Left - newCursorRectVar.Left) + GFX_EDIT_HSCROLL_DELTA;
                hscrollVar = GTL::gmax(0, hscrollVar);
            }
            GASSERT(hscrollVar >= 0);

            if (!pDocView->IsWordWrap() || hscrollVar < revHScrollVar)
                rvVar = pDocView->SetHScrollOffset(UInt(hscrollVar));

            UInt fvlineVar = pDocView->GetVScrollOffsetValue();
            if (lineIndexVar < fvlineVar)
            {
                rvVar |= pDocView->SetVScrollOffset(lineIndexVar);
            }
            else
            {
                UInt bottomVVar = pDocView->GetBottomVScroll();
                if (lineIndexVar > bottomVVar)
                {
                    rvVar |= pDocView->SetBottomVScroll(lineIndexVar);
                }
            }
        }
    }
    return rvVar;
}

// FUNCTION: 0x00999770
void GFxTextCompositionString::SetCursorPosition(UPInt osArg)
{
    CursorPos = osArg;
    pEditorKit->CursorRect.Invalidate();
    pEditorKit->ResetBlink(1);
    pEditorKit->ScrollToPosition(GetPosition() + CursorPos, false, pEditorKit->IsWideCursor());
}

// FUNCTION: 0x00999880
void GFxTextEditorKit::SetCursorPos(UPInt osArg, bool selectionAllowedArg)
{
    if (osArg != GFC_MAX_UPINT)
    {
        UPInt lenVar = pDocView->pDocument->GetLength();
        if (osArg > lenVar)
            osArg = lenVar;

        ResetBlink(1);

        if (pDocView->pImageSubstitutor)
        {

            UPInt textPosVar;
            const GFxTextLineBuffer::GlyphEntry *geVar = GetGlyphEntryAtIndex(osArg, &textPosVar);
            if (geVar && geVar->GetLength() != 1 && textPosVar != osArg)
            {

                if (osArg >= CursorPos)
                    osArg = textPosVar + geVar->GetLength();
                else
                    osArg = textPosVar;
            }
        }
    }

    CursorPos = osArg;
    CursorRect.Invalidate();
    LastHorizCursorPos = -1;

    if (CursorPos != GFC_MAX_UPINT)
    {
        ScrollToCursor();

        GetDocument()->SetDefaultTextAndParaFormat(CursorPos);
    }
    if (IsSelectable())
    {
        if (selectionAllowedArg)
        {

            if (IsShiftPressed() || IsMouseCaptured())
            {
                if (pDocView->EndSelection != CursorPos)
                    pDocView->SetEndSelection(CursorPos);
            }
            else
            {
                if (pDocView->BeginSelection != CursorPos || pDocView->EndSelection != CursorPos)
                    pDocView->SetSelection(CursorPos, CursorPos);
            }
        }
        else
        {
            pDocView->SetSelection(CursorPos, CursorPos);
        }
    }

#ifdef DEBUG_CURSOR_POS
    printf("CursorPos = %d\n", CursorPos);
#endif
}

// FUNCTION: 0x009999A0
void GFxTextEditorKit::Display(GFxDisplayContext &contextArg, const Matrix &matArg, const Cxform &cxArg)
{
    GRenderer *rendererVar = contextArg.GetRenderer();

    if (IsCursorBlink() && !IsReadOnly() && !IsWideCursor())
    {

        UInt lineIndexVar = GFC_MAX_UINT;
        if (!CursorRect.IsValid(pDocView->FormatCounter))
        {

            GRectF newCursorRectVar;
            UInt glyphIndexVar;
            UPInt cursorPosVar = CursorPos;

#ifndef GFC_NO_IME_SUPPORT

            if (HasCompositionString())
            {
                cursorPosVar += pComposStr->GetCursorPosition();
            }
#endif

            if (CalcAbsCursorRectInLineBuffer(cursorPosVar, &newCursorRectVar, &lineIndexVar, &glyphIndexVar))
            {

                newCursorRectVar.Right = newCursorRectVar.Left;

                const GFxTextFormat *defFormatVar = pDocView->GetDefaultTextFormat();

                if (defFormatVar && defFormatVar->IsColorSet())
                    CursorColor = defFormatVar->GetColor();

                GFxTextHighlighter *highlighterVar;
                if ((highlighterVar = pDocView->GetHighlighterManager()) != NULL)
                {
                    GFxTextHighlighterPosIterator itVar = highlighterVar->GetPosIterator(CursorPos);
                    const GFxTextHighlightDesc &descVar = *itVar;
                    if (descVar.Info.HasTextColor())
                        CursorColor = descVar.Info.GetTextColor();
                }
            }
            else
            {

                newCursorRectVar.Clear();
                GASSERT(0);
            }

            CursorRect.SetValue(newCursorRectVar, pDocView->FormatCounter);
        }

        GRectF actualCursorRectVar = *CursorRect;
        const GRectF &textRectVar = pDocView->GetTextRect();
        actualCursorRectVar -= GPointF(Float(pDocView->LineBuffer.GetHScrollOffset()),
                                       Float(pDocView->LineBuffer.GetVScrollOffsetInTwips()));
        actualCursorRectVar += textRectVar.TopLeft();

        if (actualCursorRectVar.Bottom > textRectVar.Bottom)
        {
            if (lineIndexVar == GFC_MAX_UINT)
                lineIndexVar = pDocView->GetLineIndexOfChar(CursorPos);
            if (pDocView->LineBuffer.IsLineVisible(lineIndexVar))
                actualCursorRectVar.Bottom = textRectVar.Bottom;
        }

        if (textRectVar.Contains(actualCursorRectVar))
        {
            actualCursorRectVar.Right = actualCursorRectVar.Left + 20.0f;

            Matrix mVar(matArg);
            GRectF newRectVar;
            GFx_RecalculateRectToFit16Bit(mVar, actualCursorRectVar, &newRectVar);
            rendererVar->SetMatrix(mVar);

            rendererVar->SetCxform(cxArg);

            Matrix mmVar(mVar);
            mmVar.Append(contextArg.ViewportMatrix);
            Matrix invmmVar(mmVar);
            invmmVar.Invert();

            GPointF p1Var = mmVar.Transform(newRectVar.TopLeft());
            p1Var.x = floorf(p1Var.x + 0.5f);
            newRectVar.Left = invmmVar.Transform(p1Var).x;

            ++p1Var.x;
            p1Var = invmmVar.Transform(p1Var);
            newRectVar.Right = p1Var.x;

            GColor transformedColorVar = cxArg.Transform(CursorColor);

            GPointF coordsVar[4];
            static const UInt16 indices[6] = {0, 1, 2, 2, 1, 3};

            coordsVar[0] = newRectVar.TopLeft();
            coordsVar[1] = newRectVar.TopRight();
            coordsVar[2] = newRectVar.BottomLeft();
            coordsVar[3] = newRectVar.BottomRight();

            GRenderer::VertexXY16i icoordsVar[4];
            icoordsVar[0].x = (SInt16)floorf(coordsVar[0].x + 0.5f);
            icoordsVar[0].y = (SInt16)coordsVar[0].y;
            icoordsVar[1].x = (SInt16)floorf(coordsVar[1].x + 0.5f);
            icoordsVar[1].y = (SInt16)coordsVar[1].y;
            icoordsVar[2].x = (SInt16)floorf(coordsVar[2].x + 0.5f);
            icoordsVar[2].y = (SInt16)coordsVar[2].y;
            icoordsVar[3].x = (SInt16)floorf(coordsVar[3].x + 0.5f);
            icoordsVar[3].y = (SInt16)coordsVar[3].y;

            rendererVar->FillStyleColor(transformedColorVar);
            rendererVar->SetVertexData(icoordsVar, 4, GRenderer::Vertex_XY16i);
            rendererVar->SetIndexData(indices, 6, GRenderer::Index_16);
            rendererVar->DrawIndexedTriList(0, 0, 6, 0, 2);

            rendererVar->SetVertexData(0, 0, GRenderer::Vertex_None);
            rendererVar->SetIndexData(0, 0, GRenderer::Index_None);
        }
    }
}

// FUNCTION: 0x00999F50
bool GFxTextEditorKit::OnChar(UInt32 wcharCodeArg)
{
    if (!wcharCodeArg || IsMouseCaptured())
        return false;
    GFxTextDocView *documentVar = GetDocument();
    bool rvVar = false;
    UPInt newPosVar = CursorPos;

    UPInt beginSelVar = pDocView->BeginSelection, endSelVar = pDocView->EndSelection;

    bool needChangeNotifyVar = false;
    if (!IsReadOnly())
    {
        wchar_t wcVar;
        wcVar = (wchar_t)wcharCodeArg;
        if (wcVar >= 32)
        {

            {

                if (beginSelVar == endSelVar && IsOverwriteMode())
                {
                    ++endSelVar;
                }
                if (beginSelVar == endSelVar)
                {

                    GFxTextDocView::InsertCharCommand cmdVar(CursorPos, wcVar);
                    newPosVar += pDocView->EditCommand(GFxTextDocView::Cmd_InsertChar, &cmdVar);
                    needChangeNotifyVar = true;
                }
                else
                {

                    GFxTextDocView::ReplaceTextByCharCommand cmdVar(beginSelVar, endSelVar, wcVar);
                    UPInt resVar = pDocView->EditCommand(GFxTextDocView::Cmd_ReplaceTextByChar, &cmdVar);
                    newPosVar = GTL::gpmin(beginSelVar, endSelVar) + resVar;
                    needChangeNotifyVar = true;
                }
            }
            if (CursorPos != newPosVar || beginSelVar != newPosVar || endSelVar != newPosVar)
            {
                SetCursorPos(newPosVar, false);
                rvVar = true;
            }
            if (needChangeNotifyVar)
            {

                if (documentVar->GetDocumentListener())
                {
                    documentVar->GetDocumentListener()->Editor_OnChanged(*this);
                }
            }
        }
    }

    return rvVar;
}

// FUNCTION: 0x0099A060
void GFxTextEditorKit::Advance(Float timerArg)
{
    Float deltaVar = timerArg - LastAdvanceTime;
    LastAdvanceTime = timerArg;

    if (HasCursor())
    {
        if (CursorTimer + deltaVar > 0.5)
        {
            if (!IsCursorTimerBlocked())
            {
                if (IsCursorBlink())
                    ClearCursorBlink();
                else
                    SetCursorBlink();
            }
            CursorTimer = 0.0f;
            ClearCursorTimerBlocked();
        }
        else
            CursorTimer += deltaVar;
    }

    if (IsMouseCaptured())
    {

        if (LastMousePos.y <= pDocView->GetViewRect().Top)
        {

            UInt lineIndexVar = pDocView->GetVScrollOffsetValue();

            if (lineIndexVar > 0)
            {
                --lineIndexVar;
                UPInt newPosVar = pDocView->GetCursorPosInLine(lineIndexVar, LastMousePos.y);
                GASSERT(newPosVar != GFC_MAX_UPINT);
                if (newPosVar != CursorPos)
                    SetCursorPos(newPosVar);
            }
        }
        else if (LastMousePos.y >= pDocView->GetViewRect().Bottom)
        {

            UInt lineIndexVar = pDocView->GetBottomVScroll();
            ++lineIndexVar;

            if (lineIndexVar < pDocView->GetLinesCount())
            {
                UPInt newPosVar = pDocView->GetCursorPosInLine(lineIndexVar, LastMousePos.y);
                GASSERT(newPosVar != GFC_MAX_UPINT);
                if (newPosVar != CursorPos)
                    SetCursorPos(newPosVar);
            }
        }
    }
}

// FUNCTION: 0x0099A1A0
void GFxTextEditorKit::OnMouseDown(Float xArg, Float yArg, int buttonsArg)
{
    if (buttonsArg & 1)
    {
        Float axVar = xArg;
        Float ayVar = yArg;
        const GRectF &rVar = pDocView->GetViewRect();
        axVar -= rVar.Left;
        ayVar -= rVar.Top;
        LastMousePos.x = axVar;
        LastMousePos.y = ayVar;

        UPInt osVar = pDocView->GetCursorPosAtPoint(axVar, ayVar);
        if (osVar != GFC_MAX_UPINT)
        {
            SetCursorPos(osVar);
            if (IsSelectable() && !IsMouseCaptured())
            {
                SetMouseCaptured();
                if (!IsShiftPressed())
                    pDocView->SetSelection(osVar, osVar);
            }
        }
    }
}

// FUNCTION: 0x0099A240
void GFxTextEditorKit::OnMouseMove(Float xArg, Float yArg)
{
    if (IsMouseCaptured())
    {
        Float axVar = xArg;
        Float ayVar = yArg;
        const GRectF &rVar = pDocView->GetViewRect();
        axVar -= rVar.Left;
        ayVar -= rVar.Top;
        LastMousePos.x = axVar;
        LastMousePos.y = ayVar;

        UPInt osVar = pDocView->GetCursorPosAtPoint(axVar, ayVar);
        if (osVar != GFC_MAX_UPINT)
        {

            SetCursorPos(osVar);
            if (IsSelectable())
                pDocView->SetEndSelection(osVar);
        }
    }
}

// FUNCTION: 0x0099A2D0
bool GFxTextEditorKit::OnKeyDown(int keyCodeArg, const GFxSpecialKeysState &specKeysStateArg)
{
    GFxTextDocView *documentVar = GetDocument();
    UPInt lenVar = documentVar->GetStyledText()->GetLength();
    bool rvVar = false;
    UPInt newPosVar = CursorPos;

    if (documentVar->GetDocumentListener())
    {
        keyCodeArg = documentVar->GetDocumentListener()->Editor_OnKey(*this, keyCodeArg);
    }
    bool needChangeNotifyVar = false, noActionsVar = false, isShiftPressedVar = IsShiftPressed();
    Float lastHorizCursorPosVar = -1;
    UPInt beginSelVar = pDocView->BeginSelection, endSelVar = pDocView->EndSelection;

    if (pKeyMap)
    {
        const GFxTextKeyMap::KeyMapEntry *keVar =
            pKeyMap->Find(keyCodeArg, specKeysStateArg, GFxTextKeyMap::State_Down);
        if (!keVar)
            noActionsVar = true;
        else
        {
            switch (keVar->Action)
            {
            case GFxTextKeyMap::KeyAct_EnterSelectionMode:
                if (IsSelectable())
                {
                    isShiftPressedVar = true;
                }
                noActionsVar = true;
                break;
            case GFxTextKeyMap::KeyAct_Left: {
                if (newPosVar == GFC_MAX_UPINT)
                    newPosVar = lenVar;
                if (newPosVar > 0)
                    newPosVar -= 1;
                if (!IsShiftPressed())
                {

                    if (beginSelVar != endSelVar)
                        newPosVar = GTL::gpmin(beginSelVar, endSelVar);
                }
                break;
            }

            case GFxTextKeyMap::KeyAct_Right: {
                if (newPosVar == GFC_MAX_UPINT)
                    newPosVar = lenVar;
                else if (newPosVar < lenVar)
                    newPosVar += 1;
                if (!IsShiftPressed())
                {

                    if (beginSelVar != endSelVar)
                        newPosVar = GTL::gpmax(beginSelVar, endSelVar);
                }
                break;
            }
            case GFxTextKeyMap::KeyAct_LineHome: {
                UInt lineIndexVar = pDocView->GetLineIndexOfChar(CursorPos);
                if (lineIndexVar != ~0u)
                {
                    newPosVar = pDocView->GetLineOffset(lineIndexVar);
                    GASSERT(newPosVar != GFC_MAX_UPINT);
                }
                break;
            }
            case GFxTextKeyMap::KeyAct_LineEnd: {
                UInt lineIndexVar = pDocView->GetLineIndexOfChar(CursorPos);
                if (lineIndexVar != ~0u)
                {
                    GASSERT(pDocView->GetLineOffset(lineIndexVar) != GFC_MAX_UPINT &&
                            pDocView->GetLineLength(lineIndexVar) != GFC_MAX_UPINT);
                    bool hasNewLineVar = false;
                    UPInt lenVar = pDocView->GetLineLength(lineIndexVar, &hasNewLineVar);
                    if (hasNewLineVar)
                        --lenVar;
                    newPosVar = pDocView->GetLineOffset(lineIndexVar) + lenVar;
                }
            }
            break;

            case GFxTextKeyMap::KeyAct_DocHome:
                newPosVar = 0;
                break;

            case GFxTextKeyMap::KeyAct_DocEnd:
                newPosVar = lenVar;
                break;

            case GFxTextKeyMap::KeyAct_PageHome: {
                UInt lineIndexVar = pDocView->GetVScrollOffsetValue();
                newPosVar = pDocView->GetLineOffset(lineIndexVar);
                GASSERT(newPosVar != GFC_MAX_UPINT);
                break;
            }
            case GFxTextKeyMap::KeyAct_PageEnd: {
                UInt lineIndexVar = pDocView->GetBottomVScroll();
                bool hasNewLineVar = false;
                UPInt lenVar = pDocView->GetLineLength(lineIndexVar, &hasNewLineVar);
                if (hasNewLineVar)
                    --lenVar;
                newPosVar = pDocView->GetLineOffset(lineIndexVar) + lenVar;
                break;
            }
            case GFxTextKeyMap::KeyAct_PageUp: {
                GRectF cursorRectVar;
                UInt lineIndexVar;

                if (CalcCursorRectOnScreen(CursorPos, &cursorRectVar, &lineIndexVar))
                {
                    if (LastHorizCursorPos < 0)
                        lastHorizCursorPosVar = cursorRectVar.Left;
                    else
                        lastHorizCursorPosVar = LastHorizCursorPos;

                    UInt bottomVVar = pDocView->GetBottomVScroll();
                    UInt numLinesOnScreenVar = bottomVVar - pDocView->GetVScrollOffsetValue() + 1;
                    if (lineIndexVar < numLinesOnScreenVar)
                        newPosVar = 0;
                    else
                    {
                        lineIndexVar -= numLinesOnScreenVar;
                        newPosVar = pDocView->GetCursorPosInLine(lineIndexVar, lastHorizCursorPosVar);
                    }
                    GASSERT(newPosVar != GFC_MAX_UPINT);
                }
                break;
            }
            case GFxTextKeyMap::KeyAct_PageDown: {
                GRectF cursorRectVar;
                UInt lineIndexVar;

                if (CalcCursorRectOnScreen(CursorPos, &cursorRectVar, &lineIndexVar))
                {
                    if (LastHorizCursorPos < 0)
                        lastHorizCursorPosVar = cursorRectVar.Left;
                    else
                        lastHorizCursorPosVar = LastHorizCursorPos;

                    UInt bottomVVar = pDocView->GetBottomVScroll();
                    UInt numLinesOnScreenVar = bottomVVar - pDocView->GetVScrollOffsetValue() + 1;
                    lineIndexVar += numLinesOnScreenVar;
                    if (lineIndexVar >= pDocView->GetLinesCount())
                        newPosVar = lenVar;
                    else
                        newPosVar = pDocView->GetCursorPosInLine(lineIndexVar, lastHorizCursorPosVar);
                    GASSERT(newPosVar != GFC_MAX_UPINT);
                }
                break;
            }

            case GFxTextKeyMap::KeyAct_Up: {
                GRectF cursorRectVar;
                UInt lineIndexVar;

                if (!IsShiftPressed() && beginSelVar != endSelVar)
                {

                    newPosVar = GTL::gpmin(beginSelVar, endSelVar);
                }
                else if (CalcCursorRectOnScreen(CursorPos, &cursorRectVar, &lineIndexVar))
                {
                    if (lineIndexVar > 0)
                    {
                        if (LastHorizCursorPos < 0)
                            lastHorizCursorPosVar = cursorRectVar.Left;
                        else
                            lastHorizCursorPosVar = LastHorizCursorPos;

                        --lineIndexVar;
                        newPosVar = pDocView->GetCursorPosInLine(lineIndexVar, lastHorizCursorPosVar);
                        GASSERT(newPosVar != GFC_MAX_UPINT);
                    }
                    else
                        newPosVar = 0;
                }
                break;
            }
            case GFxTextKeyMap::KeyAct_Down: {
                GRectF cursorRectVar;
                UInt lineIndexVar;

                if (!IsShiftPressed() && beginSelVar != endSelVar)
                {

                    newPosVar = GTL::gpmax(beginSelVar, endSelVar);
                }
                else if (CalcCursorRectOnScreen(CursorPos, &cursorRectVar, &lineIndexVar))
                {
                    if (lineIndexVar + 1 < pDocView->GetLinesCount())
                    {
                        if (LastHorizCursorPos < 0)
                            lastHorizCursorPosVar = cursorRectVar.Left;
                        else
                            lastHorizCursorPosVar = LastHorizCursorPos;

                        ++lineIndexVar;
                        newPosVar = pDocView->GetCursorPosInLine(lineIndexVar, lastHorizCursorPosVar);
                        GASSERT(newPosVar != GFC_MAX_UPINT);
                    }
                    else
                        newPosVar = lenVar;
                }
                break;
            }

            case GFxTextKeyMap::KeyAct_Backspace: {
                if (!IsReadOnly())
                {
                    if (beginSelVar == endSelVar)
                    {
                        GFxTextDocView::DeleteCharCommand cmdVar(newPosVar);
                        newPosVar -= pDocView->EditCommand(GFxTextDocView::Cmd_BackspaceChar, &cmdVar);
                        GASSERT(SPInt(newPosVar) >= 0);
                        needChangeNotifyVar = true;
                    }
                    else
                    {
                        GFxTextDocView::DeleteTextCommand cmdVar(beginSelVar, endSelVar);
                        pDocView->EditCommand(GFxTextDocView::Cmd_DeleteText, &cmdVar);
                        newPosVar = GTL::gpmin(beginSelVar, endSelVar);
                        needChangeNotifyVar = true;
                    }
                }
                break;
            }
            case GFxTextKeyMap::KeyAct_Delete: {
                if (!IsReadOnly())
                {
                    if (beginSelVar == endSelVar)
                    {
                        if (CursorPos < lenVar)
                        {
                            GFxTextDocView::DeleteCharCommand cmdVar(newPosVar);
                            pDocView->EditCommand(GFxTextDocView::Cmd_DeleteChar, &cmdVar);
                            needChangeNotifyVar = true;
                        }
                    }
                    else
                    {
                        GFxTextDocView::DeleteTextCommand cmdVar(beginSelVar, endSelVar);
                        pDocView->EditCommand(GFxTextDocView::Cmd_DeleteText, &cmdVar);
                        newPosVar = GTL::gpmin(beginSelVar, endSelVar);
                        needChangeNotifyVar = true;
                    }
                }
                break;
            }
            case GFxTextKeyMap::KeyAct_Return: {
                if (!IsReadOnly())
                {
                    if (pDocView->IsMultiline())
                    {
                        ClearShiftPressed();
                        if (beginSelVar == endSelVar)
                        {
                            GFxTextDocView::InsertCharCommand cmdVar(CursorPos, pDocView->NewLineChar());
                            pDocView->EditCommand(GFxTextDocView::Cmd_InsertChar, &cmdVar);
                            ++newPosVar;
                            needChangeNotifyVar = true;
                        }
                        else
                        {

                            GFxTextDocView::ReplaceTextByCharCommand cmdVar(beginSelVar, endSelVar,
                                                                            pDocView->NewLineChar());
                            pDocView->EditCommand(GFxTextDocView::Cmd_ReplaceTextByChar, &cmdVar);
                            newPosVar = GTL::gpmin(beginSelVar, endSelVar) + 1;
                            needChangeNotifyVar = true;
                        }
                    }
                }
                break;
            }

            case GFxTextKeyMap::KeyAct_SelectAll: {
                beginSelVar = 0;
                endSelVar = newPosVar = lenVar;
                SetCursorPos(newPosVar);
                pDocView->SetSelection(beginSelVar, endSelVar);
                noActionsVar = true;
            }
            break;
            case GFxTextKeyMap::KeyAct_Copy:
            case GFxTextKeyMap::KeyAct_Cut:
                if (pClipboard)
                {
                    if (IsReadOnly() || keVar->Action == GFxTextKeyMap::KeyAct_Copy)
                    {
                        ClearShiftPressed();
                        CopyToClipboard(beginSelVar, endSelVar, DoesUseRichClipboard());
                        noActionsVar = true;
                    }
                    else
                    {
                        ClearShiftPressed();
                        CutToClipboard(beginSelVar, endSelVar, DoesUseRichClipboard());
                        newPosVar = GTL::gpmin(beginSelVar, endSelVar);
                        needChangeNotifyVar = true;
                    }
                }
                break;
            case GFxTextKeyMap::KeyAct_Paste: {
                UPInt _newPosVar = PasteFromClipboard(beginSelVar, endSelVar, DoesUseRichClipboard());
                if (_newPosVar != GFC_MAX_UPINT)
                {
                    newPosVar = _newPosVar;
                    needChangeNotifyVar = true;
                }
            }
            break;

            default:
                noActionsVar = true;
                break;
            }
        }
    }
    else
        noActionsVar = true;

#ifdef GFC_BUILD_DEBUG
    if (noActionsVar)
    {
        switch (keyCodeArg)
        {
        case 19: {
            pDocView->LineBuffer.Dump();
            break;
        }

        default:
            break;
        }
    }
#endif

    if (!noActionsVar)
    {
        if (CursorPos != newPosVar)
        {
            SetCursorPos(newPosVar);
            LastHorizCursorPos = lastHorizCursorPosVar;
            rvVar = true;
        }
        else if ((!IsShiftPressed() && beginSelVar != endSelVar))
        {
            SetCursorPos(newPosVar);
            rvVar = true;
        }

        if (needChangeNotifyVar)
        {
            if (!rvVar)
                pDocView->SetDefaultTextAndParaFormat(CursorPos);

            if (documentVar->GetDocumentListener())
            {
                documentVar->GetDocumentListener()->Editor_OnChanged(*this);
            }
        }
    }
    if (isShiftPressedVar)
        SetShiftPressed();
    return rvVar;
}

// FUNCTION: 0x0099A960
void GFxTextEditorKit::OnDocumentChanged(UInt notifyMaskArg)
{
    if (notifyMaskArg & GFxTextDocView::ViewNotify_SignificantTextChange)
    {
        if (!IsReadOnly() || IsSelectable())
        {

            SetCursorPos(0);
        }
    }
    else
    {
        if (CursorPos > pDocView->pDocument->GetLength())
            SetCursorPos(pDocView->pDocument->GetLength());
    }
}

// FUNCTION: 0x0099A9D0
void GFxTextEditorKit::SetSelection(UPInt startPosArg, UPInt endPosArg)
{
    if (!IsReadOnly() || IsSelectable())
    {
        SetCursorPos(endPosArg);
    }
    pDocView->SetSelection(startPosArg, endPosArg);
}

// FUNCTION: 0x0099AA10 GFxTextCompositionString::GFxTextCompositionString

// FUNCTION: 0x0099AC50
GFxTextCompositionString::~GFxTextCompositionString()
{
    GFxTextHighlighter *phighlighter = pEditorKit->GetDocument()->CreateHighlighterManager();
    GASSERT(phighlighter);
    for (UPInt i = 0; i < sizeof(HighlightIds) / sizeof(HighlightIds[0]); i++)
    {
        phighlighter->FreeHighlighter(HighlightIds[i]);
    }
    String.FreeText(GetAllocator());
}

// FUNCTION: 0x00998690 GFxTextIMEStyle::Unite
// FUNCTION: 0x00998CF0 CachedValue<GRect<float> >::SetValue
// FUNCTION: 0x0099A040 GFxTextEditorKit::SetCursorPos
// FUNCTION: 0x0099AD00 GFxTextEditorKit::CreateCompositionString
