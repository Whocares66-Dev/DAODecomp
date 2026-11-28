#ifndef INC_TEXT_GFXTEXTDOCVIEW_H
#define INC_TEXT_GFXTEXTDOCVIEW_H

#include "../GRange.h"
#include "GFxStyledText.h"

class GFxTextEditorKit;
class GFxTextStyleManager;

#define GFX_EDIT_HSCROLL_DELTA PixelsToTwips(60)

class GFxTextDocView : public GRefCountBase<GFxTextDocView>
{
    friend class GFxTextEditorKit;
    friend class GFxTextCompositionString;
    friend class GFxLineCursor;
    friend class GFxParagraphFormatter;

    typedef GRenderer::BitmapDesc BitmapDesc;
    typedef GRenderer::Matrix Matrix;
    typedef GRenderer::Cxform Cxform;

  public:
    typedef GTL::ghash_identity<const GFxTextFormat *, GPtr<GFxFontHandle> > FontCache;

  public:
    enum CommandType
    {
        Cmd_InsertChar,
        Cmd_InsertPlainText,
        Cmd_InsertStyledText,
        Cmd_DeleteChar,
        Cmd_DeleteText,
        Cmd_ReplaceTextByChar,
        Cmd_ReplaceTextByPlainText,
        Cmd_ReplaceTextByStyledText,
        Cmd_BackspaceChar
    };
    struct InsertCharCommand
    {
        UPInt PosAt;
        wchar_t CharCode;

        InsertCharCommand(UPInt osArg, wchar_t cArg) : PosAt(osArg), CharCode(cArg)
        {
        }
    };
    struct InsertPlainTextCommand
    {
        UPInt PosAt;
        const wchar_t *pStr;
        UPInt Length;

        InsertPlainTextCommand(UPInt osArg, const wchar_t *strArg, UPInt lenArg)
            : PosAt(osArg), pStr(strArg), Length(lenArg)
        {
        }
    };
    struct InsertStyledTextCommand
    {
        UPInt PosAt;
        const GFxStyledText *pText;

        InsertStyledTextCommand(UPInt osArg, const GFxStyledText *strArg) : PosAt(osArg), pText(strArg)
        {
        }
    };
    struct DeleteCharCommand
    {
        UPInt PosAt;

        DeleteCharCommand(UPInt osArg) : PosAt(osArg)
        {
        }
    };
    struct DeleteTextCommand
    {
        UPInt BeginPos;
        UPInt EndPos;

        DeleteTextCommand(UPInt startPosArg, UPInt endPosArg) : BeginPos(startPosArg), EndPos(endPosArg)
        {
        }
    };
    struct ReplaceTextByCharCommand
    {
        UPInt BeginPos;
        UPInt EndPos;
        wchar_t CharCode;

        ReplaceTextByCharCommand(UPInt startPosArg, UPInt endPosArg, wchar_t cArg)
            : BeginPos(startPosArg), EndPos(endPosArg), CharCode(cArg)
        {
        }
    };
    struct ReplaceTextByPlainTextCommand
    {
        UPInt BeginPos;
        UPInt EndPos;
        const wchar_t *pStr;
        UPInt Length;

        ReplaceTextByPlainTextCommand(UPInt startPosArg, UPInt endPosArg, const wchar_t *strArg, UPInt lenArg)
            : BeginPos(startPosArg), EndPos(endPosArg), pStr(strArg), Length(lenArg)
        {
        }
    };
    struct ReplaceTextByStyledTextCommand
    {
        UPInt BeginPos;
        UPInt EndPos;
        const GFxStyledText *pText;

        ReplaceTextByStyledTextCommand(UPInt startPosArg, UPInt endPosArg, const GFxStyledText *strArg)
            : BeginPos(startPosArg), EndPos(endPosArg), pText(strArg)
        {
        }
    };

    struct LineFormatDesc
    {
        const wchar_t *pParaText;
        UPInt ParaTextLen;
        Float *pWidths;
        UPInt LineStartPos;
        UPInt NumCharsInLine;
        Float VisibleRectWidth;
        Float CurrentLineWidth;
        Float LineWidthBeforeWordWrap;
        Float DashSymbolWidth;

        UPInt ProposedWordWrapPoint;

