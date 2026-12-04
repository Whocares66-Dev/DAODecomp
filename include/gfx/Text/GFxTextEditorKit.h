#ifndef INC_TEXT_GFXEDITORKIT_H
#define INC_TEXT_GFXEDITORKIT_H

#include "GFxTextDocView.h"

struct GFxTextIMEStyle : public GNewOverrideBase
{
    enum Category
    {
        SC_CompositionSegment = 0,
        SC_ClauseSegment = 1,
        SC_ConvertedSegment = 2,
        SC_PhraseLengthAdj = 3,
        SC_LowConfSegment = 4,

        SC_MaxNum
    };
    GFxTextHighlightInfo HighlightStyles[SC_MaxNum];
    UInt8 PresenceMask;

    GFxTextIMEStyle() : PresenceMask(0)
    {
    }

    const GFxTextHighlightInfo &GetElement(UPInt nArg) const
    {
        return HighlightStyles[nArg];
    }
    bool HasElement(UPInt nArg) const
    {
        GASSERT(nArg < sizeof(PresenceMask) * 8);
        return (PresenceMask & (1 << nArg)) != 0;
    }

    void SetElement(UPInt nArg, const GFxTextHighlightInfo &hinfoArg)
    {
        GASSERT(nArg < sizeof(PresenceMask) * 8);
        PresenceMask |= (1 << nArg);
        HighlightStyles[nArg] = hinfoArg;
    }
    void Unite(const GFxTextIMEStyle &stArg)
    {
        for (UInt iVar = 0; iVar < SC_MaxNum; ++iVar)
        {
            if (stArg.HasElement(iVar))
                SetElement(iVar, stArg.GetElement(iVar));
        }
    }
};

#ifndef GFC_NO_IME_SUPPORT
class GFxTextCompositionString : public GRefCountBase<GFxTextCompositionString>
{
    friend class GFxTextEditorKit;

    // Layout from the exe (GFxTextCompositionString::GFxTextCompositionString
    // 0x0099AA10): pDefaultFormat +0x10, pEditorKit +0x14 (the argument),
    // pAllocator +0x18 (the document's allocator, AddRef'd), String +0x1C
    // (constructed with the allocator by 0x0098AEE0), CursorPos +0x44,
    // HasHighlightingFlag +0x48, Styles +0x4C (PresenceMask at +0x9C), ten
    // highlighter ids at +0xA0 (filled from ten CreateNewHighlighter calls),
    // HighlightIdsUsed +0xC8.
    GPtr<GFxTextFormat> pDefaultFormat;
    GFxTextEditorKit *pEditorKit;
    GPtr<GFxTextAllocator> pAllocator;
    GFxTextParagraph String;
    UPInt CursorPos;
    bool HasHighlightingFlag;
    GFxTextIMEStyle Styles;
    UInt HighlightIds[GFxTextIMEStyle::SC_MaxNum * 2];
    UInt8 HighlightIdsUsed;

    GFxTextParagraph *GetSourceParagraph();
    void Reformat();

  public:
    GFxTextCompositionString(GFxTextEditorKit *peditorKit);
    ~GFxTextCompositionString();

    GFxTextAllocator *GetAllocator() const
    {
        return pAllocator;
    }

    void SetText(const wchar_t *, UPInt nchars = GFC_MAX_UPINT);
    void SetText(const char *, UPInt nchars = GFC_MAX_UPINT);
    const wchar_t *GetText() const
    {
        return String.GetText();
    }

    void SetPosition(UPInt pos);
    UPInt GetPosition() const
    {
        return String.GetStartIndex();
    }

    UPInt GetLength() const
    {
        return String.GetLength();
    }

    GFxTextParagraph &GetParagraph()
    {
        return String;
    }
    GFxTextFormat *GetTextFormat(UPInt osArg)
    {
        return String.GetTextFormatPtr(osArg);
    }
    GFxTextFormat *GetDefaultTextFormat() const
    {
        return pDefaultFormat;
    }

    void SetCursorPosition(UPInt pos);
    UPInt GetCursorPosition() const
    {
        return CursorPos;
    }

    void SetStyle(GFxTextIMEStyle::Category styleCategory);
    void HighlightText(UPInt pos, UPInt len, GFxTextIMEStyle::Category styleCategory); // 0x009997B0
    void ClearHighlighting();                                                          // 0x00998C80

    void UseStyles(const GFxTextIMEStyle &);

    void SetNoHighlighting(bool v = true);
    bool HasHighlighting() const
    {
        return HasHighlightingFlag;
    }

    static GFxTextIMEStyle GetDefaultStyles();
};
#endif

class GFxTextEditorKit : public GRefCountBase<GFxTextEditorKit>
{
    friend class GFxTextDocView;
    friend class GFxTextCompositionString;

  protected:
    typedef GRenderer::Matrix Matrix;
    typedef GRenderer::Cxform Cxform;