        bool UseHyphenation;
    };

    class DocumentListener : public GRefCountBase<DocumentListener>
    {
      protected:
        enum
        {
            Mask_OnLineFormat = 0x01,
            Mask_OnScroll = 0x02,
            Mask_OnMaxScrollChanged = 0x04,
            Mask_OnViewChanged = 0x08,

            Mask_All = (Mask_OnLineFormat | Mask_OnScroll | Mask_OnMaxScrollChanged | Mask_OnViewChanged)
        };
        UInt8 HandlersMask;

      public:
        DocumentListener(UInt8 handlersMaskArg = 0) : HandlersMask(handlersMaskArg)
        {
        }
        bool DoesHandleLineFormat() const
        {
            return (HandlersMask & Mask_OnLineFormat) != 0;
        }
        bool DoesHandleOnScroll() const
        {
            return (HandlersMask & Mask_OnScroll) != 0;
        }
        bool DoesHandleOnMaxScrollChanged() const
        {
            return (HandlersMask & Mask_OnMaxScrollChanged) != 0;
        }
        bool DoesHandleOnViewChanged() const
        {
            return (HandlersMask & Mask_OnViewChanged) != 0;
        }

        virtual bool View_OnLineFormat(GFxTextDocView &, LineFormatDesc &)
        {
            return false;
        }

        virtual void View_OnHScroll(GFxTextDocView &, UInt newScrollArg)
        {
            GUNUSED(newScrollArg);
        }
        virtual void View_OnVScroll(GFxTextDocView &, UInt newScrollArg)
        {
            GUNUSED(newScrollArg);
        }
        virtual void View_OnMaxScrollChanged(GFxTextDocView &)
        {
        }

        virtual void View_OnChanged(GFxTextDocView &)
        {
        }

        virtual UInt Editor_OnKey(GFxTextEditorKit &, UInt keyCodeArg)
        {
            return keyCodeArg;
        }
        virtual wchar_t Editor_OnCharacter(GFxTextEditorKit &, wchar_t srcCharArg)
        {
            return srcCharArg;
        }
        virtual void Editor_OnChanged(GFxTextEditorKit &)
        {
        }

        virtual GFxString GetCharacterPath()
        {
            return GFxString();
        }
    };

    enum ViewAlignment
    {
        Align_Left = 0,
        Align_Right = 1,
        Align_Center = 2,
    };
    enum ViewVAlignment
    {
        VAlign_None = 0,
        VAlign_Top = 1,
        VAlign_Bottom = 2,
        VAlign_Center = 3,
    };
    enum ViewTextAutoSize
    {
        TAS_None = 0,
        TAS_Shrink = 1,
        TAS_Fit = 2
    };
    enum
    {
        Align_Mask = 0x3,
        Align_Shift = 0,

        VAlign_Mask = 0x3,
        VAlign_Shift = 2,

        TAS_Mask = 0x3,
        TAS_Shift = 4
    };

    struct ImageSubstitutor : public GNewOverrideBase
    {
        struct Element
        {
            wchar_t SubString[20];
            GPtr<GFxTextImageDesc> pImageDesc;
            UByte SubStringLen;
        };
        GTL::garray<Element> Elements;

        GFxTextImageDesc *FindImageDesc(const wchar_t *pstr, UPInt maxlen, UPInt *ptextLen = NULL);
        void AddImageDesc(const Element &elem);
        void RemoveImageDesc(GFxTextImageDesc *);
    };
    struct FindFontInfo
    {
        FontCache *pFontCache;
        const GFxTextFormat *pCurrentFormat;
        const GFxTextFormat *pPrevFormat;
        GPtr<GFxFontHandle> pCurrentFont;

        explicit FindFontInfo(FontCache *fcArg = NULL) : pFontCache(fcArg)
        {
            init();
        }

        inline void init()
        {
            pCurrentFormat = pPrevFormat = NULL;
            pCurrentFont = NULL;
        }
    };

  protected:
    GFxTextAllocator *GetAllocator()
    {
        return pDocument->GetAllocator();
    }

    void ClearReformatReq()
    {
        RTFlags &= (~(RTFlags_ReformatReq | RTFlags_CompleteReformatReq));
    }
    bool IsReformatReq() const
    {
        return (RTFlags & (RTFlags_ReformatReq | RTFlags_CompleteReformatReq)) != 0;
    }