    enum
    {
        Flags_ReadOnly = 1,
        Flags_Selectable = 2,
        Flags_UseRichClipboard = 4,
        Flags_CursorBlink = 8,
        Flags_CursorTimerBlocked = 0x10,
        Flags_MouseCaptured = 0x20,
        Flags_ShiftPressed = 0x40,
        Flags_OverwriteMode = 0x80,
        Flags_WideCursor = 0x100
    };
    GPtr<GFxTextDocView> pDocView;
    GPtr<GFxTextClipboard> pClipboard;
    GPtr<GFxTextKeyMap> pKeyMap;
#ifndef GFC_NO_IME_SUPPORT
    GPtr<GFxTextCompositionString> pComposStr;
#endif
    UPInt CursorPos;
    GColor CursorColor;
    int SelectPos;
    CachedValue<GRectF> CursorRect;
    Float CursorTimer;
    Float LastAdvanceTime;
    Float LastHorizCursorPos;
    GPointF LastMousePos;
    UInt32 ActiveSelectionBkColor;
    UInt32 ActiveSelectionTextColor;
    UInt32 InactiveSelectionBkColor;
    UInt32 InactiveSelectionTextColor;
    UInt16 Flags;

    void SetCursorBlink()
    {
        Flags |= Flags_CursorBlink;
    }
    void ClearCursorBlink()
    {
        Flags &= (~Flags_CursorBlink);
    }
    bool IsCursorBlink() const
    {
        return (Flags & Flags_CursorBlink) != 0;
    }

    void SetCursorTimerBlocked()
    {
        Flags |= Flags_CursorTimerBlocked;
    }
    void ClearCursorTimerBlocked()
    {
        Flags &= (~Flags_CursorTimerBlocked);
    }
    bool IsCursorTimerBlocked() const
    {
        return (Flags & Flags_CursorTimerBlocked) != 0;
    }

    void SetMouseCaptured()
    {
        Flags |= Flags_MouseCaptured;
    }
    void ClearMouseCaptured()
    {
        Flags &= (~Flags_MouseCaptured);
    }

    void SetShiftPressed()
    {
        Flags |= Flags_ShiftPressed;
    }
    void ClearShiftPressed()
    {
        Flags &= (~Flags_ShiftPressed);
    }
    bool IsShiftPressed() const
    {
        return (Flags & Flags_ShiftPressed) != 0;
    }

    virtual void OnDocumentChanged(UInt notifyMask);

    const GFxTextLineBuffer::GlyphEntry *GetGlyphEntryAtIndex(UPInt charIndex, UPInt *ptextPos);

    UPInt TextPos2GlyphOffset(UPInt textPos);
    UPInt TextPos2GlyphPos(UPInt textPos);
    UPInt GlyphPos2TextPos(UPInt glyphPos);

    GFxTextEditorKit(GFxTextDocView *pdocview);
    ~GFxTextEditorKit();

  public:
    void SetReadOnly()
    {
        Flags |= Flags_ReadOnly;
    }
    void ClearReadOnly()
    {
        Flags &= (~Flags_ReadOnly);
    }
    bool IsReadOnly() const
    {
        return (Flags & Flags_ReadOnly) != 0;
    }

    void SetSelectable()
    {
        Flags |= Flags_Selectable;
    }
    void ClearSelectable()
    {
        Flags &= (~Flags_Selectable);
    }
    bool IsSelectable() const
    {
        return (Flags & Flags_Selectable) != 0;
    }

    void SetUseRichClipboard()
    {
        Flags |= Flags_UseRichClipboard;
    }
    void ClearUseRichClipboard()
    {
        Flags &= (~Flags_UseRichClipboard);
    }
    bool DoesUseRichClipboard() const
    {
        return (Flags & Flags_UseRichClipboard) != 0;
    }

    void SetOverwriteMode()
    {
        Flags |= Flags_OverwriteMode;
    }
    void ClearOverwriteMode()
    {
        Flags &= (~Flags_OverwriteMode);
    }
    bool IsOverwriteMode() const
    {
        return (Flags & Flags_OverwriteMode) != 0;
    }

    void SetWideCursor()
    {
        Flags |= Flags_WideCursor;
    }
    void ClearWideCursor();
    bool IsWideCursor() const
    {
        return (Flags & Flags_WideCursor) != 0;
    }

    bool IsMouseCaptured() const
    {
        return (Flags & Flags_MouseCaptured) != 0;
    }

    void Advance(Float timer);
    void PreDisplay(GFxDisplayContext &context, const Matrix &mat, const Cxform &cx);
    void Display(GFxDisplayContext &context, const Matrix &mat, const Cxform &cx);
    void PostDisplay(GFxDisplayContext &contextArg, const Matrix &matArg, const Cxform &cxArg)
    {
        GUNUSED3(contextArg, matArg, cxArg);
    }
    void ResetBlink(bool state = 1, bool blocked = 0);