    void ClearCompleteReformatReq()
    {
        RTFlags &= (~RTFlags_CompleteReformatReq);
    }
    bool IsCompleteReformatReq() const
    {
        return (RTFlags & RTFlags_CompleteReformatReq) != 0;
    }

    GFxFontHandle *FindFont(FindFontInfo *pfontInfo);

    UPInt GetCursorPosInLineByOffset(UInt lineIndex, Float relativeOffsetX);
    void SetDefaultTextAndParaFormat(UPInt cursorPos);

    GFxStyledText::NewLinePolicy GetNewLinePolicy() const
    {
        return (DoesCompressCRLF()) ? GFxStyledText::NLP_CompressCRLF : GFxStyledText::NLP_ReplaceCRLF;
    }

    enum UseType
    {
        UseInternally,
        UseExternally
    };

    void SetViewRect(const GRectF &rect, UseType ut);

    GFxTextHighlightDesc *GetSelectionHighlighterDesc();
    GFxTextHighlightDesc *GetSelectionHighlighterDesc() const;

    UPInt TextPos2GlyphOffset(UPInt textPos);
    UPInt TextPos2GlyphPos(UPInt textPos);
    UPInt GlyphPos2TextPos(UPInt glyphPos);

    UInt GetMaxHScrollValue() const;
    UInt GetMaxVScrollValue() const;

    UInt GetHScrollOffsetValue() const
    {
        return LineBuffer.GetHScrollOffset();
    }
    UInt GetVScrollOffsetValue() const
    {
        return LineBuffer.GetFirstVisibleLineIndex();
    }
    UInt GetVScrollOffsetValueInTwips() const
    {
        return LineBuffer.GetVScrollOffsetInTwips();
    }

    bool ContainsNonLeftAlignment() const;

  public:
    enum ViewNotificationMasks
    {
        ViewNotify_SignificantMask = 0x100,
        ViewNotify_FormatChange = 0x1,
        ViewNotify_TextChange = 0x2,
        ViewNotify_ScrollingParamsChange = 0x4,

        ViewNotify_SignificantFormatChange = ViewNotify_SignificantMask | ViewNotify_FormatChange,
        ViewNotify_SignificantTextChange = ViewNotify_SignificantMask | ViewNotify_TextChange,
    };

  public:
    GFxTextDocView(GFxFontManager *pfontMgr, GFxLog *plog);
    GFxTextDocView(GFxTextAllocator *palloc, GFxFontManager *pfontMgr,
                   GFxLog *plog); // 0x00998530
    ~GFxTextDocView();

    UPInt GetLength() const
    {
        return pDocument->GetLength();
    }
    GFxString GetText() const;
    GFxString GetHtml() const;

    GFxStyledText *GetStyledText() const
    {
        return pDocument;
    }
    GFxFontManager *GetFontManager() const
    {
        return pFontManager;
    }

    void SetText(const char *putf8String, UPInt stringSize = GFC_MAX_UPINT);
    void SetText(const wchar_t *pstring, UPInt length = GFC_MAX_UPINT);

    void ParseHtml(const GFxString &strArg, bool condenseWhiteArg,
                   GFxStyledText::HTMLImageTagInfoArray *imgInfoArrArg = NULL,
                   const GFxTextStyleManager *styleMgrArg = NULL)
    {
        ParseHtml(strArg.ToCStr(), strArg.GetLength(), condenseWhiteArg, imgInfoArrArg, styleMgrArg);
    }
    void ParseHtml(const char *putf8Str, UPInt utf8Len, bool condenseWhite,
                   GFxStyledText::HTMLImageTagInfoArray *pimgInfoArr = NULL,
                   const GFxTextStyleManager *pstyleMgr = NULL);
    void ParseHtml(const char *utf8StrArg, UPInt utf8LenArg = GFC_MAX_UPINT,
                   GFxStyledText::HTMLImageTagInfoArray *imgInfoArrArg = NULL,
                   const GFxTextStyleManager *styleMgrArg = NULL)
    {
        ParseHtml(utf8StrArg, utf8LenArg, false, imgInfoArrArg, styleMgrArg);
    }
    void ParseHtml(const wchar_t *pwStr, UPInt strLen = GFC_MAX_UPINT, bool condenseWhite = false,
                   GFxStyledText::HTMLImageTagInfoArray *pimgInfoArr = NULL,
                   const GFxTextStyleManager *pstyleMgr = NULL);