    bool HasCursor() const
    {
        return !IsReadOnly();
    }

    void SetCursorPos(UPInt pos, bool selectionAllowed);
    void SetCursorPos(UPInt osArg)
    {
        SetCursorPos(osArg, IsSelectable());
    }
    UPInt GetCursorPos() const;

    bool ScrollToPosition(UPInt pos, bool avoidComposStr, bool wideCursor = false);
    bool ScrollToCursor()
    {
        return ScrollToPosition(CursorPos, true, IsWideCursor());
    }

    void OnMouseDown(Float x, Float y, int buttons);
    void OnMouseUp(Float x, Float y, int buttons);
    void OnMouseMove(Float x, Float y);
    bool OnKeyDown(int code, const GFxSpecialKeysState &specKeysState);
    bool OnKeyUp(int code, const GFxSpecialKeysState &specKeysState);
    bool OnChar(UInt32 wcharCode);
    void OnSetFocus();
    void OnKillFocus();

    GFxTextDocView *GetDocument() const
    {
        return pDocView;
    }
    void SetClipboard(GFxTextClipboard *clipbrdArg)
    {
        pClipboard = clipbrdArg;
    }
    void SetKeyMap(GFxTextKeyMap *keymapArg)
    {
        pKeyMap = keymapArg;
    }

    bool CalcCursorRectInLineBuffer(UPInt charIndex, GRectF *pcursorRect, UInt *plineIndex = NULL,
                                    UInt *pglyphIndex = NULL, bool avoidComposStr = true);
    bool CalcAbsCursorRectInLineBuffer(UPInt charIndexArg, GRectF *cursorRectArg, UInt *lineIndexArg = NULL,
                                       UInt *glyphIndexArg = NULL)
    {
        return CalcCursorRectInLineBuffer(charIndexArg, cursorRectArg, lineIndexArg, glyphIndexArg, false);
    }
    bool CalcCursorRectOnScreen(UPInt charIndex, GRectF *pcursorRect, UInt *plineIndex = NULL, UInt *pglyphIndex = NULL,
                                bool avoidComposStr = true);
    bool CalcAbsCursorRectOnScreen(UPInt charIndexArg, GRectF *cursorRectArg, UInt *lineIndexArg = NULL,
                                   UInt *glyphIndexArg = NULL)
    {
        return CalcCursorRectOnScreen(charIndexArg, cursorRectArg, lineIndexArg, glyphIndexArg, false);
    }

    void SetSelection(UPInt startPos, UPInt endPos);
    void ClearSelection()
    {
        pDocView->ClearSelection();
    }
    UPInt GetBeginSelection() const
    {
        return pDocView->GetBeginSelection();
    }
    UPInt GetEndSelection() const
    {
        return pDocView->GetEndSelection();
    }
    void SetBeginSelection(UPInt begSelArg)
    {
        SetSelection(begSelArg, GetEndSelection());
    }
    void SetEndSelection(UPInt endSelArg)
    {
        SetSelection(GetBeginSelection(), endSelArg);
    }
    void SetActiveSelectionTextColor(UInt32 colorArg)
    {
        ActiveSelectionTextColor = colorArg;
    }
    void SetActiveSelectionBackgroundColor(UInt32 colorArg)
    {
        ActiveSelectionBkColor = colorArg;
    }
    void SetInactiveSelectionTextColor(UInt32 colorArg)
    {
        InactiveSelectionTextColor = colorArg;
    }
    void SetInactiveSelectionBackgroundColor(UInt32 colorArg)
    {
        InactiveSelectionBkColor = colorArg;
    }
    UInt32 GetActiveSelectionTextColor() const
    {
        return ActiveSelectionTextColor;
    }
    UInt32 GetActiveSelectionBackgroundColor() const
    {
        return ActiveSelectionBkColor;
    }
    UInt32 GetInactiveSelectionTextColor() const
    {
        return InactiveSelectionTextColor;
    }
    UInt32 GetInactiveSelectionBackgroundColor() const
    {
        return InactiveSelectionBkColor;
    }

    void CopyToClipboard(UPInt startPos, UPInt endPos, bool useRichClipboard);
    void CutToClipboard(UPInt startPos, UPInt endPos, bool useRichClipboard);

    UPInt PasteFromClipboard(UPInt startPos, UPInt endPos, bool useRichClipboard);

#ifndef GFC_NO_IME_SUPPORT

    GFxTextCompositionString *CreateCompositionString();
    void ReleaseCompositionString();
    bool HasCompositionString() const
    {
        return (pComposStr && pComposStr->GetLength() > 0);
    }
    GFxTextCompositionString *GetCompositionString()
    {
        return pComposStr;
    }
#else
    bool HasCompositionString() const
    {
        return false;
    }
    GFxTextCompositionString *GetCompositionString()
    {
        return NULL;
    }
#endif
};

#endif