    bool MayHaveUrl() const
    {
        return pDocument->MayHaveUrl();
    }

    void SetTextFormat(const GFxTextFormat &fmt, UPInt startPos = 0, UPInt endPos = GFC_MAX_UPINT);
    void SetParagraphFormat(const GFxTextParagraphFormat &fmt, UPInt startPos = 0, UPInt endPos = GFC_MAX_UPINT);
    void GetTextAndParagraphFormat(GFxTextFormat *destTextFmtArg, GFxTextParagraphFormat *destParaFmtArg,
                                   UPInt startPosArg, UPInt endPosArg = GFC_MAX_UPINT)
    {
        pDocument->GetTextAndParagraphFormat(destTextFmtArg, destParaFmtArg, startPosArg, endPosArg);
    }
    bool GetTextAndParagraphFormat(const GFxTextFormat **pdestTextFmtArg, const GFxTextParagraphFormat **destParaFmtArg,
                                   UPInt osArg)
    {
        return pDocument->GetTextAndParagraphFormat(pdestTextFmtArg, destParaFmtArg, osArg);
    }
    void ClearAndSetTextFormat(const GFxTextFormat &fmtArg, UPInt startPosArg = 0, UPInt endPosArg = GFC_MAX_UPINT)
    {
        pDocument->ClearTextFormat(startPosArg, endPosArg);
        pDocument->SetTextFormat(fmtArg, startPosArg, endPosArg);
    }

    void SetDefaultTextFormat(const GFxTextFormat *defaultTextFmtArg)
    {
        pDocument->SetDefaultTextFormat(defaultTextFmtArg);
    }

    void SetDefaultTextFormat(const GFxTextFormat &defaultTextFmtArg)
    {
        pDocument->SetDefaultTextFormat(defaultTextFmtArg);
    }

    void SetDefaultParagraphFormat(const GFxTextParagraphFormat *defaultParagraphFmtArg)
    {
        pDocument->SetDefaultParagraphFormat(defaultParagraphFmtArg);
    }

    void SetDefaultParagraphFormat(const GFxTextParagraphFormat &defaultParagraphFmtArg)
    {
        pDocument->SetDefaultParagraphFormat(defaultParagraphFmtArg);
    }

    const GFxTextFormat *GetDefaultTextFormat() const
    {
        return pDocument->GetDefaultTextFormat();
    }
    const GFxTextParagraphFormat *GetDefaultParagraphFormat() const
    {
        return pDocument->GetDefaultParagraphFormat();
    }

    void SetDocumentListener(DocumentListener *documentListenerArg)
    {
        pDocumentListener = documentListenerArg;
    }
    DocumentListener *GetDocumentListener() const
    {
        return pDocumentListener;
    }

    void AppendText(const wchar_t *pwStr, UPInt strLen = GFC_MAX_UPINT);
    void AppendText(const char *putf8Str, UPInt utf8Len = GFC_MAX_UPINT);

    void AppendHtml(const wchar_t *pwStr, UPInt strLen = GFC_MAX_UPINT, bool condenseWhite = false);
    void AppendHtml(const char *putf8Str, UPInt utf8Len = GFC_MAX_UPINT, bool condenseWhite = false);

    UPInt InsertText(const wchar_t *pstr, UPInt startPos, UPInt strLen = GFC_MAX_UPINT);
    UPInt ReplaceText(const wchar_t *pstr, UPInt startPos, UPInt endPos, UPInt strLen = GFC_MAX_UPINT);
    void RemoveText(UPInt startPosArg, UPInt endPosArg)
    {
        UPInt lenVar = (endPosArg >= startPosArg) ? endPosArg - startPosArg : 0;
        pDocument->Remove(startPosArg, lenVar);
    }

    UPInt InsertStyledText(const GFxStyledText &textArg, UPInt startPosArg, UPInt strLenArg = GFC_MAX_UPINT)
    {
        return pDocument->InsertStyledText(textArg, startPosArg, strLenArg);
    }

    UPInt EditCommand(CommandType cmdId, const void *command);

    ImageSubstitutor *CreateImageSubstitutor()
    {
        if (!pImageSubstitutor)
            pImageSubstitutor = new ImageSubstitutor;
        return pImageSubstitutor;
    }
    ImageSubstitutor *GetImageSubstitutor() const
    {
        return pImageSubstitutor;
    }
    void ClearImageSubstitutor()
    {
        delete pImageSubstitutor;
        pImageSubstitutor = NULL;
    }
    void Close();

    virtual void OnDocumentChanged(UInt notifyMask);
    virtual void OnDocumentParagraphRemoving(const GFxTextParagraph &para);

    void SetReformatReq()
    {
        RTFlags |= RTFlags_ReformatReq;
    }
    void SetCompleteReformatReq()
    {
        RTFlags |= RTFlags_CompleteReformatReq;
    }

    void Format();

    void PreDisplay(GFxDisplayContext &context, const Matrix &mat, const Cxform &cx, bool focused);
    void Display(GFxDisplayContext &context, const Matrix &mat, const Cxform &cx, bool nextFrame);
    void PostDisplay(GFxDisplayContext &context, const Matrix &mat, const Cxform &cx, bool focused);

    void SetAutoSizeX();
    void ClearAutoSizeX()
    {
        Flags &= (~Flags_AutoSizeX);
    }
    bool IsAutoSizeX() const
    {
        return (Flags & Flags_AutoSizeX);
    }

    void SetAutoSizeY();
    void ClearAutoSizeY()
    {
        Flags &= (~Flags_AutoSizeY);
    }
    bool IsAutoSizeY() const
    {
        return (Flags & Flags_AutoSizeY) != 0;
    }

    void SetMultiline()
    {
        Flags |= Flags_Multiline;
    }
    void ClearMultiline()
    {
        Flags &= (~Flags_Multiline);
    }
    bool IsMultiline() const
    {
        return (Flags & Flags_Multiline) != 0;
    }

    void SetWordWrap();
    void ClearWordWrap();
    bool IsWordWrap() const
    {
        return (Flags & Flags_WordWrap) != 0;
    }

    void SetPasswordMode()
    {
        Flags |= Flags_PasswordMode;
    }
    void ClearPasswordMode()
    {
        Flags &= (~Flags_PasswordMode);
    }
    bool IsPasswordMode() const
    {
        return (Flags & Flags_PasswordMode) != 0;
    }

    void SetUseDeviceFont()
    {
        Flags |= Flags_UseDeviceFont;
    }
    void ClearUseDeviceFont()
    {
        Flags &= (~Flags_UseDeviceFont);
    }
    bool DoesUseDeviceFont() const
    {
        return (Flags & Flags_UseDeviceFont) != 0;
    }

    void SetAAForReadability()
    {
        Flags |= Flags_AAReadability;
    }
    void ClearAAForReadability()
    {
        Flags &= (~Flags_AAReadability);
    }
    bool IsAAForReadability() const
    {
        return (Flags & Flags_AAReadability) != 0;
    }

    void SetAutoFit()
    {
        Flags |= Flags_AutoFit;
    }
    void ClearAutoFit()
    {
        Flags &= (~Flags_AutoFit);
    }
    bool IsAutoFit() const
    {
        return (Flags & Flags_AutoFit) != 0;
    }

    void SetFilters(const GFxTextFilter &fArg)
    {
        Filter = fArg;
    }
    void SetDefaultShadow()
    {
        Filter.SetDefaultShadow();
    }
    void EnableSoftShadow()
    {
        Filter.ShadowFlags &= ~GFxTextFieldParam::ShadowDisabled;
    }
    void DisableSoftShadow()
    {
        Filter.ShadowFlags |= GFxTextFieldParam::ShadowDisabled;
    }

    void SetBlurX(Float vArg)
    {
        Filter.BlurX = Filter.FloatToFixed44(vArg);
    }
    Float GetBlurX() const
    {
        return Filter.Fixed44toFloat(Filter.BlurX);
    }

    void SetBlurY(Float vArg)
    {
        Filter.BlurY = Filter.FloatToFixed44(vArg);
    }
    Float GetBlurY() const
    {
        return Filter.Fixed44toFloat(Filter.BlurY);
    }

    void SetBlurStrength(Float vArg)
    {
        Filter.BlurStrength = Filter.FloatToFixed44(vArg);
    }
    Float GetBlurStrength() const
    {
        return Filter.Fixed44toFloat(Filter.BlurStrength);
    }

    void SetShadowBlurX(Float vArg)
    {
        Filter.ShadowBlurX = Filter.FloatToFixed44(vArg);
    }
    Float GetShadowBlurX() const
    {
        return Filter.Fixed44toFloat(Filter.ShadowBlurX);
    }

    void SetShadowBlurY(Float vArg)
    {
        Filter.ShadowBlurY = Filter.FloatToFixed44(vArg);
    }
    Float GetShadowBlurY() const
    {
        return Filter.Fixed44toFloat(Filter.ShadowBlurY);
    }

    void SetShadowStrength(Float vArg)
    {
        Filter.ShadowStrength = Filter.FloatToFixed44(vArg);
    }
    Float GetShadowStrength() const
    {
        return Filter.Fixed44toFloat(Filter.ShadowStrength);
    }

    void SetKnockOut(bool fArg)
    {
        if (fArg)
            Filter.ShadowFlags |= GFxGlyphParam::KnockOut;
        else
            Filter.ShadowFlags &= ~GFxGlyphParam::KnockOut;
    }
    bool IsKnockOut() const
    {
        return (Filter.ShadowFlags & GFxGlyphParam::KnockOut) != 0;
    }

    void SetHideObject(bool fArg)
    {
        if (fArg)
            Filter.ShadowFlags |= GFxGlyphParam::HideObject;
        else
            Filter.ShadowFlags &= ~GFxGlyphParam::HideObject;
    }
    bool IsHiddenObject() const
    {
        return (Filter.ShadowFlags & GFxGlyphParam::HideObject) != 0;
    }

    void SetShadowQuality(UInt vArg)
    {
        if (vArg > 1)
            Filter.ShadowFlags |= GFxGlyphParam::FineBlur;
        else
            Filter.ShadowFlags &= ~GFxGlyphParam::FineBlur;
    }
    UInt GetShadowQuality() const
    {
        return (Filter.ShadowFlags & GFxGlyphParam::FineBlur) ? 2 : 1;
    }

    void SetShadowAngle(Float aArg)
    {
        Filter.ShadowAngle = SInt16(fmodf(aArg, 360) * 10);
        Filter.UpdateShadowOffset();
    }
    Float GetShadowAngle() const
    {
        return Float(Filter.ShadowAngle) / 10.0f;
    }

    void SetShadowDistance(Float dArg)
    {
        Filter.ShadowDistance = SInt16(dArg * 20);
        Filter.UpdateShadowOffset();
    }
    Float GetShadowDistance() const
    {
        return Float(Filter.ShadowDistance) / 20.0f;
    }

    void SetShadowColor(UInt cArg)
    {
        Filter.ShadowColor = (cArg & 0xFFFFFFu) | Filter.ShadowAlpha << 24;
    }
    UInt GetShadowColor() const
    {
        return Filter.ShadowColor.ToColor32() & 0xFFFFFFu;
    }

    void SetShadowAlpha(Float aArg)
    {
        Filter.ShadowAlpha = UByte(GTL::gclamp(aArg * 255.0f, 0.0f, 255.0f));
        Filter.ShadowColor.SetAlpha(Filter.ShadowAlpha);
    }
    Float GetShadowAlpha() const
    {
        return Float(Filter.ShadowAlpha) / 255.0f;
    }

    void SetViewRect(const GRectF &rectArg)
    {
        SetViewRect(rectArg, UseExternally);
    }
    const GRectF &GetViewRect();

    const GRectF &GetTextRect() const
    {
        return LineBuffer.Geom.VisibleRect;
    }

    bool SetHScrollOffset(UInt hscroll);
    bool SetVScrollOffset(UInt vscroll);

    UInt GetHScrollOffset();
    UInt GetVScrollOffset();

    Float GetTextWidth();
    Float GetTextHeight();
    UInt GetLinesCount();

    UInt GetMaxHScroll();
    UInt GetMaxVScroll();

    void SetMaxLength(UPInt maxLenArg)
    {
        MaxLength = UInt(maxLenArg);
    }
    UPInt GetMaxLength() const
    {
        return MaxLength;
    }
    bool HasMaxLength() const
    {
        return MaxLength != 0;
    }

    bool ForceReformat();

    void SetAlignment(ViewAlignment alignmentArg)
    {
        AlignProps =
            (UByte)((AlignProps & ~(Align_Mask << Align_Shift)) | ((alignmentArg & Align_Mask) << Align_Shift));
        SetReformatReq();
    }
    ViewAlignment GetAlignment() const
    {
        return ViewAlignment((AlignProps >> Align_Shift) & Align_Mask);
    }

    void SetVAlignment(ViewVAlignment valignmentArg)
    {
        AlignProps =
            (UByte)((AlignProps & ~(VAlign_Mask << VAlign_Shift)) | ((valignmentArg & VAlign_Mask) << VAlign_Shift));
        SetReformatReq();
    }
    ViewVAlignment GetVAlignment() const
    {
        return ViewVAlignment((AlignProps >> VAlign_Shift) & VAlign_Mask);
    }

    void SetTextAutoSize(ViewTextAutoSize valignmentArg)
    {
        AlignProps = (UByte)((AlignProps & ~(TAS_Mask << TAS_Shift)) | ((valignmentArg & TAS_Mask) << TAS_Shift));
        SetReformatReq();
    }
    ViewTextAutoSize GetTextAutoSize() const
    {
        return ViewTextAutoSize((AlignProps >> TAS_Shift) & TAS_Mask);
    }

    bool IsUrlAtPoint(Float x, Float y, GRange *purlPosRange = NULL);

    void SetFontScaleFactor(Float f);
    Float GetFontScaleFactor() const
    {
        return TwipsToPixels((Float)FontScaleFactor);
    }
    bool HasFontScaleFactor() const
    {
        return (RTFlags & RTFlags_HasFontScaleFactor) != 0;
    }

    UPInt GetCharIndexAtPoint(Float x, Float y);

    UPInt GetCursorPosAtPoint(Float x, Float y);

    UPInt GetCursorPosInLine(UInt lineIndex, Float x);

    UPInt GetFirstCharInParagraph(UPInt indexOfChar);

    UInt GetLineIndexAtPoint(Float x, Float y);

    UInt GetLineIndexOfChar(UPInt indexOfChar);

    UPInt GetLineOffset(UInt lineIndex);

    UPInt GetLineLength(UInt lineIndex, bool *phasNewLine = NULL);

    const wchar_t *GetLineText(UInt lineIndex, UPInt *plen);

    struct LineMetrics
    {
        UInt Width, Height;
        UInt Ascent, Descent;
        SInt FirstCharXOff;
        SInt Leading;
    };

    bool GetLineMetrics(UInt lineIndex, LineMetrics *pmetrics);

    bool GetCharBoundaries(GRectF *pCharRect, UPInt indexOfChar);

    bool GetExactCharBoundaries(GRectF *pCharRect, UPInt indexOfChar);

    UInt GetBottomVScroll();
    bool SetBottomVScroll(UInt newBottomMostLine);

    GFxTextEditorKit *CreateEditorKit();
    GFxTextEditorKit *GetEditorKit()
    {
        return pEditorKit;
    };
    const GFxTextEditorKit *GetEditorKit() const
    {
        return pEditorKit;
    };
    bool HasEditorKit() const
    {
        return (pEditorKit.GetPtr() != NULL);
    }
    bool IsReadOnly() const;

    unsigned char NewLineChar() const
    {
        return pDocument->NewLineChar();
    }
    const char *NewLineStr() const
    {
        return pDocument->NewLineStr();
    }
    void SetCompressCRLF()
    {
        RTFlags |= RTFlags_CompressCRLF;
    }
    void ClearCompressCRLF()
    {
        RTFlags &= (~RTFlags_CompressCRLF);
    }
    bool DoesCompressCRLF() const
    {
        return (RTFlags & RTFlags_CompressCRLF) != 0;
    }

    bool AddHighlight(GFxTextHighlightDesc *pdesc);
    bool RemoveHighlight(int id);
    GFxTextHighlighter *GetHighlighterManager() const
    {
        return (pHighlight) ? &pHighlight->HighlightManager : NULL;
    }
    void UpdateHighlight(const GFxTextHighlightDesc &desc);

#ifdef GFC_BUILD_DEBUG
    void Dump()
    {
        ForceReformat();
        LineBuffer.Dump();
    }
#endif
  protected:
    GFxTextHighlighter *CreateHighlighterManager();

    void SetSelection(UPInt startPos, UPInt endPos);
    void ClearSelection()
    {
        SetSelection(0, 0);
    }

    UPInt GetBeginSelection() const
    {
        return GTL::gpmin(BeginSelection, EndSelection);
    }
    UPInt GetEndSelection() const
    {
        return GTL::gpmax(BeginSelection, EndSelection);
    }
    void SetBeginSelection(UPInt begSelArg)
    {
        SetSelection(begSelArg, EndSelection);
    }
    void SetEndSelection(UPInt endSelArg)
    {
        SetSelection(BeginSelection, endSelArg);
    }
    void SetSelectionTextColor(UInt32 color);
    void SetSelectionBackgroundColor(UInt32 color);
    UInt32 GetSelectionTextColor() const;
    UInt32 GetSelectionBackgroundColor() const;

  protected:
    class DocumentText : public GFxStyledText
    {
        GFxTextDocView *pDocument;

      public:
        DocumentText(GFxTextDocView *docArg, GFxTextAllocator *allocatorArg)
            : GFxStyledText(allocatorArg), pDocument(docArg)
        {
        }
        virtual void OnParagraphRemoving(const GFxTextParagraph &para);
        virtual void OnTextInserting(UPInt startPos, UPInt length, const wchar_t *ptxt);
        virtual void OnTextInserting(UPInt startPos, UPInt length, const char *ptxt);
        virtual void OnTextRemoving(UPInt startPos, UPInt length);
    };
    GPtr<DocumentText> pDocument;
    GPtr<GFxFontManager> pFontManager;
    GPtr<DocumentListener> pDocumentListener;

    struct HighlightDesc : public GNewOverrideBase
    {
        GFxTextHighlighter HighlightManager;
        GFxDrawingContext BackgroundDrawing;
        Float HScrollOffset;
        Float VScrollOffset;
        UInt16 FormatCounter;

        HighlightDesc() : HScrollOffset(-1), VScrollOffset(-1), FormatCounter(0)
        {
        }

        void DrawBackground(GFxTextDocView &document, GFxDisplayContext &context, const Matrix &mat, const Cxform &cx);
        void Invalidate()
        {
            HighlightManager.Invalidate();
        }
        bool IsValid() const
        {
            return HighlightManager.IsValid();
        }
    } *pHighlight;

    ImageSubstitutor *pImageSubstitutor;
    UPInt BeginSelection, EndSelection;
    GFxTextLineBuffer LineBuffer;
    GRectF ViewRect;
    UInt TextWidth;
    UInt TextHeight;
    UInt MaxLength;
    CachedPrimValue<UInt> MaxVScroll;

    GPtr<GFxTextEditorKit> pEditorKit;
    GFxTextFilter Filter;
    GPtr<GFxLog> pLog;
    UInt16 FormatCounter;
    UInt16 FontScaleFactor;
    UInt8 AlignProps;

    enum
    {
        Flags_AutoSizeX = 0x1,
        Flags_AutoSizeY = 0x2,
        Flags_Multiline = 0x4,
        Flags_WordWrap = 0x8,
        Flags_PasswordMode = 0x10,
        Flags_UseDeviceFont = 0x20,
        Flags_AAReadability = 0x40,
        Flags_AutoFit = 0x80
    };
    UInt8 Flags;
    enum
    {
        RTFlags_ReformatReq = 0x1,
        RTFlags_CompleteReformatReq = 0x2,
        RTFlags_HasFontScaleFactor = 0x4,
        RTFlags_CompressCRLF = 0x8,
        RTFlags_FontErrorDetected = 0x10
    };
    UInt8 RTFlags;
};

#endif
