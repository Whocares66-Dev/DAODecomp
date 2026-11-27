// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR /DWIN32 /DNDEBUG /D_WINDOWS
#include "gfx/GUTF8Util.h"

#include "gfx/GRenderer.h"

#include "gfx/GFxCharacter.h"
#include "gfx/GFxShape.h"
#include "gfx/GFxShapeCharacterDef.h"
#include "gfx/GFxStream.h"
#include "gfx/GFxLog.h"
#include "gfx/GFxFontResource.h"
#include "gfx/GFxText.h"
#include "gfx/Text/GFxTextDocView.h"
#include "gfx/GFxTextFormat.h"
#include "gfx/GFxAsBroadcaster.h"

#include "gfx/GFxNumber.h"
#include "gfx/GFxRectangle.h"
#include "gfx/GFxMouse.h"

#include "gfx/GFxPlayerImpl.h"
#include "gfx/GFxSprite.h"

#include "gfx/GFxDisplayContext.h"
#include "gfx/GFxLoadProcess.h"

#include "gfx/GFxBitmapData.h"
#include "gfx/GFxShape.h"
#include "gfx/GFxArray.h"
#include "gfx/GFxIMEManager.h"
#include "gfx/GASStyleSheetProto.h"

GFxEditTextCharacterDef::GFxEditTextCharacterDef()
:
FontId(0),
TextHeight(1.0f),
MaxLength(0),
LeftMargin(0.0f),
RightMargin(0.0f),
Indent(0.0f),
Leading(0.0f),
Flags(0),
Alignment(ALIGN_LEFT)
{
    Color.SetColor(0, 0, 0, 255);
    TextRect.Clear();
}
GFxEditTextCharacterDef::~GFxEditTextCharacterDef()
{
}

void GFxEditTextCharacterDef::Read(GFxLoadProcess* pArg, GFxTagType tagTypeArg)
{
    GUNUSED(tagTypeArg);
    GASSERT(tagTypeArg == GFxTag_DefineEditText);
    GFxStream* inVar = pArg->GetStream();

    inVar->ReadRect(&TextRect);

    inVar->LogParse("  TextRect = { l: %f, t: %f, r: %f, b: %f }\n",
    (float)TextRect.Left, (float)TextRect.Top, (float)TextRect.Right, (float)TextRect.Bottom);

    inVar->Align();
    bool hasTextVar = inVar->ReadUInt(1) ? true : false;
    SetWordWrap(inVar->ReadUInt(1) != 0);
    SetMultiline(inVar->ReadUInt(1) != 0);
    SetPassword(inVar->ReadUInt(1) != 0);
    SetReadOnly(inVar->ReadUInt(1) != 0);

    inVar->LogParse("  WordWrap = %d, Multiline = %d, Password = %d, ReadOnly = %d\n",
    (int)IsWordWrap(), (int)IsMultiline(), (int)IsPassword(), (int)IsReadOnly());

    bool hasColorVar = inVar->ReadUInt(1) ? true : false;
    bool hasMaxLengthVar = inVar->ReadUInt(1) ? true : false;
    bool hasFontVar = inVar->ReadUInt(1) ? true : false;

    inVar->ReadUInt(1);
    SetAutoSize(inVar->ReadUInt(1) != 0);
    bool hasLayoutVar = inVar->ReadUInt(1) ? true : false;
    SetSelectable(inVar->ReadUInt(1) == 0);
    SetBorder(inVar->ReadUInt(1) != 0);
    inVar->ReadUInt(1);

    SetHtml(inVar->ReadUInt(1) != 0);
    SetUseDeviceFont(inVar->ReadUInt(1) == 0);

    inVar->LogParse("  AutoSize = %d, Selectable = %d, Border = %d, Html = %d, UseDeviceFont = %d\n",
    (int)IsAutoSize(), (int)IsSelectable(), (int)IsBorder(), (int)IsHtml(), (int)DoesUseDeviceFont());

    if (hasFontVar)
    {
        FontId = GFxResourceId(inVar->ReadU16());
        TextHeight = (Float) inVar->ReadU16();
        inVar->LogParse("  HasFont: font id = %d\n", FontId.GetIdIndex());

        GFxResourceHandle hresVar;
        pArg->GetResourceHandle(&hresVar, FontId);
        pFont.SetFromHandle(hresVar);
    }

    if (hasColorVar)
    {
        inVar->ReadRgba(&Color);
        inVar->LogParse("  HasColor\n");
    }

    if (hasMaxLengthVar)
    {
        MaxLength = inVar->ReadU16();
        inVar->LogParse("  HasMaxLength: len = %d\n", MaxLength);
    }

    if (hasLayoutVar)
    {
        SetHasLayout();
        Alignment = (alignment) inVar->ReadU8();
        LeftMargin = (Float) inVar->ReadU16();
        RightMargin = (Float) inVar->ReadU16();
        Indent = (Float) inVar->ReadS16();
        Leading = (Float) inVar->ReadS16();
        inVar->LogParse("  HasLayout: alignment = %d, leftmarg = %f, rightmarg = %f, indent = %f, leading = %f\n",
        (int)Alignment, LeftMargin, RightMargin, Indent, Leading);
    }

    char* nameVar = inVar->ReadString();
    VariableName = nameVar;
    GFREE(nameVar);

    if (hasTextVar)
    {
        char* strVar = inVar->ReadString();
        DefaultText = strVar;
        GFREE(strVar);
    }
    inVar->LogParse("EditTextChar, varname = %s, text = %s\n",
    VariableName.ToCStr(), DefaultText.ToCStr());
}

void GFxEditTextCharacterDef::InitEmptyTextDef()
{
    SetEmptyTextDef();

    Color = GColor((UByte)0, (UByte)0, (UByte)0, (UByte)255);
    TextHeight = PixelsToTwips(12.f);
    SetReadOnly();
    SetSelectable();
    SetUseDeviceFont();
    SetAAForReadability();

}

class GFxEditTextCharacter : public GASTextField
{
    friend class GASTextFieldProto;

    GFxEditTextCharacterDef* pDef;
    GPtr<GFxTextDocView> pDocument;
    GFxResourceBinding* pBinding;

    enum
    {
        Flags_AutoSize = 0x1,
        Flags_Html = 0x2,
        Flags_Password = 0x4,
        Flags_NoTranslate = 0x8,
        Flags_CondenseWhite = 0x10,
        Flags_HandCursor = 0x20,
        Flags_NextFrame = 0x40,
        Flags_MouseWheelEnabled = 0x80,
        Flags_UseRichClipboard = 0x100,
        Flags_AlwaysShowSelection = 0x200,
        Flags_NoAutoSelection = 0x400,
        Flags_IMEDisabled = 0x800,
        Flags_VerticalAutoSizeSet = 0x2000
    };

    struct CSSHolder : public GNewOverrideBase
    {
        GPtr<GASStyleSheetObject> pASStyleSheet;
        GTL::garray<int> unk04;
        UByte pad10[0x20];
    };

    template<class T>
    class GAutoPtr
    {
        T* pObject;
        mutable bool Owner;
    public:
        GAutoPtr(T* p = NULL) : pObject(p), Owner(p != NULL) {}
        ~GAutoPtr() { if (pObject && Owner) delete pObject; }
        GAutoPtr<T>& operator=(T* p)
        {
            if (pObject != p)
            {
                if (pObject && Owner)
                {
                    Owner = false;
                    delete pObject;
                }
                pObject = p;
            }
            Owner = (p != NULL);
            return *this;
        }
        T* operator->() const { return pObject; }
        bool operator!() const { return pObject == NULL; }
        operator bool() const { return pObject != NULL; }
        T* GetPtr() const { return pObject; }
    };

    GFxEditTextCharacterDef::alignment Alignment;
    GColor BackgroundColor;
    GColor BorderColor;

    GASString VariableName;

    GASValue VariableVal;
    UInt16 Flags;
    GFxString HtmlText;
    GAutoPtr<CSSHolder> pCSS;

    bool HasStyleSheet() const { return pCSS && pCSS->pASStyleSheet; }

    inline void SetDirtyFlag()
    {
        GFxMovieRoot* rootVar = GetMovieRoot();
        if (rootVar)
        rootVar->SetDirtyFlag();
    }

    void SetAutoSize(bool vArg = true) { (vArg) ? Flags |= Flags_AutoSize : Flags &= (~Flags_AutoSize); }
    void ClearAutoSize() { SetAutoSize(false); }
    bool IsAutoSize() const { return (Flags & Flags_AutoSize) != 0; }

    void SetHtml(bool vArg = true) { (vArg) ? Flags |= Flags_Html : Flags &= (~Flags_Html); }
    void ClearHtml() { SetHtml(false); }
    bool IsHtml() const { return (Flags & Flags_Html) != 0; }

    void SetPassword(bool vArg = true) { (vArg) ? Flags |= Flags_Password : Flags &= (~Flags_Password); }
    void ClearPassword() { SetPassword(false); }
    bool IsPassword() const { return (Flags & Flags_Password) != 0; }

    void SetCondenseWhite(bool vArg = true) { (vArg) ? Flags |= Flags_CondenseWhite : Flags &= (~Flags_CondenseWhite); }
    void ClearCondenseWhite() { SetCondenseWhite(false); }
    bool IsCondenseWhite() const { return (Flags & Flags_CondenseWhite) != 0; }

    void SetHandCursor(bool vArg = true) { (vArg) ? Flags |= Flags_HandCursor : Flags &= (~Flags_HandCursor); }
    void ClearHandCursor() { SetHandCursor(false); }
    bool IsHandCursor() const { return (Flags & Flags_HandCursor) != 0; }

    void SetMouseWheelEnabled(bool vArg = true) { (vArg) ? Flags |= Flags_MouseWheelEnabled : Flags &= (~Flags_MouseWheelEnabled); }
    void ClearMouseWheelEnabled() { SetMouseWheelEnabled(false); }
    bool IsMouseWheelEnabled() const { return (Flags & Flags_MouseWheelEnabled) != 0; }

    void SetSelectable(bool vArg = true)
    {
        GASSERT(pDocument);
        GFxTextEditorKit* editorVar = pDocument->GetEditorKit();
        if (vArg)
        {
            editorVar = CreateEditorKit();
            editorVar->SetSelectable();
        }
        else
        {
            if (editorVar)
            editorVar->ClearSelectable();
        }
    }
    void ClearSelectable() { SetSelectable(false); }
    bool IsSelectable() const { return (pDocument->GetEditorKit()) ? pDocument->GetEditorKit()->IsSelectable() : pDef->IsSelectable(); }

    void SetNoTranslate(bool vArg = true) { (vArg) ? Flags |= Flags_NoTranslate : Flags &= (~Flags_NoTranslate); }
    void ClearNoTranslate() { SetNoTranslate(false); }
    bool IsNoTranslate() const { return (Flags & Flags_NoTranslate) != 0; }

    bool IsReadOnly() const { return (pDocument->GetEditorKit()) ? pDocument->GetEditorKit()->IsReadOnly() : pDef->IsReadOnly(); }

    void SetUseRichClipboard(bool vArg = true) { (vArg) ? Flags |= Flags_UseRichClipboard : Flags &= (~Flags_UseRichClipboard); }
    void ClearUseRichClipboard() { SetUseRichClipboard(false); }
    bool DoesUseRichClipboard() const { return (Flags & Flags_UseRichClipboard) != 0; }

    void SetAlwaysShowSelection(bool vArg = true) { (vArg) ? Flags |= Flags_AlwaysShowSelection : Flags &= (~Flags_AlwaysShowSelection); }
    void ClearAlwaysShowSelection() { SetAlwaysShowSelection(false); }
    bool DoesAlwaysShowSelection() const { return (Flags & Flags_AlwaysShowSelection) != 0; }

    void SetNoAutoSelection(bool vArg = true) { (vArg) ? Flags |= Flags_NoAutoSelection : Flags &= (~Flags_NoAutoSelection); }
    void ClearNoAutoSelection() { SetNoAutoSelection(false); }
    bool IsNoAutoSelection() const { return (Flags & Flags_NoAutoSelection) != 0; }

    void SetIMEDisabledFlag(bool vArg = true) { (vArg) ? Flags |= Flags_IMEDisabled : Flags &= (~Flags_IMEDisabled); }
    void ClearIMEDisabledFlag() { SetIMEDisabledFlag(false); }
    bool IsIMEDisabledFlag() const { return (Flags & Flags_IMEDisabled) != 0; }

    void SetVerticalAutoSizeFlag(bool vArg = true) { (vArg) ? Flags |= Flags_VerticalAutoSizeSet : Flags &= (~Flags_VerticalAutoSizeSet); }

    GFxTextEditorKit* CreateEditorKit()
    {
        GASSERT(pDocument);
        GFxTextEditorKit* editorVar = pDocument->GetEditorKit();
        if (editorVar == NULL)
        {
            editorVar = pDocument->CreateEditorKit();
            if (pDef->IsReadOnly())
            editorVar->SetReadOnly();
            if (pDef->IsSelectable())
            editorVar->SetSelectable();

            GPtr<GFxTextClipboard> clipBoardVar = GetMovieRoot()->GetSharedImpl()->GetTextClipboard();
            editorVar->SetClipboard(clipBoardVar);
            GPtr<GFxTextKeyMap> keymapVar = GetMovieRoot()->GetSharedImpl()->GetTextKeyMap();
            editorVar->SetKeyMap(keymapVar);

            if (DoesUseRichClipboard())
            editorVar->SetUseRichClipboard();
            else
            editorVar->ClearUseRichClipboard();
        }
        return editorVar;
    }

    class TextDocumentListener : public GFxTextDocView::DocumentListener
    {
        GFxEditTextCharacter* GetTextField()
        {
            return (GFxEditTextCharacter*)(((UByte*)this) -
            ((UByte*)&(((GFxEditTextCharacter*)this)->TextDocListener) -
            (UByte*)((GFxEditTextCharacter*)this)) );
        }
        public:
        TextDocumentListener() :
        DocumentListener(Mask_All & (~Mask_OnLineFormat))
        {
            GPtr<GFxTranslator> transVar = GetTextField()->GetMovieRoot()->GetTranslator();
            if (transVar)
            {
                if (transVar->HandlesCustomWordWrapping())
                {
                    HandlersMask |= Mask_OnLineFormat;
                }
            }
        }

        static void BroadcastMessage(const GASFnCall& fnArg)
        {
            GASString eventNameVar(fnArg.Arg(0).ToString(fnArg.Env));
            GASAsBroadcaster::BroadcastMessage(fnArg.Env, fnArg.ThisPtr, eventNameVar, fnArg.NArgs - 1, fnArg.Env->GetTopIndex() - 1);
        }
        void OnScroll(GFxTextDocView&)
        {
            GFxEditTextCharacter* textFieldVar = GetTextField();
            GASEnvironment* envVar = textFieldVar->GetASEnvironment();
            GFxMovieRoot::ActionEntry aeVar;
            aeVar.SetAction(textFieldVar, BroadcastMessage, NULL);
            if (!envVar->GetMovieRoot()->HasActionEntry(aeVar))
            {
                GASValueArray aramsVar;
                aramsVar.push_back(GASValue(envVar->CreateConstString("onScroller")));
                aramsVar.push_back(GASValue(textFieldVar));
                envVar->GetMovieRoot()->InsertEmptyAction()->SetAction(textFieldVar, BroadcastMessage, &aramsVar);
            }
        }

        virtual void View_OnHScroll(GFxTextDocView& viewArg, UInt newScrollArg)
        {
            GUNUSED(newScrollArg);
            OnScroll(viewArg);
        }
        virtual void View_OnVScroll(GFxTextDocView& viewArg, UInt newScrollArg)
        {
            GUNUSED(newScrollArg);
            OnScroll(viewArg);
        }
        virtual void View_OnMaxScrollChanged(GFxTextDocView& viewArg)
        {
            OnScroll(viewArg);
        }
        virtual bool View_OnLineFormat(GFxTextDocView&, GFxTextDocView::LineFormatDesc& descArg)
        {
            GPtr<GFxTranslator> transVar = GetTextField()->GetMovieRoot()->GetTranslator();
            if (transVar)
            {
                GFxTranslator::LineFormatDesc tdescVar;
                tdescVar.CurrentLineWidth = TwipsToPixels(descArg.CurrentLineWidth);
                tdescVar.DashSymbolWidth = TwipsToPixels(descArg.DashSymbolWidth);
                tdescVar.LineStartPos = descArg.LineStartPos;
                tdescVar.LineWidthBeforeWordWrap = TwipsToPixels(descArg.LineWidthBeforeWordWrap);
                tdescVar.NumCharsInLine = descArg.NumCharsInLine;
                tdescVar.pWidths = descArg.pWidths;
                tdescVar.pParaText = descArg.pParaText;
                tdescVar.ParaTextLen = descArg.ParaTextLen;
                tdescVar.ProposedWordWrapPoint = descArg.ProposedWordWrapPoint;
                tdescVar.VisibleRectWidth = TwipsToPixels(descArg.VisibleRectWidth);
                tdescVar.UseHyphenation = descArg.UseHyphenation;

                for (UPInt iVar = 0; iVar < tdescVar.NumCharsInLine; ++iVar)
                descArg.pWidths[iVar] = TwipsToPixels(descArg.pWidths[iVar]);
                if (transVar->OnWordWrapping(&tdescVar))
                {
                    descArg.ProposedWordWrapPoint = tdescVar.ProposedWordWrapPoint;
                    descArg.UseHyphenation = tdescVar.UseHyphenation;
                    return true;
                }
            }
            return false;
        }
        virtual void View_OnChanged(GFxTextDocView&)
        {
            GFxEditTextCharacter* editCharVar = GetTextField();
            editCharVar->SetDirtyFlag();
        }

        virtual void Editor_OnChanged(GFxTextEditorKit& editorArg)
        {
            GUNUSED(editorArg);
            GFxEditTextCharacter* editCharVar = GetTextField();
            editCharVar->NotifyChanged();
        }
    } TextDocListener;

    struct ShadowParams : public GNewOverrideBase
    {
        GColor ShadowColor;
        GASString ShadowStyleStr;
        GTL::garray<GPointF> ShadowOffsets;
        GTL::garray<GPointF> TextOffsets;

        ShadowParams(GASStringContext* scArg)
        : ShadowStyleStr(scArg->GetBuiltin(GASBuiltin_empty_))
        {
            ShadowColor = GColor(0,0,0,255);
        }
    };

    ShadowParams *pShadow;
    GPtr<GASTextFieldObject> ASTextFieldObj;
    GFxStringHash<GPtr<GFxTextImageDesc> >* pImageDescAssoc;

    void ProceedImageSubstitution(const GASFnCall& fn, int idx, const GASValue* pve);
    public:

    static void SetTextFormat(const GASFnCall& fn);
    static void SetNewTextFormat(const GASFnCall& fn);
    static void GetTextFormat(const GASFnCall& fn);
    static void GetNewTextFormat(const GASFnCall& fn);
    static void ReplaceSel(const GASFnCall& fn);
    static void ReplaceText(const GASFnCall& fn);
    static void RemoveTextField(const GASFnCall& fn);

    static void GetCharBoundaries(const GASFnCall& fn);
    static void GetCharIndexAtPoint(const GASFnCall& fn);
    static void GetExactCharBoundaries(const GASFnCall& fn);
    static void GetLineIndexAtPoint(const GASFnCall& fn);
    static void GetLineIndexOfChar(const GASFnCall& fn);
    static void GetLineOffset(const GASFnCall& fn);
    static void GetLineLength(const GASFnCall& fn);
    static void GetLineMetrics(const GASFnCall& fn);
    static void GetLineText(const GASFnCall& fn);
    static void GetFirstCharInParagraph(const GASFnCall& fn);
    static void SetImageSubstitutions(const GASFnCall& fn);
    static void UpdateImageSubstitution(const GASFnCall& fn);
    static void AppendText(const GASFnCall& fn);
    static void AppendHtml(const GASFnCall& fn);
    static void CopyToClipboard(const GASFnCall& fn);
    static void CutToClipboard(const GASFnCall& fn);
    static void PasteFromClipboard(const GASFnCall& fn);

    GFxEditTextCharacter(GFxEditTextCharacterDef* defArg, GFxMovieDefImpl *bindingDefImplArg,
    GFxASCharacter* arentArg, GFxResourceId idArg)
    :
    GASTextField(bindingDefImplArg, arentArg, idArg),
    pDef(defArg),
    VariableName(arentArg->GetASEnvironment()->CreateString(defArg->VariableName))
    {
        GASSERT(arentArg);
        GASSERT(pDef);
        pImageDescAssoc = NULL;
        pBinding = &bindingDefImplArg->GetResourceBinding();

        Flags = 0;

        Alignment = defArg->Alignment;
        SetPassword(defArg->IsPassword());
        SetHtml(defArg->IsHtml());
        SetMouseWheelEnabled(true);
        pShadow = 0;

        BackgroundColor = GColor(255, 255, 255, 0);
        BorderColor = GColor(0,0,0,0);
        if (defArg->IsBorder())
        {
            BackgroundColor.SetAlpha(255);
            BorderColor.SetAlpha(255);
        }

        ASTextFieldObj = *new GASTextFieldObject(GetGC(), this);

        pProto = ASTextFieldObj->Get__proto__();

        GASAsBroadcaster::InitializeInstance(arentArg->GetASEnvironment()->GetSC(), this);
        GASAsBroadcaster::AddListener(arentArg->GetASEnvironment(), this, this);

        pDocument = *new GFxTextDocView(arentArg->GetFontManager(), GetLog());
        pDocument->SetDocumentListener(&TextDocListener);
        pDocument->GetStyledText()->SetNewLine0D();

        SetInitialFormatsAsDefault();

        if (defArg->MaxLength > 0)
        pDocument->SetMaxLength(UPInt(defArg->MaxLength));

        pDocument->SetViewRect(defArg->TextRect);
        if (defArg->DoesUseDeviceFont())
        {
            pDocument->SetUseDeviceFont();
            pDocument->SetAAForReadability();
        }
        if (defArg->IsMultiline())
        pDocument->SetMultiline();
        else
        pDocument->ClearMultiline();
        const bool autoSizeByXVar = (defArg->IsAutoSize() && !(defArg->IsWordWrap() && defArg->IsMultiline()));
        const bool autoSizeByYVar = (defArg->IsAutoSize() );
        if (autoSizeByXVar)
        pDocument->SetAutoSizeX();
        if (autoSizeByYVar)
        pDocument->SetAutoSizeY();
        if (defArg->IsWordWrap())
        pDocument->SetWordWrap();
        if (IsPassword())
        pDocument->SetPasswordMode();
        if (pDef->IsAAForReadability())
        pDocument->SetAAForReadability();
        if (!IsReadOnly() || pDef->IsSelectable())
        {
            CreateEditorKit();
        }

        if (pDef->DefaultText.GetLength() > 0)
        {
            bool varExistsVar = false;

            if (!VariableName.IsEmpty())
            {
                GASEnvironment* envVar = GetASEnvironment();
                if (envVar)
                {
                    GASValue valVar;
                    varExistsVar = envVar->GetVariable(VariableName, &valVar);
                }
            }
            if (!varExistsVar)
            {
                SetTextValue(pDef->DefaultText.ToCStr(), IsHtml());
                UpdateVariable();
            }
        }
        else
        {

            SetTextValue("", IsHtml());
        }

        UpdateTextFromVariable();

        pDocument->Format();

#if 0

        if (pDocument->HasEditorKit())
        {

            GPtr<GFxTextCompositionString> cs = pDocument->GetEditorKit()->CreateCompositionString();
            cs->SetText(L"CCC");
            GFxTextFormat fmt;
            fmt.SetColor(0xFFFF0000);
            cs->GetParagraph().SetTextFormat(fmt);
            cs->SetPosition(2);
        }

        GFxTextHighlightDesc desc;
        desc.StartPos = 0;
        desc.Length = 1;
        desc.Info.SetBackgroundColor(0xFFFF0000);
        pDocument->AddHighlight(&desc);

        desc.StartPos = 1;
        desc.Length = 5;
        desc.Info.SetBackgroundColor(0xFFFF0000);
        pDocument->AddHighlight(&desc);

        desc.StartPos = 8;
        desc.Length = 2;
        desc.Info.SetBackgroundColor(0xFF0FA040);
        pDocument->AddHighlight(&desc);

        desc.StartPos = 9;
        desc.Length = 3;
        desc.Info.SetBackgroundColor(0xFF00FF00);
        pDocument->AddHighlight(&desc);

        desc.StartPos = 9;
        desc.Length = 2;
        desc.Info.SetBackgroundColor(0xFF000020);
        pDocument->AddHighlight(&desc);

        desc.StartPos = 9;
        desc.Length = 1;
        desc.Info.SetBackgroundColor(0xFF814030);
        pDocument->AddHighlight(&desc);

        desc.StartPos = 9;
        desc.Length = 4;
        desc.Info.SetBackgroundColor(0xFF00F000);
        pDocument->AddHighlight(&desc);

        desc.StartPos = 10;
        desc.Length = 4;
        desc.Info.SetBackgroundColor(0xFF00006F);
        desc.Info.SetTextColor(0xFFFF0000);
        pDocument->AddHighlight(&desc);
        desc.Info.ClearTextColor();

        desc.StartPos = 12;
        desc.Length = 4;
        desc.Info.SetBackgroundColor(0xFF00FFFF);
        pDocument->AddHighlight(&desc);

        desc.StartPos = 17;
        desc.Length = 5;
        desc.Info.SetBackgroundColor(0xFFFF00FF);
        pDocument->AddHighlight(&desc);

        desc.StartPos = 17;
        desc.Length = 4;
        desc.Info.SetBackgroundColor(0xFF00FFFF);
        pDocument->AddHighlight(&desc);

        desc.StartPos = 7;
        desc.Length = 2;
        desc.Info.SetBackgroundColor(0xFF568022);
        pDocument->AddHighlight(&desc);

        desc.StartPos = 217;
        desc.Length = 300;
        desc.Info.SetBackgroundColor(0xFF000000);
        desc.Info.SetTextColor(0xFFFFFFFF);
        pDocument->AddHighlight(&desc);

        GFxTextHighlighterRangeIterator it = pDocument->GetHighlighterManager()->GetRangeIterator(0);
        while(!it.IsFinished())
        {
            GFxTextHighlightDesc hd = *it;
            printf("%d %d %d %X\n", hd.StartPos, hd.Length, hd.Id, hd.Info.GetBackgroundColor() );
            ++it;
        }
        {
            GFxTextHighlighterPosIterator it = pDocument->GetHighlighterManager()->GetPosIterator(0, 500);
            while(!it.IsFinished())
            {
                const GFxTextHighlightDesc& hd = *it;
                printf("%d %d bk=%X cl=%X\n", hd.StartPos, hd.Length, hd.Info.GetBackgroundColor(), hd.Info.GetTextColor() );
                ++it;
            }}
#endif
    }

    ~GFxEditTextCharacter()
    {
        ClearIdImageDescAssoc();
        pDocument->Close();
        if (pShadow)
        delete pShadow;
    }

    virtual void SetFilters(const GFxTextFilter& fArg)
    {
        if (pDocument)
        pDocument->SetFilters(fArg);
    }

    virtual GFxCharacterDef* GetCharacterDef() const { return pDef; }

    void GetInitialFormats(GFxTextFormat* textFmtArg, GFxTextParagraphFormat* paraFmtArg)
    {
        textFmtArg->InitByDefaultValues();
        paraFmtArg->InitByDefaultValues();

        if (pDef->FontId.GetIdIndex())
        {

            GFxResourceBindData fontDataVar = pBinding->GetResourceData(pDef->pFont);
            if (!fontDataVar.pResource)
            {
                GPtr<GFxLog> logVar = GetLog();
                if (logVar)
                {
                    logVar->LogError("Error: Resource for font id = %d is not found in text field id = %d, def text = '%s'\n",
                    pDef->FontId.GetIdIndex(), GetId().GetIdIndex(), pDef->DefaultText.ToCStr());
                }
            }
            else if (fontDataVar.pResource->GetResourceType() != GFxResource::RT_Font)
            {
                GPtr<GFxLog> logVar = GetLog();
                if (logVar)
                {
                    logVar->LogError("Error: Font id = %d is referring to non-font resource in text field id = %d, def text = '%s'\n",
                    pDef->FontId.GetIdIndex(), GetId().GetIdIndex(), pDef->DefaultText.ToCStr());
                }
            }
            else
            {
                GFxFontResource* fontVar = (GFxFontResource*)fontDataVar.pResource.GetPtr();
                if (fontVar)
                {
                    textFmtArg->SetFontName(fontVar->GetName());

                    if (!pDef->IsHtml())
                    {
                        textFmtArg->SetBold(fontVar->IsBold());
                        textFmtArg->SetItalic(fontVar->IsItalic());
                        if (!pDef->DoesUseDeviceFont())
                        {
                            GPtr<GFxFontHandle> fontHandleVar = *new GFxFontHandle(NULL, fontVar);
                            textFmtArg->SetFontHandle(fontHandleVar);
                        }
                    }
                }
            }
        }
        textFmtArg->SetFontSizeInTwips(UInt(pDef->TextHeight));
        textFmtArg->SetColor(pDef->Color);

        GFxTextParagraphFormat defaultParagraphFmtVar;
        switch (pDef->Alignment)
        {
            case GFxEditTextCharacterDef::ALIGN_LEFT:
            paraFmtArg->SetAlignment(GFxTextParagraphFormat::Align_Left);
            break;
            case GFxEditTextCharacterDef::ALIGN_RIGHT:
            paraFmtArg->SetAlignment(GFxTextParagraphFormat::Align_Right);
            break;
            case GFxEditTextCharacterDef::ALIGN_CENTER:
            paraFmtArg->SetAlignment(GFxTextParagraphFormat::Align_Center);
            break;
            case GFxEditTextCharacterDef::ALIGN_JUSTIFY:
            paraFmtArg->SetAlignment(GFxTextParagraphFormat::Align_Justify);
            break;
        }
        if (pDef->HasLayout())
        {
            paraFmtArg->SetLeftMargin((UInt)TwipsToPixels(pDef->LeftMargin));
            paraFmtArg->SetRightMargin((UInt)TwipsToPixels(pDef->RightMargin));
            paraFmtArg->SetIndent((SInt)TwipsToPixels(pDef->Indent));
            paraFmtArg->SetLeading((SInt)TwipsToPixels(pDef->Leading));
        }
    }

    void SetInitialFormatsAsDefault()
    {
        GFxTextFormat defaultTextFmtVar;
        GFxTextParagraphFormat defaultParagraphFmtVar;

        const GFxTextFormat* textFmtVar = pDocument->GetDefaultTextFormat();
        const GFxTextParagraphFormat* paraFmtVar = pDocument->GetDefaultParagraphFormat();
        if (!pDef->IsEmptyTextDef())
        {
            GetInitialFormats(&defaultTextFmtVar, &defaultParagraphFmtVar);
            if (textFmtVar)
            defaultTextFmtVar = textFmtVar->Merge(defaultTextFmtVar);
            if (paraFmtVar)
            defaultParagraphFmtVar = paraFmtVar->Merge(defaultParagraphFmtVar);
        }
        else
        {
            if (textFmtVar)
            defaultTextFmtVar = *textFmtVar;
            if (paraFmtVar)
            defaultParagraphFmtVar = *paraFmtVar;

            GFxTextFormat eTextFmtVar;
            GFxTextParagraphFormat eParagraphFmtVar;
            eTextFmtVar.InitByDefaultValues();
            eParagraphFmtVar.InitByDefaultValues();
            defaultTextFmtVar = eTextFmtVar.Merge(defaultTextFmtVar);
            defaultParagraphFmtVar = eParagraphFmtVar.Merge(defaultParagraphFmtVar);
        }
        pDocument->SetDefaultTextFormat(defaultTextFmtVar);
        pDocument->SetDefaultParagraphFormat(defaultParagraphFmtVar);
    }

    bool UpdateTextFromVariable()
    {
        if (!VariableName.IsEmpty())
        {

            GASEnvironment* envVar = GetASEnvironment();
            if (envVar)
            {
                GASValue valVar;
                if (envVar->GetVariable(VariableName, &valVar))
                {
                    if (!valVar.IsEqual(envVar, VariableVal))
                    {
                        VariableVal = valVar;
                        GASString strVar = valVar.ToString(envVar);
                        SetTextValue(strVar.ToCStr(), false);
                        return true;
                    }
                }
                else
                {

                    SetTextValue("", false);
                }
            }
            return false;
        }
        return true;
    }

    virtual void AdvanceFrame(bool nextFrameArg, Float framePosArg)
    {
        GUNUSED(framePosArg);
        if (nextFrameArg)
        {
            UpdateTextFromVariable();
            Flags |= Flags_NextFrame;
        }
        else
        {
            Flags &= ~Flags_NextFrame;
        }

        if (pDocument->HasEditorKit())
        {
            GFxMovieRoot* rootVar = GetMovieRoot();
            GFxTextEditorKit* editorKitVar = pDocument->GetEditorKit();
            if (rootVar->IsFocused(this) || editorKitVar->IsMouseCaptured())
            {
                Float timerVar = rootVar->GetTimer();
                editorKitVar->Advance(timerVar);
                if (editorKitVar->HasCursor())
                rootVar->SetDirtyFlag();
            }
        }
    }

    void ProcessImageTags(GFxStyledText::HTMLImageTagInfoArray& imageInfoArray);

    void SetTextValue(const char* newTextArg, bool htmlArg)
    {
        bool doNotifyChangedVar = false;
        bool translatedVar = false;
        if (!IsNoTranslate())
        {
            GPtr<GFxTranslator> transVar = GetMovieRoot()->GetTranslator();
            if (transVar)
            {
                GFxWStringBuffer::Reserve<512> res1Var, res2Var;
                GFxWStringBuffer wbufVar(res1Var);
                GFxWStringBuffer wkeybufVar(res2Var);

                if (!htmlArg || transVar->CanReceiveHtml())
                {

                    int ncharsVar = (int)GUTF8Util::GetLength(newTextArg);
                    wkeybufVar.Resize(ncharsVar + 1);
                    GUTF8Util::DecodeString(wkeybufVar.GetBuffer(), newTextArg);
                    translatedVar = transVar->Translate(&wbufVar, wkeybufVar.ToWStr());
                }
                else
                {

                    SetInitialFormatsAsDefault();
                    pDocument->ParseHtml(newTextArg, GFC_MAX_UPINT, IsCondenseWhite(), NULL, NULL);
                    GFxWStringBuffer wstrippedHtmlBufVar;
                    pDocument->GetStyledText()->GetText(&wstrippedHtmlBufVar);
                    if (transVar->NeedStripNewLines())
                    wstrippedHtmlBufVar.StripTrailingNewLines();
                    translatedVar = transVar->Translate(&wbufVar, wstrippedHtmlBufVar.ToWStr());
                }
                if (translatedVar)
                {
                    if (transVar->CanReturnHtml())
                    {
                        SetInitialFormatsAsDefault();
                        GFxStyledText::HTMLImageTagInfoArray imageInfoArrayVar;
                        pDocument->ParseHtml(wbufVar.ToWStr(), GFC_MAX_UPINT, IsCondenseWhite(), &imageInfoArrayVar, NULL);
                        if (imageInfoArrayVar.size() > 0)
                        {
                            ProcessImageTags(imageInfoArrayVar);
                        }
                    }
                    else
                    {
                        pDocument->SetText(wbufVar.ToWStr());
                    }
                    doNotifyChangedVar = true;
                }
            }
        }

        if (!translatedVar)
        {
            if (htmlArg)
            {
                SetInitialFormatsAsDefault();
                GFxStyledText::HTMLImageTagInfoArray imageInfoArrayVar;
                pDocument->ParseHtml(newTextArg, GFC_MAX_UPINT, IsCondenseWhite(), &imageInfoArrayVar, NULL);
                if (imageInfoArrayVar.size() > 0)
                {
                    ProcessImageTags(imageInfoArrayVar);
                }
            }
            else
            {
                pDocument->SetText(newTextArg);
            }
        }
        if (pDocument->HasEditorKit())
        {
            if (!IsReadOnly() )
            {

                UPInt docLenVar = pDocument->GetLength();
                if (pDocument->GetEditorKit()->GetCursorPos() > docLenVar)
                pDocument->GetEditorKit()->SetCursorPos(docLenVar, false);
            }
        }

        if (doNotifyChangedVar)
        NotifyChanged();
    }
#if 0

    void SetTextValue(const char* pnewText, bool html)
    {
        bool doNotifyChanged = false;
        bool translated = false;
        if (!IsNoTranslate())
        {
            GPtr<GFxTranslator> ptrans = GetMovieRoot()->GetTranslator();
            if (ptrans)
            {
                GFxWStringBuffer::Reserve<512> res1, res2;
                GFxWStringBuffer wbuf(res1);
                GFxWStringBuffer wkeybuf(res2);

                if (!html || ptrans->CanReceiveHtml())
                {

                    int nchars = (int)GUTF8Util::GetLength(pnewText);
                    wkeybuf.Resize(nchars + 1);
                    GUTF8Util::DecodeString(wkeybuf.GetBuffer(), pnewText);
                    translated = ptrans->Translate(&wbuf, wkeybuf.ToWStr());
                }
                else
                {

                    SetInitialFormatsAsDefault();
                    pDocument->ParseHtml(pnewText, GFC_MAX_UPINT, IsCondenseWhite());
                    GFxWideStringBuffer wstrippedHtmlBuf;
                    pDocument->GetStyledText()->GetText(&wstrippedHtmlBuf);
                    if (ptrans->NeedStripNewLines())
                    wstrippedHtmlBuf.StripTrailingNewLines();
                    translated = ptrans->Translate(&wbuf, wstrippedHtmlBuf.ToWStr());
                }
                if (translated)
                {
                    if (ptrans->CanReturnHtml())
                    {
                        SetInitialFormatsAsDefault();
                        GFxStyledText::HTMLImageTagInfoArray imageInfoArray;
                        pDocument->ParseHtml(wbuf.ToWStr(), GFC_MAX_UPINT, IsCondenseWhite(), &imageInfoArray);
                        if (imageInfoArray.size() > 0)
                        {
                            ProcessImageTags(imageInfoArray);
                        }
                    }
                    else
                    {
                        pDocument->SetText(wbuf.ToWStr());
                    }
                    doNotifyChanged = true;
                }
            }
        }

        if (!translated)
        {
            if (html)
            {
                SetInitialFormatsAsDefault();
                GFxStyledText::HTMLImageTagInfoArray imageInfoArray;
                pDocument->ParseHtml(pnewText, GFC_MAX_UPINT, IsCondenseWhite(), &imageInfoArray);
                if (imageInfoArray.size() > 0)
                {
                    ProcessImageTags(imageInfoArray);
                }
            }
            else
            {
                pDocument->SetText(pnewText);
            }
        }
        if (pDocument->HasEditorKit())
        {
            if (!IsReadOnly() )
            {

                UPInt docLen = pDocument->GetLength();
                if (pDocument->GetEditorKit()->GetCursorPos() > docLen)
                pDocument->GetEditorKit()->SetCursorPos(docLen, false);
            }
        }

        if (doNotifyChanged)
        NotifyChanged();
    }
#endif

    virtual const char* GetTextValue(GASEnvironment* =0) const
    {
        return "";
    }

    virtual ObjectType GetObjectType() const
    {
        return Object_TextField;
    }

    virtual UInt32 GetStandardMemberBitMask() const
    {
        return M_BitMask_PhysicalMembers |
        M_BitMask_CommonMembers |
        (1 << M_target) |
        (1 << M_url) |
        (1 << M_filters) |
        (1 << M_tabEnabled) |
        (1 << M_tabIndex) |
        (1 << M_quality) |
        (1 << M_highquality) |
        (1 << M_soundbuftime) |
        (1 << M_xmouse) |
        (1 << M_ymouse)
        ;

    }

    GASObject* GetASObject () { return ASTextFieldObj; }
    GASObject* GetASObject () const { return ASTextFieldObj; }

    bool SetStandardMember(StandardMember memberArg, const GASValue& valArg, bool opcodeFlagArg)
    {

        switch(memberArg)
        {
            case M_x:
            {
                Double newXVar = PixelsToTwips(valArg.ToNumber(GetASEnvironment()));
                newXVar = newXVar - pDocument->GetViewRect().Left;
                GASValue valArg;
                valArg.SetNumber(TwipsToPixels(newXVar));

                if (GASTextField::SetStandardMember(memberArg, valArg, 0))
                return true;
                return false;
            }
            case M_y:
            {
                Double newYVar = PixelsToTwips(valArg.ToNumber(GetASEnvironment()));
                newYVar = newYVar - pDocument->GetViewRect().Top;
                GASValue valArg;
                valArg.SetNumber(TwipsToPixels(newYVar));

                if (GASTextField::SetStandardMember(memberArg, valArg, 0))
                return true;
                return false;
            }
            case M_width:
            {
                Float newWidthVar = Float(PixelsToTwips(valArg.ToNumber(GetASEnvironment())));
                GRectF viewRectVar = pDocument->GetViewRect();
                viewRectVar.Right = viewRectVar.Left + newWidthVar;
                pDocument->SetViewRect(viewRectVar);

                return true;
            }
            case M_height:
            {
                Float newHeightVar = Float(PixelsToTwips(valArg.ToNumber(GetASEnvironment())));
                GRectF viewRectVar = pDocument->GetViewRect();
                viewRectVar.Bottom = viewRectVar.Top + newHeightVar;
                pDocument->SetViewRect(viewRectVar);

                return true;
            }
            default:
            break;
        }

        if (GASTextField::SetStandardMember(memberArg, valArg, opcodeFlagArg))
        return true;
        return false;
    }

    void UpdateAutosizeSettings()
    {
        const bool autoSizeByXVar = (IsAutoSize() && !(pDocument->IsWordWrap() && pDocument->IsMultiline()));
        const bool autoSizeByYVar = (IsAutoSize());
        if (autoSizeByXVar)
        pDocument->SetAutoSizeX();
        else
        pDocument->ClearAutoSizeX();
        if (autoSizeByYVar)
        pDocument->SetAutoSizeY();
        else
        pDocument->ClearAutoSizeY();
    }

    // FUNCTION: 0x0092E340
    bool SetMember(GASEnvironment* envArg, const GASString& nameArg, const GASValue& valArg, const GASPropFlags& flagsArg = GASPropFlags())
    {
        StandardMember memberVar = GetStandardMemberConstant(nameArg);

        if (SetStandardMember(memberVar, valArg, false))
        return true;

        switch(memberVar)
        {
            case M_html:
            SetHtml(valArg.ToBool(envArg));
            return true;

            case M_htmlText:
            {
                GASString strVar(valArg.ToStringVersioned(envArg, GetVersion()));
                SetTextValue(strVar.ToCStr(), IsHtml());
                return true;
            }

            case M_text:
            {
                ResetBlink(1);
                GASString strVar(valArg.ToStringVersioned(envArg, GetVersion()));
                SetTextValue(strVar.ToCStr(), false);
                return true;
            }

            case M_textColor:
            {

                UInt32 rgbVar = (UInt32) valArg.ToNumber(envArg);

                GFxTextFormat colorTextFmtVar;
                colorTextFmtVar.SetColor32(rgbVar);

                pDocument->SetTextFormat(colorTextFmtVar);

                colorTextFmtVar = *pDocument->GetDefaultTextFormat();
                colorTextFmtVar.SetColor32(rgbVar);
                pDocument->SetDefaultTextFormat(colorTextFmtVar);
                SetDirtyFlag();
                return true;
            }

            case M_autoSize:
            {
                GASString asStrVar(valArg.ToString(envArg));
                GFxString strVar = (valArg.IsBoolean()) ?
                ((valArg.ToBool(envArg)) ? "left":"none") : asStrVar.ToCStr();

                GFxTextDocView::ViewAlignment oldAlignmentVar = pDocument->GetAlignment();
                bool oldAutoSizeVar = IsAutoSize();
                if (strVar == "none")
                {
                    ClearAutoSize();
                    pDocument->SetAlignment(GFxTextDocView::Align_Left);
                }
                else
                {
                    SetAutoSize();
                    if (strVar == "left")
                    pDocument->SetAlignment(GFxTextDocView::Align_Left);
                    else if (strVar == "right")
                    pDocument->SetAlignment(GFxTextDocView::Align_Right);
                    else if (strVar == "center")
                    pDocument->SetAlignment(GFxTextDocView::Align_Center);
                }
                if ((oldAlignmentVar != pDocument->GetAlignment()) || (oldAutoSizeVar != IsAutoSize()))
                UpdateAutosizeSettings();
                SetDirtyFlag();
                return true;
            }

            case M_wordWrap:
            {
                bool oldWordWrapVar = pDocument->IsWordWrap();
                bool wordWrapVar = valArg.ToBool(envArg);
                if (wordWrapVar != oldWordWrapVar)
                {
                    if (wordWrapVar)
                    pDocument->SetWordWrap();
                    else
                    pDocument->ClearWordWrap();
                    UpdateAutosizeSettings();
                }
                SetDirtyFlag();
                return true;
            }

            case M_multiline:
            {
                bool oldMLVar = pDocument->IsMultiline();
                bool newMultilineVar = valArg.ToBool(envArg);
                if (oldMLVar != newMultilineVar)
                {
                    if (newMultilineVar)
                    pDocument->SetMultiline();
                    else
                    pDocument->ClearMultiline();
                    UpdateAutosizeSettings();
                }
                SetDirtyFlag();
                return true;
            }

            case M_border:
            {
                bool bcVar = valArg.ToBool(envArg);
                if (bcVar)
                BorderColor.SetAlpha(255);
                else
                BorderColor.SetAlpha(0);
                SetDirtyFlag();
                return true;
            }

            case M_variable:
            {

                {
                    VariableName = valArg.ToString(envArg);
                    UpdateTextFromVariable();
                }
                return true;
            }

            case M_selectable:
            {
                SetSelectable(valArg.ToBool(envArg));
                return true;
            }

            case M_embedFonts:
            {
                if (valArg.ToBool(envArg))
                pDocument->ClearUseDeviceFont();
                else
                pDocument->SetUseDeviceFont();
                return true;
            }

            case M_password:
            {
                bool swdVar = IsPassword();
                bool asswordVar = valArg.ToBool(envArg);
                if (swdVar != asswordVar)
                {
                    SetPassword(asswordVar);
                    if (asswordVar)
                    pDocument->SetPasswordMode();
                    else
                    pDocument->ClearPasswordMode();
                    pDocument->SetCompleteReformatReq();
                }
                SetDirtyFlag();
                return true;
            }

            case M_hscroll:
            {
                SInt scrollValVar = (SInt)valArg.ToNumber(envArg);
                if (scrollValVar < 0)
                scrollValVar = 0;
                pDocument->SetHScrollOffset((UInt)PixelsToTwips(scrollValVar));
                SetDirtyFlag();
                return true;
            }

            case M_scroll:
            {
                SInt scrollValVar = (SInt)valArg.ToNumber(envArg);
                if (scrollValVar < 1)
                scrollValVar = 1;
                pDocument->SetVScrollOffset((UInt)(scrollValVar - 1));
                SetDirtyFlag();
                return true;
            }
            case M_background:
            {
                bool bcVar = valArg.ToBool(envArg);
                if (bcVar)
                BackgroundColor.SetAlpha(255);
                else
                BackgroundColor.SetAlpha(0);
                SetDirtyFlag();
                return true;
            }
            case M_backgroundColor:
            {
                GASNumber bcVar = valArg.ToNumber(envArg);
                if (!GASNumberUtil::IsNaN(bcVar))
                {
                    UInt32 cVar = UInt32(bcVar);
                    BackgroundColor = (BackgroundColor & 0xFF000000u) | (cVar & 0xFFFFFFu);
                }
                SetDirtyFlag();
                return true;
            }
            case M_borderColor:
            {
                GASNumber bcVar = valArg.ToNumber(envArg);
                if (!GASNumberUtil::IsNaN(bcVar))
                {
                    UInt32 cVar = UInt32(bcVar);
                    BorderColor = (BorderColor & 0xFF000000u) | (cVar & 0xFFFFFFu);
                }
                SetDirtyFlag();
                return true;
            }
            case M_type:
            {
                GASString typeStrVar = valArg.ToString(envArg);
                if (envArg->GetSC()->CompareConstString_CaseCheck(typeStrVar, "dynamic"))
                {
                    if (pDocument->HasEditorKit())
                    {
                        pDocument->GetEditorKit()->SetReadOnly();
                    }
                }
                else if (envArg->GetSC()->CompareConstString_CaseCheck(typeStrVar, "input"))
                {
                    if (!HasStyleSheet())
                    {
                        GFxTextEditorKit* editorVar = CreateEditorKit();
                        editorVar->ClearReadOnly();
                    }
                }
                pDocument->SetReformatReq();
                return true;
            }
            case M_maxChars:
            {
                GASNumber mlVar = valArg.ToNumber(envArg);
                if (!GASNumberUtil::IsNaN(mlVar) && mlVar >= 0)
                {
                    pDocument->SetMaxLength((UPInt)mlVar);
                }
                return true;
            }
            case M_condenseWhite:
            {
                SetCondenseWhite(valArg.ToBool(envArg));
                return true;
            }
            case M_antiAliasType:
            {
                GASString typeStrVar = valArg.ToString(envArg);
                if (envArg->GetSC()->CompareConstString_CaseCheck(typeStrVar, "normal"))
                {
                    pDocument->ClearAAForReadability();
                }
                else if (envArg->GetSC()->CompareConstString_CaseCheck(typeStrVar, "advanced"))
                {
                    pDocument->SetAAForReadability();
                }
                SetDirtyFlag();
                return true;
            }

            case M_mouseWheelEnabled:
            {
                SetMouseWheelEnabled(valArg.ToBool(envArg));
                return true;
            }

            case M_styleSheet:
            {
                GASObject* pobj = valArg.ToObject(envArg);
                if (pobj && pobj->GetObjectType() == Object_StyleSheet)
                {
                    if (!pCSS)
                        pCSS = new CSSHolder();
                    pCSS->pASStyleSheet = static_cast<GASStyleSheetObject*>(pobj);
                    if (pDocument->HasEditorKit())
                        pDocument->GetEditorKit()->SetReadOnly();
                    SetDirtyFlag();
                }
                else
                {
                    if (pCSS)
                        pCSS->pASStyleSheet = NULL;
                }
                return true;
            }

            case M_shadowStyle:
            if (!envArg->CheckExtensions())
            break;

            {
                SetDirtyFlag();
                GASString styleStrVar = valArg.ToString(envArg);
                const char *strPtrVar = styleStrVar.ToCStr();

                if (!pShadow)
                if ((pShadow = new ShadowParams(envArg->GetSC())) == 0)
                return true;

                UInt32 rgbVar = pDocument->GetShadowColor();
                pShadow->ShadowColor.SetBlue((UByte)rgbVar);
                pShadow->ShadowColor.SetGreen((UByte)(rgbVar >> 8));
                pShadow->ShadowColor.SetRed((UByte)(rgbVar >> 16));

                pDocument->DisableSoftShadow();

                reset:
                pShadow->ShadowOffsets.clear();
                pShadow->TextOffsets.clear();

                const char *pVar = strPtrVar;
                GTL::garray<GPointF> *offsetsVar = 0;
                while (*pVar)
                {
                    if (*pVar == 's' || *pVar == 'S')
                    {
                        offsetsVar = &pShadow->ShadowOffsets;
                        pVar++;
                    }
                    else if (*pVar == 't' || *pVar == 'T')
                    {
                        offsetsVar = &pShadow->TextOffsets;
                        pVar++;
                    }
                    else if (*pVar == '{' && offsetsVar)
                        {
                            char pnVar[24];
                            pVar++;
                            const char *qVar = pVar;
                            while (*qVar && *qVar != ',') qVar++;
                            if (!*qVar || qVar-pVar > 23) { strPtrVar = pShadow->ShadowStyleStr.ToCStr(); goto reset; }
                            memcpy(pnVar,pVar,qVar-pVar);
                            pnVar[qVar-pVar] = 0;
                            Float xVar = (Float)((GASValue(envArg->CreateString(pnVar))).ToNumber(envArg) * 20.0);
                            qVar++;
                            pVar = qVar;

                            while (*qVar && *qVar != '}') qVar++;
                        if (!*qVar || qVar-pVar > 23) { strPtrVar = pShadow->ShadowStyleStr.ToCStr(); goto reset; }
                        memcpy(pnVar,pVar,qVar-pVar);
                        pnVar[qVar-pVar] = 0;
                        Float yVar = (Float)((GASValue(envArg->CreateString(pnVar))).ToNumber(envArg) * 20.0);
                        qVar++;
                        pVar = qVar;

                        offsetsVar->push_back(GPointF(xVar,yVar));
                    }
                    else
                    {
                        strPtrVar = pShadow->ShadowStyleStr.ToCStr();
                        goto reset;
                    }
                }

                if (*strPtrVar)
                pShadow->ShadowStyleStr = envArg->CreateString(strPtrVar);
                return true;
            }

            case M_shadowColor:
            if (envArg->CheckExtensions())
            {
                SetDirtyFlag();
                pDocument->SetShadowColor((UInt32)valArg.ToNumber(envArg));
                if (pShadow)
                {

                    UInt32 rgbVar = pDocument->GetShadowColor();
                    pShadow->ShadowColor.SetBlue((UByte)rgbVar);
                    pShadow->ShadowColor.SetGreen((UByte)(rgbVar >> 8));
                    pShadow->ShadowColor.SetRed((UByte)(rgbVar >> 16));
                }
                return true;
            }
            break;

            case M_hitTestDisable:
            if (envArg->CheckExtensions())
            {
                SetHitTestDisableFlag(valArg.ToBool(GetASEnvironment()));
                return 1;
            }
            break;

            case M_noTranslate:
            if (envArg->CheckExtensions())
            {
                SetNoTranslate(valArg.ToBool(GetASEnvironment()));
                pDocument->SetCompleteReformatReq();
                return 1;
            }
            break;

            case M_autoFit:
            if (envArg->CheckExtensions())
            {
                if (valArg.ToBool(envArg))
                pDocument->SetAutoFit();
                else
                pDocument->ClearAutoFit();
                SetDirtyFlag();
                return true;
            }
            break;

            case M_blurX:
            if (envArg->CheckExtensions())
            {
                pDocument->SetBlurX((Float)valArg.ToNumber(envArg));
                SetDirtyFlag();
                return true;
            }
            break;

            case M_blurY:
            if (envArg->CheckExtensions())
            {
                pDocument->SetBlurY((Float)valArg.ToNumber(envArg));
                SetDirtyFlag();
                return true;
            }
            break;

            case M_blurStrength:
            if (envArg->CheckExtensions())
            {
                pDocument->SetBlurStrength((Float)valArg.ToNumber(envArg));
                SetDirtyFlag();
                return true;
            }
            break;

            case M_outline:

            break;

            case M_shadowAlpha:
            if (envArg->CheckExtensions())
            {
                pDocument->EnableSoftShadow();
                pDocument->SetShadowAlpha((Float)valArg.ToNumber(envArg));
                SetDirtyFlag();
                return true;
            }
            break;

            case M_shadowAngle:
            if (envArg->CheckExtensions())
            {
                pDocument->EnableSoftShadow();
                pDocument->SetShadowAngle((Float)valArg.ToNumber(envArg));
                SetDirtyFlag();
                return true;
            }
            break;

            case M_shadowBlurX:
            if (envArg->CheckExtensions())
            {
                pDocument->EnableSoftShadow();
                pDocument->SetShadowBlurX((Float)valArg.ToNumber(envArg));
                SetDirtyFlag();
                return true;
            }
            break;

            case M_shadowBlurY:
            if (envArg->CheckExtensions())
            {
                pDocument->EnableSoftShadow();
                pDocument->SetShadowBlurY((Float)valArg.ToNumber(envArg));
                SetDirtyFlag();
                return true;
            }
            break;

            case M_shadowDistance:
            if (envArg->CheckExtensions())
            {
                pDocument->EnableSoftShadow();
                pDocument->SetShadowDistance((Float)valArg.ToNumber(envArg));
                SetDirtyFlag();
                return true;
            }
            break;

            case M_shadowHideObject:
            if (envArg->CheckExtensions())
            {
                pDocument->EnableSoftShadow();
                pDocument->SetHideObject(valArg.ToBool(envArg));
                SetDirtyFlag();
                return true;
            }
            break;

            case M_shadowKnockOut:
            if (envArg->CheckExtensions())
            {
                pDocument->EnableSoftShadow();
                pDocument->SetKnockOut(valArg.ToBool(envArg));
                SetDirtyFlag();
                return true;
            }
            break;

            case M_shadowQuality:
            if (envArg->CheckExtensions())
            {
                pDocument->EnableSoftShadow();
                pDocument->SetShadowQuality((UInt)valArg.ToNumber(envArg));
                SetDirtyFlag();
                return true;
            }
            break;

            case M_shadowStrength:
            if (envArg->CheckExtensions())
            {
                pDocument->EnableSoftShadow();
                pDocument->SetShadowStrength((Float)valArg.ToNumber(envArg));
                SetDirtyFlag();
                return true;
            }
            break;

            case M_shadowOutline:

            break;

            case M_verticalAutoSize:
            if (envArg->CheckExtensions())
            {
                GASString asStrVar(valArg.ToString(envArg));
                GFxString strVar = asStrVar.ToCStr();

                if (strVar == "none")
                {
                    pDocument->ClearAutoSizeY();
                    pDocument->SetVAlignment(GFxTextDocView::VAlign_None);
                }
                else
                {
                    pDocument->SetAutoSizeY();
                    if (strVar == "top")
                    pDocument->SetVAlignment(GFxTextDocView::VAlign_Top);
                    else if (strVar == "bottom")
                    pDocument->SetVAlignment(GFxTextDocView::VAlign_Bottom);
                    else if (strVar == "center")
                    pDocument->SetVAlignment(GFxTextDocView::VAlign_Center);
                }
                SetVerticalAutoSizeFlag();
                SetDirtyFlag();
                return true;
            }
            break;

            case M_fontScaleFactor:
            if (envArg->CheckExtensions())
            {
                GASNumber factorVar = valArg.ToNumber(envArg);
                if (factorVar > 0 && factorVar < 1000)
                pDocument->SetFontScaleFactor((Float)factorVar);
                SetDirtyFlag();
            }
            break;

            case M_verticalAlign:
            if (envArg->CheckExtensions())
            {
                GASString asStrVar(valArg.ToString(envArg));
                GFxString strVar = asStrVar.ToCStr();

                if (strVar == "none")
                pDocument->SetVAlignment(GFxTextDocView::VAlign_None);
                else
                {
                    if (strVar == "top")
                    pDocument->SetVAlignment(GFxTextDocView::VAlign_Top);
                    else if (strVar == "bottom")
                    pDocument->SetVAlignment(GFxTextDocView::VAlign_Bottom);
                    else if (strVar == "center")
                    pDocument->SetVAlignment(GFxTextDocView::VAlign_Center);
                }
                SetDirtyFlag();
                return true;
            }
            break;

            case M_textAutoSize:
            if (envArg->CheckExtensions())
            {
                GASString asStrVar(valArg.ToString(envArg));
                GFxString strVar = asStrVar.ToCStr();

                if (strVar == "none")
                pDocument->SetTextAutoSize(GFxTextDocView::TAS_None);
                else
                {
                    if (strVar == "shrink")
                    pDocument->SetTextAutoSize(GFxTextDocView::TAS_Shrink);
                    else if (strVar == "fit")
                    pDocument->SetTextAutoSize(GFxTextDocView::TAS_Fit);
                }
                SetDirtyFlag();
                return true;
            }
            break;

            case M_useRichTextClipboard:
            if (envArg->CheckExtensions())
            {
                SetUseRichClipboard(valArg.ToBool(GetASEnvironment()));
                if (pDocument->HasEditorKit())
                {
                    if (DoesUseRichClipboard())
                    pDocument->GetEditorKit()->SetUseRichClipboard();
                    else
                    pDocument->GetEditorKit()->ClearUseRichClipboard();
                }
                return 1;
            }
            break;

            case M_alwaysShowSelection:
            if (envArg->CheckExtensions())
            {
                SetAlwaysShowSelection(valArg.ToBool(GetASEnvironment()));
                return 1;
            }
            break;

            case M_selectionTextColor:
            if (envArg->CheckExtensions() && pDocument->HasEditorKit())
            {
                pDocument->GetEditorKit()->SetActiveSelectionTextColor((UInt32)valArg.ToNumber(envArg));
                return true;
            }
            break;
            case M_selectionBkgColor:
            if (envArg->CheckExtensions() && pDocument->HasEditorKit())
            {
                pDocument->GetEditorKit()->SetActiveSelectionBackgroundColor((UInt32)valArg.ToNumber(envArg));
                return true;
            }
            break;
            case M_inactiveSelectionTextColor:
            if (envArg->CheckExtensions() && pDocument->HasEditorKit())
            {
                pDocument->GetEditorKit()->SetInactiveSelectionTextColor((UInt32)valArg.ToNumber(envArg));
                return true;
            }
            break;
            case M_inactiveSelectionBkgColor:
            if (envArg->CheckExtensions() && pDocument->HasEditorKit())
            {
                pDocument->GetEditorKit()->SetInactiveSelectionBackgroundColor((UInt32)valArg.ToNumber(envArg));
                return true;
            }
            break;
            case M_noAutoSelection:
            if (envArg->CheckExtensions())
            {
                SetNoAutoSelection(valArg.ToBool(envArg));
                return true;
            }
            break;
            case M_disableIME:
            if (envArg->CheckExtensions())
            {
                SetIMEDisabledFlag(valArg.ToBool(envArg));
                return true;
            }
            break;
            default:
            break;
        }
        return GFxASCharacter::SetMember(envArg, nameArg, valArg, flagsArg);
    }

    bool GetMember(GASEnvironment* envArg, const GASString& nameArg, GASValue* valArg)
    {
        StandardMember memberVar = GetStandardMemberConstant(nameArg);

        switch(memberVar)
        {
            case M_x:
            {
                GeomDataType geomDataVar;
                valArg->SetNumber(TwipsToPixels(Double(GetGeomData(geomDataVar).X)) + TwipsToPixels(pDocument->GetViewRect().Left));
                return true;
            }

            case M_y:
            {
                GeomDataType geomDataVar;
                valArg->SetNumber(TwipsToPixels(Double(GetGeomData(geomDataVar).Y)) + TwipsToPixels(pDocument->GetViewRect().Top));
                return true;
            }

            case M_html:
            {
                valArg->SetBool(IsHtml());
                return true;
            }

            case M_htmlText:
            {

                if (IsHtml())
                valArg->SetString(envArg->CreateString(pDocument->GetHtml()));
                else
                valArg->SetString(envArg->CreateString(pDocument->GetText()));
                return true;
            }

            case M_text:
            {
                valArg->SetString(envArg->CreateString(pDocument->GetText()));
                return true;
            }

            case M_textColor:
            {

                const GFxTextFormat* tfVar = pDocument->GetDefaultTextFormat();
                GASSERT(tfVar);
                GColor cVar = tfVar->GetColor();
                UInt textColorVar = (((UInt32)cVar.GetRed()) << 16) | (((UInt32)cVar.GetGreen()) << 8) | ((UInt32)cVar.GetBlue());
                valArg->SetInt(textColorVar);
                return true;
            }

            case M_textWidth:
            {

                valArg->SetNumber((GASNumber)int(TwipsToPixels(pDocument->GetTextWidth())));
                return true;
            }

            case M_textHeight:
            {

                valArg->SetNumber((GASNumber)int(TwipsToPixels(pDocument->GetTextHeight())));
                return true;
            }

            case M_length:
            {
                valArg->SetNumber((GASNumber)pDocument->GetLength());
                return true;
            }

            case M_autoSize:
            {
                if (!IsAutoSize())
                valArg->SetString(envArg->CreateConstString("none"));
                else
                {
                    switch(pDocument->GetAlignment())
                    {
                        case GFxTextDocView::Align_Left:
                        valArg->SetString(envArg->CreateConstString("left"));
                        break;
                        case GFxTextDocView::Align_Right:
                        valArg->SetString(envArg->CreateConstString("right"));
                        break;
                        case GFxTextDocView::Align_Center:
                        valArg->SetString(envArg->CreateConstString("center"));
                        break;
                        default: valArg->SetUndefined();
                    }
                }
                return true;
            }
            case M_wordWrap:
            {
                valArg->SetBool(pDocument->IsWordWrap());
                return true;
            }
            case M_multiline:
            {
                valArg->SetBool(pDocument->IsMultiline());
                return true;
            }
            case M_border:
            {
                valArg->SetBool(BorderColor.GetAlpha() != 0);
                return true;
            }
            case M_variable:
            {
                if (!VariableName.IsEmpty())
                valArg->SetString(VariableName);
                else
                valArg->SetNull();
                return true;
            }
            case M_selectable:
            {
                valArg->SetBool(IsSelectable());
                return true;
            }
            case M_embedFonts:
            {
                valArg->SetBool(!pDocument->DoesUseDeviceFont());
                return true;
            }
            case M_password:
            {
                valArg->SetBool(IsPassword());
                return true;
            }

            case M_shadowStyle:
            {
                if (!envArg->CheckExtensions())
                break;

                valArg->SetString(pShadow ? pShadow->ShadowStyleStr : envArg->GetBuiltin(GASBuiltin_empty_));
                return true;
            }
            case M_shadowColor:
            if (envArg->CheckExtensions())
            {
                valArg->SetInt(pDocument->GetShadowColor());
                return true;
            }
            break;

            case M_hscroll:
            {
                valArg->SetNumber((GASNumber)TwipsToPixels(pDocument->GetHScrollOffset()));
                return 1;
            }
            case M_scroll:
            {
                valArg->SetNumber((GASNumber)(pDocument->GetVScrollOffset() + 1));
                return 1;
            }
            case M_maxscroll:
            {
                valArg->SetNumber((GASNumber)(pDocument->GetMaxVScroll() + 1));
                return 1;
            }
            case M_maxhscroll:
            {
                valArg->SetNumber((GASNumber)(TwipsToPixels(pDocument->GetMaxHScroll())));
                return 1;
            }
            case M_background:
            {
                valArg->SetBool(BackgroundColor.GetAlpha() != 0);
                return 1;
            }
            case M_backgroundColor:
            {
                valArg->SetNumber(GASNumber(BackgroundColor.ToColor32() & 0xFFFFFFu));
                return 1;
            }
            case M_borderColor:
            {
                valArg->SetNumber(GASNumber(BorderColor.ToColor32() & 0xFFFFFFu));
                return 1;
            }
            case M_bottomScroll:
            {
                valArg->SetNumber((GASNumber)(pDocument->GetBottomVScroll() + 1 ));
                return 1;
            }
            case M_type:
            {
                valArg->SetString(IsReadOnly() ?
                envArg->CreateConstString("dynamic") : envArg->CreateConstString("input"));
                return 1;
            }
            case M_maxChars:
            {
                if (!pDocument->HasMaxLength())
                valArg->SetNull();
                else
                valArg->SetNumber(GASNumber(pDocument->GetMaxLength()));
                return 1;
            }
            case M_condenseWhite:
            {
                valArg->SetBool(IsCondenseWhite());
                return 1;
            }

            case M_antiAliasType:
            {
                valArg->SetString(pDocument->IsAAForReadability() ?
                envArg->CreateConstString("advanced") : envArg->CreateConstString("normal"));
                return 1;
            }
            case M_mouseWheelEnabled:
            {
                valArg->SetBool(IsMouseWheelEnabled());
                return true;
            }

            case M_hitTestDisable:
            if (GetASEnvironment()->CheckExtensions())
            {
                valArg->SetBool(IsHitTestDisableFlagSet());
                return 1;
            }
            break;

            case M_noTranslate:
            if (GetASEnvironment()->CheckExtensions())
            {
                valArg->SetBool(IsNoTranslate());
                return 1;
            }
            break;

            case M_caretIndex:
            if (envArg->CheckExtensions())
            {
                if (pDocument->HasEditorKit())
                valArg->SetNumber(GASNumber(pDocument->GetEditorKit()->GetCursorPos()));
                else
                valArg->SetNumber(-1);
                return 1;
            }
            break;
            case M_selectionBeginIndex:
            if (envArg->CheckExtensions())
            {
                if (IsSelectable() && pDocument->HasEditorKit())
                valArg->SetNumber(GASNumber(GetBeginIndex()));
                else
                valArg->SetNumber(-1);
                return 1;
            }
            break;
            case M_selectionEndIndex:
            if (envArg->CheckExtensions())
            {
                if (IsSelectable() && pDocument->HasEditorKit())
                valArg->SetNumber(GASNumber(GetEndIndex()));
                else
                valArg->SetNumber(-1);
                return 1;
            }
            break;
            case M_autoFit:
            if (envArg->CheckExtensions())
            {
                valArg->SetBool(pDocument->IsAutoFit());
                return true;
            }
            break;

            case M_blurX:
            if (envArg->CheckExtensions())
            {
                valArg->SetNumber(GASNumber(pDocument->GetBlurX()));
                return true;
            }
            break;

            case M_blurY:
            if (envArg->CheckExtensions())
            {
                valArg->SetNumber(GASNumber(pDocument->GetBlurY()));
                return true;
            }
            break;

            case M_blurStrength:
            if (envArg->CheckExtensions())
            {
                valArg->SetNumber(GASNumber(pDocument->GetBlurStrength()));
                return true;
            }
            break;

            case M_outline:

            break;

            case M_shadowAlpha:
            if (envArg->CheckExtensions())
            {
                valArg->SetNumber(GASNumber(pDocument->GetShadowAlpha()));
                return true;
            }
            break;

            case M_shadowAngle:
            if (envArg->CheckExtensions())
            {
                valArg->SetNumber(GASNumber(pDocument->GetShadowAngle()));
                return true;
            }
            break;

            case M_shadowBlurX:
            if (envArg->CheckExtensions())
            {
                valArg->SetNumber(GASNumber(pDocument->GetShadowBlurX()));
                return true;
            }
            break;

            case M_shadowBlurY:
            if (envArg->CheckExtensions())
            {
                valArg->SetNumber(GASNumber(pDocument->GetShadowBlurY()));
                return true;
            }
            break;

            case M_shadowDistance:
            if (envArg->CheckExtensions())
            {
                valArg->SetNumber(GASNumber(pDocument->GetShadowDistance()));
                return true;
            }
            break;

            case M_shadowHideObject:
            if (envArg->CheckExtensions())
            {
                valArg->SetBool(pDocument->IsHiddenObject());
                return true;
            }
            break;

            case M_shadowKnockOut:
            if (envArg->CheckExtensions())
            {
                valArg->SetBool(pDocument->IsKnockOut());
                return true;
            }
            break;

            case M_shadowQuality:
            if (envArg->CheckExtensions())
            {
                valArg->SetNumber(GASNumber(pDocument->GetShadowQuality()));
                return true;
            }
            break;

            case M_shadowStrength:
            if (envArg->CheckExtensions())
            {
                valArg->SetNumber(GASNumber(pDocument->GetShadowStrength()));
                return true;
            }
            break;

            case M_shadowOutline:

            break;

            case M_numLines:
            if (envArg->CheckExtensions())
            {
                valArg->SetNumber(GASNumber(pDocument->GetLinesCount()));
                return true;
            }
            break;

            case M_verticalAutoSize:
            if (envArg->CheckExtensions())
            {
                if (!pDocument->IsAutoSizeY())
                valArg->SetString(envArg->CreateConstString("none"));
                else
                {
                    switch(pDocument->GetVAlignment())
                    {
                        case GFxTextDocView::VAlign_None:
                        valArg->SetString(envArg->CreateConstString("none"));
                        break;
                        case GFxTextDocView::VAlign_Top:
                        valArg->SetString(envArg->CreateConstString("top"));
                        break;
                        case GFxTextDocView::VAlign_Bottom:
                        valArg->SetString(envArg->CreateConstString("bottom"));
                        break;
                        case GFxTextDocView::VAlign_Center:
                        valArg->SetString(envArg->CreateConstString("center"));
                        break;
                        default: valArg->SetUndefined();
                    }
                }
                return true;
            }
            break;

            case M_fontScaleFactor:
            if (envArg->CheckExtensions())
            {
                valArg->SetNumber(pDocument->GetFontScaleFactor());
            }
            break;

            case M_verticalAlign:
            if (envArg->CheckExtensions())
            {
                switch(pDocument->GetVAlignment())
                {
                    case GFxTextDocView::VAlign_None:
                    valArg->SetString(envArg->CreateConstString("none"));
                    break;
                    case GFxTextDocView::VAlign_Top:
                    valArg->SetString(envArg->CreateConstString("top"));
                    break;
                    case GFxTextDocView::VAlign_Bottom:
                    valArg->SetString(envArg->CreateConstString("bottom"));
                    break;
                    case GFxTextDocView::VAlign_Center:
                    valArg->SetString(envArg->CreateConstString("center"));
                    break;
                    default: valArg->SetUndefined();
                }
                return true;
            }
            break;

            case M_textAutoSize:
            if (envArg->CheckExtensions())
            {
                switch(pDocument->GetTextAutoSize())
                {
                    case GFxTextDocView::TAS_Shrink:
                    valArg->SetString(envArg->CreateConstString("shrink"));
                    break;
                    case GFxTextDocView::TAS_Fit:
                    valArg->SetString(envArg->CreateConstString("fit"));
                    break;
                    default:
                    valArg->SetString(envArg->CreateConstString("none"));
                    break;
                }
            }
            break;

            case M_useRichTextClipboard:
            if (envArg->CheckExtensions())
            {
                valArg->SetBool(DoesUseRichClipboard());
            }
            break;

            case M_alwaysShowSelection:
            if (envArg->CheckExtensions())
            {
                valArg->SetBool(DoesAlwaysShowSelection());
            }
            break;

            case M_selectionTextColor:
            if (envArg->CheckExtensions() && pDocument->HasEditorKit())
            {
                valArg->SetNumber(GASNumber(pDocument->GetEditorKit()->GetActiveSelectionTextColor()));
                return true;
            }
            break;
            case M_selectionBkgColor:
            if (envArg->CheckExtensions() && pDocument->HasEditorKit())
            {
                valArg->SetNumber(GASNumber(pDocument->GetEditorKit()->GetActiveSelectionBackgroundColor()));
                return true;
            }
            break;
            case M_inactiveSelectionTextColor:
            if (envArg->CheckExtensions() && pDocument->HasEditorKit())
            {
                valArg->SetNumber(GASNumber(pDocument->GetEditorKit()->GetInactiveSelectionTextColor()));
                return true;
            }
            break;
            case M_inactiveSelectionBkgColor:
            if (envArg->CheckExtensions() && pDocument->HasEditorKit())
            {
                valArg->SetNumber(GASNumber(pDocument->GetEditorKit()->GetInactiveSelectionBackgroundColor()));
                return true;
            }
            break;
            case M_noAutoSelection:
            if (envArg->CheckExtensions())
            {
                valArg->SetBool(IsNoAutoSelection());
                return true;
            }
            break;
            case M_disableIME:
            if (envArg->CheckExtensions())
            {
                valArg->SetBool(IsIMEDisabledFlag());
                return true;
            }
            break;
            default:
            if (GetStandardMember(memberVar, valArg, 0))
            return true;
            break;
        }

        if (ASTextFieldObj)
        {
            return ASTextFieldObj->GetMember(envArg, nameArg, valArg);
        }

        if (nameArg == "_global" && envArg)
        {
            valArg->SetAsObject(envArg->GetGC()->pGlobal);
            return true;
        }
        return false;
    }

    virtual GFxASCharacter* GetTopMostMouseEntity(const GPointF &ptArg, bool testAllArg = false, const GFxASCharacter* ignoreMCArg = NULL)
    {
        if (IsHitTestDisableFlagSet() || !GetVisible())
        return 0;

        if (ignoreMCArg == this)
        return 0;

        GRenderer::Matrix mVar = GetMatrix();
        GPointF pVar;
        mVar.TransformByInverse(&pVar, ptArg);

        if ((ClipDepth == 0) && PointTestLocal(pVar, HitTest_TestShape))
        {
            if (testAllArg || IsSelectable())
            {
                return this;
            }
            else if (!IsSelectable() && IsHtml() &&
            pDocument->MayHaveUrl() && pDocument->IsUrlAtPoint(pVar.x, pVar.y))
            {

                return this;
            }
            else
            {
                GFxASCharacter* parentVar = GetParent();
                while (parentVar && parentVar->IsSprite())
                {

                    GFxSprite * spriteVar = (GFxSprite*)parentVar;
                    if (testAllArg || spriteVar->ActsAsButton())
                    {

                        if (!ignoreMCArg || (spriteVar != ignoreMCArg))
                        return spriteVar;
                    }
                    parentVar = parentVar->GetParent ();
                }
            }
        }

        return NULL;
    }

    bool IsTabable() const
    {
        return GetVisible() && !IsReadOnly() && !IsTabEnabledFlagFalse();
    }

    bool IsFocusRectEnabled() const { return false; }

    bool IsFocusEnabled() const { return !IsReadOnly() || IsSelectable(); }

    bool DoesAcceptMouseFocus() const { return IsFocusEnabled(); }

    UInt GetCursorType() const
    {
        if (IsHandCursor())
        return GFxMouseCursorEvent::HAND;
        if (IsSelectable())
        return GFxMouseCursorEvent::IBEAM;
        return GFxASCharacter::GetCursorType();
    }

    bool IsUrlUnderMouseCursor(GPointF* pPntArg = NULL)
    {

        GFxMovieRoot* rootVar = GetMovieRoot();
        Float xVar, yVar;
        UInt buttonsVar;
        rootVar->GetMouseState(0, &xVar, &yVar, &buttonsVar);

        Matrix mVar = GetWorldMatrix();
        GPointF aVar(PixelsToTwips(Float(xVar)), PixelsToTwips(Float(yVar)));
        GPointF bVar;

        mVar.TransformByInverse(&bVar, aVar);
        if (pPntArg) *pPntArg = bVar;

        return pDocument->IsUrlAtPoint(bVar.x, bVar.y);
    }

    void PropagateMouseEvent(const GFxEventId& idArg)
    {
        GFxMovieRoot* rootVar = GetMovieRoot();
        if (!rootVar)
        return;
        if (rootVar->MouseState[idArg.MouseIndex].TopmostEntity == this ||
        (pDocument->HasEditorKit() && pDocument->GetEditorKit()->IsMouseCaptured()))
        {
            if (!GetVisible())
            return;
            switch(idArg.Id)
            {
                case GFxEventId::Event_MouseDown:
                {
                    if (pDocument->HasEditorKit())
                    {

                        Float xVar, yVar;
                        UInt buttonsVar;
                        rootVar->GetMouseState(idArg.MouseIndex, &xVar, &yVar, &buttonsVar);

                        Matrix mVar = GetWorldMatrix();
                        GPointF aVar(GFC_PIXELS_TO_TWIPS(xVar), GFC_PIXELS_TO_TWIPS(yVar));
                        GPointF bVar;

                        mVar.TransformByInverse(&bVar, aVar);
                        pDocument->GetEditorKit()->OnMouseDown(bVar.x, bVar.y, buttonsVar);
                    }
                }
                break;
                case GFxEventId::Event_MouseUp:
                {
                    if (pDocument->HasEditorKit())
                    {

                        Float xVar, yVar;
                        UInt buttonsVar;
                        rootVar->GetMouseState(idArg.MouseIndex, &xVar, &yVar, &buttonsVar);

                        Matrix mVar = GetWorldMatrix();
                        GPointF aVar(GFC_PIXELS_TO_TWIPS(xVar), GFC_PIXELS_TO_TWIPS(yVar));
                        GPointF bVar;

                        mVar.TransformByInverse(&bVar, aVar);
                        pDocument->GetEditorKit()->OnMouseUp(bVar.x, bVar.y, buttonsVar);
                    }
                }
                break;
                case GFxEventId::Event_MouseMove:
                {
                    if (pDocument->HasEditorKit())
                    {

                        Float xVar, yVar;
                        UInt buttonsVar;
                        rootVar->GetMouseState(idArg.MouseIndex, &xVar, &yVar, &buttonsVar);

                        Matrix mVar = GetWorldMatrix();
                        GPointF aVar(GFC_PIXELS_TO_TWIPS(xVar), GFC_PIXELS_TO_TWIPS(yVar));
                        GPointF bVar;

                        mVar.TransformByInverse(&bVar, aVar);
                        pDocument->GetEditorKit()->OnMouseMove(bVar.x, bVar.y);
                    }
                    if (IsHtml() && pDocument->MayHaveUrl())
                    {
                        SetHandCursor(IsUrlUnderMouseCursor());
                        GASMouseCtorFunction::SetCursorType(rootVar, idArg.MouseIndex, GetCursorType());
                    }
                    else if (IsHandCursor())
                    {
                        ClearHandCursor();
                        GASMouseCtorFunction::SetCursorType(rootVar, idArg.MouseIndex, GetCursorType());
                    }
                }
                break;
                default: break;
            }
        }
        GFxASCharacter::PropagateMouseEvent(idArg);
    }

    virtual bool OnButtonEvent(const GFxEventId& eventArg)
    {
        if (eventArg.Id == GFxEventId::Event_Release)
        {

            if (IsHtml() && pDocument->MayHaveUrl())
            {
                GPointF pVar;
                if (IsUrlUnderMouseCursor(&pVar))
                {
                    UPInt osVar = pDocument->GetCharIndexAtPoint(pVar.x, pVar.y);
                    if (!GTL::IsMax(osVar))
                    {
                        const GFxTextFormat* textFmtVar;
                        if (pDocument->GetTextAndParagraphFormat(&textFmtVar, NULL, osVar))
                        {
                            if (textFmtVar->IsUrlSet())
                            {
                                const char* urlVar = textFmtVar->GetUrl();

                                GFxMovieRoot* rootVar = GetMovieRoot();
                                if (rootVar && GFxString::CompareNoCase(urlVar, "asfunction:", sizeof("asfunction:") - 1) == 0)
                                {
                                    urlVar += sizeof("asfunction:") - 1;

                                    const char* nameEndVar = strchr(urlVar, ',');
                                    GFxString funcNameVar;
                                    GFxValue aramVar;
                                    UInt aramCntVar = 0;
                                    if (nameEndVar)
                                    {
                                        funcNameVar.AppendString(urlVar, nameEndVar - urlVar);
                                        ++nameEndVar;
                                        aramCntVar = 1;
                                        aramVar.SetString(nameEndVar);
                                    }
                                    else
                                    funcNameVar = urlVar;
                                    GFxValue resultVar;
                                    rootVar->Invoke(funcNameVar, &resultVar, &aramVar, aramCntVar);
                                }

                            }
                        }
                    }
                }
            }

            return true;
        }
        return false;
    }

    void OnFocus(FocusEventType eventArg, GFxASCharacter* oldOrNewFocusChArg, GFxFocusMovedType fmtArg)
    {
        if (IsSelectable())
        {

            if (eventArg == GFxASCharacter::SetFocus)
            {
                if (!IsNoAutoSelection() && fmtArg != GFx_FocusMovedByMouse)
                {
                    UPInt lenVar = pDocument->GetLength();
                    SetSelection(0, (SPInt)lenVar);
                }
                if (pDocument->HasEditorKit())
                {
                    pDocument->GetEditorKit()->OnSetFocus();
                    SetDirtyFlag();
                }
            }
            else if (eventArg == GFxASCharacter::KillFocus)
            {
                if (pDocument->HasEditorKit())
                {
                    if (!DoesAlwaysShowSelection())
                    pDocument->GetEditorKit()->ClearSelection();

                    pDocument->GetEditorKit()->OnKillFocus();
                    SetDirtyFlag();
                }
            }
        }
        if (!IsReadOnly() || IsSelectable())
        {
            if (eventArg == GFxASCharacter::SetFocus)
            {
                ResetBlink(1, 1);
            }

            GFxASCharacter::OnFocus(eventArg, oldOrNewFocusChArg, fmtArg);
        }
    }

    bool OnLosingKeyboardFocus(GFxASCharacter*, GFxFocusMovedType fmtArg)
    {
        if (fmtArg == GFx_FocusMovedByMouse)
        {

        }
        return true;
    }

    void UpdateVariable()
    {
        if (!VariableName.IsEmpty())
        {
            GASEnvironment* envVar = GetASEnvironment();
            if (envVar)
            {
                VariableVal.SetString(envVar->CreateString(pDocument->GetText()));
                envVar->SetVariable(VariableName, VariableVal);
            }
        }
    }

    void NotifyChanged()
    {
        SetDirtyFlag();

        if (!VariableName.IsEmpty())
        UpdateVariable();
        GASEnvironment* envVar = GetASEnvironment();

        envVar->Push(GASValue(this));
        GASAsBroadcaster::BroadcastMessage(envVar, this, envVar->CreateConstString("onChanged"), 1, envVar->GetTopIndex());
        envVar->Drop1();
    }

    virtual GRectF GetBounds(const Matrix &tArg) const
    {
        return tArg.EncloseTransform(pDocument->GetViewRect());
    }

    virtual bool PointTestLocal(const GPointF &ptArg, UInt8 hitTestMaskArg = 0) const
    {
        if (IsHitTestDisableFlagSet())
        return false;
        if ((hitTestMaskArg & HitTest_IgnoreInvisible) && !GetVisible())
        return false;

        return pDocument->GetViewRect().Contains(ptArg);
    }

    void Display(GFxDisplayContext &contextArg, StackData stackDataArg)
    {
        GRenderer* rendererVar = contextArg.GetRenderer();
        if (!rendererVar)
        return;

        GRenderer::Matrix matVar = stackDataArg.stackMatrix * this->Matrix_1;
        GRenderer::Cxform cxVar = stackDataArg.stackColor * this->ColorTransform;

        GFxMovieRoot* rootVar = GetMovieRoot();
        if (!rootVar)
        return;

        if (!rootVar->GetVisibleFrameRectInTwips().Intersects(matVar.EncloseTransform(pDocument->GetViewRect())))
        if (!(contextArg.GetRenderFlags() & GFxRenderConfig::RF_NoViewCull))
        return;

        if ((fabs(cxVar.M_[3][0]) < 0.001f) &&
        (fabs(cxVar.M_[3][1]) < 1.0f) )
        return;

        if (BorderColor.GetAlpha() > 0 || BackgroundColor.GetAlpha() > 0)
        {
            static const UInt16 indices[6] = { 0, 1, 2, 2, 1, 3 };

            rendererVar->SetCxform(cxVar);
            Matrix mVar(matVar);
            GRectF newRectVar;
            GFx_RecalculateRectToFit16Bit(mVar, pDocument->GetViewRect(), &newRectVar);
            rendererVar->SetMatrix(mVar);

            GPointF coordsVar[4];
            coordsVar[0] = newRectVar.TopLeft();
            coordsVar[1] = newRectVar.TopRight();
            coordsVar[2] = newRectVar.BottomLeft();
            coordsVar[3] = newRectVar.BottomRight();

            GRenderer::VertexXY16i icoordsVar[4];
            icoordsVar[0].x = (SInt16) coordsVar[0].x;
            icoordsVar[0].y = (SInt16) coordsVar[0].y;
            icoordsVar[1].x = (SInt16) coordsVar[1].x;
            icoordsVar[1].y = (SInt16) coordsVar[1].y;
            icoordsVar[2].x = (SInt16) coordsVar[2].x;
            icoordsVar[2].y = (SInt16) coordsVar[2].y;
            icoordsVar[3].x = (SInt16) coordsVar[3].x;
            icoordsVar[3].y = (SInt16) coordsVar[3].y;

            const SInt16 linecoordsVar[10] =
            {

                (SInt16) coordsVar[0].x, (SInt16) coordsVar[0].y,
                (SInt16) coordsVar[1].x, (SInt16) coordsVar[1].y,
                (SInt16) coordsVar[3].x, (SInt16) coordsVar[3].y,
                (SInt16) coordsVar[2].x, (SInt16) coordsVar[2].y,
                (SInt16) coordsVar[0].x, (SInt16) coordsVar[0].y,
            };

            rendererVar->FillStyleColor(BackgroundColor);
            rendererVar->SetVertexData(icoordsVar, 4, GRenderer::Vertex_XY16i);

            rendererVar->SetIndexData(indices, 6, GRenderer::Index_16);
            rendererVar->DrawIndexedTriList(0, 0, 6, 0, 2);
            rendererVar->SetVertexData(0, 0, GRenderer::Vertex_None);

            rendererVar->SetVertexData(linecoordsVar, 5, GRenderer::Vertex_XY16i);
            rendererVar->LineStyleColor(BorderColor);
            rendererVar->DrawLineStrip(0, 4);

            rendererVar->SetVertexData(0, 0, GRenderer::Vertex_None);
            rendererVar->SetIndexData(0, 0, GRenderer::Index_None);
        }

        bool nextFrameVar = (Flags & Flags_NextFrame) != 0;
        Flags &= ~Flags_NextFrame;

        bool isFocusedVar = rootVar->IsFocused(this);
        pDocument->PreDisplay(contextArg, matVar, cxVar, isFocusedVar);
        if (pShadow)
        {
            for (UInt iVar = 0; iVar < pShadow->ShadowOffsets.size(); iVar++)
            {
                GMatrix2D shmVar(matVar);
                GRenderer::Cxform cVar(cxVar);
                cVar.M_[0][0] = cVar.M_[1][0] = cVar.M_[2][0] = 0;
                cVar.M_[0][1] = (Float)(pShadow->ShadowColor.GetRed());
                cVar.M_[1][1] = (Float)(pShadow->ShadowColor.GetGreen());
                cVar.M_[2][1] = (Float)(pShadow->ShadowColor.GetBlue());

                shmVar.PrependTranslation(pShadow->ShadowOffsets[iVar].x, pShadow->ShadowOffsets[iVar].y);
                pDocument->Display(contextArg, shmVar, cVar, nextFrameVar);
            }

            if (pShadow->TextOffsets.size() == 0)
            pDocument->Display(contextArg, matVar, cxVar, nextFrameVar);
            else
            {
                for (UInt jVar = 0; jVar < pShadow->TextOffsets.size(); jVar++)
                {
                    GMatrix2D shmVar(matVar);

                    shmVar.PrependTranslation(pShadow->TextOffsets[jVar].x, pShadow->TextOffsets[jVar].y);
                    pDocument->Display(contextArg, shmVar, cxVar, nextFrameVar);
                }
            }
        }
        else
        {
            pDocument->Display(contextArg, matVar, cxVar, nextFrameVar);
        }
        if (pDocument->HasEditorKit() && rootVar->IsFocused(this))
        pDocument->GetEditorKit()->Display(contextArg, matVar, cxVar);

        DoDisplayCallback();
        pDocument->PostDisplay(contextArg, matVar, cxVar, isFocusedVar);
    }

    void ResetBlink(bool stateArg = 1, bool blockedArg = 0)
    {
        if (pDocument->HasEditorKit())
        {
            pDocument->GetEditorKit()->ResetBlink(stateArg, blockedArg);
            SetDirtyFlag();
        }
    }

    void SetSelection(SPInt beginIndexArg, SPInt endIndexArg)
    {
        if (pDocument->HasEditorKit())
        {
            if (beginIndexArg == -1 || endIndexArg == -1)
            pDocument->GetEditorKit()->ClearSelection();
            else
            pDocument->GetEditorKit()->SetSelection((UPInt)beginIndexArg, (UPInt)endIndexArg);
            SetDirtyFlag();
        }
    }

    SPInt GetCaretIndex()
    {
        if (!IsReadOnly() || IsSelectable())
        {
            if (pDocument->HasEditorKit())
            {
                return (SPInt)pDocument->GetEditorKit()->GetCursorPos();
            }
        }
        return -1;
    }

    UPInt GetBeginIndex()
    {
        if ((!IsReadOnly() || IsSelectable()) && pDocument->HasEditorKit())
        {
            return pDocument->GetEditorKit()->GetBeginSelection();
        }
        return 0;
    }

    UPInt GetEndIndex()
    {
        if ((!IsReadOnly() || IsSelectable()) && pDocument->HasEditorKit())
        {
            return pDocument->GetEditorKit()->GetEndSelection();
        }
        return 0;
    }

    static void KeyProcessing(const GASFnCall& fnArg)
    {
        GASSERT(fnArg.ThisPtr && fnArg.ThisPtr->GetObjectType() == Object_TextField);
        GASSERT(fnArg.NArgs == 2);

        GFxEditTextCharacter* editCharVar = static_cast<GFxEditTextCharacter*>(fnArg.ThisPtr);
        if (editCharVar->pDocument->HasEditorKit() && (!editCharVar->IsReadOnly() || editCharVar->IsSelectable()))
        {
            switch (fnArg.Arg(0).ToInt32(fnArg.Env))
            {
                case 0:
                {
                    int argVar = fnArg.Arg(1).ToInt32(fnArg.Env);
                    editCharVar->pDocument->GetEditorKit()->OnKeyDown
                    (argVar & 0xFFFF, GFxSpecialKeysState(UInt8(argVar >> 16)));
                }
                break;
                case 1:
                {
                    int argVar = fnArg.Arg(1).ToInt32(fnArg.Env);
                    editCharVar->pDocument->GetEditorKit()->OnKeyUp
                    (argVar & 0xFFFF, GFxSpecialKeysState(UInt8(argVar >> 16)));
                }
                break;
                case 2:
                editCharVar->pDocument->GetEditorKit()->OnChar((wchar_t)fnArg.Arg(1).ToInt32(fnArg.Env));
                break;
                default: GASSERT(0); break;
            }
        }
    }
    virtual bool OnKeyEvent(const GFxEventId& idArg, int* keyMaskArg)
    {
        GUNUSED(keyMaskArg);

        if (!((*keyMaskArg) & GFxCharacter::KeyMask_FocusedItemHandled))
        {
            GFxMovieRoot* rootVar = GetMovieRoot();
            if (rootVar && rootVar->IsFocused(this))
            {
                if (idArg.Id == GFxEventId::Event_KeyDown || idArg.Id == GFxEventId::Event_KeyUp)
                {

                    if (pDocument->HasEditorKit() && (!IsReadOnly() || IsSelectable()))
                    {

                        GASValueArray aramsVar;
                        int vVar = idArg.KeyCode | (UInt32(idArg.SpecialKeysState.States) << 16);
                        if (idArg.Id == GFxEventId::Event_KeyDown)
                        aramsVar.push_back(GASValue(int(0)));
                        else
                        aramsVar.push_back(GASValue(int(1)));
                        aramsVar.push_back(GASValue(vVar));
                        rootVar->InsertEmptyAction()->SetAction(this,
                        GFxEditTextCharacter::KeyProcessing, &aramsVar);
                    }
                    (*keyMaskArg) |= GFxCharacter::KeyMask_FocusedItemHandled;
                    return true;
                }
            }
        }
        return false;
    }

    virtual bool OnCharEvent(UInt32 wcharCodeArg)
    {

        GFxMovieRoot* rootVar = GetMovieRoot();
        if (rootVar && pDocument->HasEditorKit() && (!IsReadOnly() || IsSelectable()))
        {

            GASValueArray aramsVar;
            aramsVar.push_back(GASValue(int(2)));
            aramsVar.push_back(GASValue(int(wcharCodeArg)));
            rootVar->InsertEmptyAction()->SetAction(this,
            GFxEditTextCharacter::KeyProcessing, &aramsVar);
        }
        return true;
    }

    bool OnMouseWheelEvent(int mwDeltaArg)
    {
        GUNUSED(mwDeltaArg);
        if (IsMouseWheelEnabled() && IsSelectable())
        {
            SInt vscrollVar = (SInt)pDocument->GetVScrollOffset();
            vscrollVar -= mwDeltaArg;
            if (vscrollVar < 0)
            vscrollVar = 0;
            if (vscrollVar > (SInt)pDocument->GetMaxVScroll())
            vscrollVar = (SInt)pDocument->GetMaxVScroll();
            pDocument->SetVScrollOffset((UInt)vscrollVar);
            SetDirtyFlag();
            return true;
        }
        return false;
    }

    void AddIdImageDescAssoc(const char* idStrArg, GFxTextImageDesc* descArg)
    {
        if (!pImageDescAssoc)
        pImageDescAssoc = new GFxStringHash<GPtr<GFxTextImageDesc> >;
        pImageDescAssoc->set(idStrArg, descArg);
    }
    void RemoveIdImageDescAssoc(const char* idStrArg)
    {
        if (pImageDescAssoc)
        {
            pImageDescAssoc->remove(idStrArg);
        }
    }
    void ClearIdImageDescAssoc()
    {
        delete pImageDescAssoc;
        pImageDescAssoc = NULL;
    }

    virtual void SetOverwriteMode(bool overwModeArg = true)
    {
        if (pDocument->HasEditorKit())
        {
            if (overwModeArg)
            pDocument->GetEditorKit()->SetOverwriteMode();
            else
            pDocument->GetEditorKit()->ClearOverwriteMode();
        }
    }

    virtual void SetWideCursor(bool wideCursorArg = true)
    {
        if (pDocument->HasEditorKit())
        {
            if (wideCursorArg)
            pDocument->GetEditorKit()->SetWideCursor();
            else
            pDocument->GetEditorKit()->ClearWideCursor();
            SetDirtyFlag();
        }
    }

    virtual void OnEventUnload()
    {
#ifndef GFC_NO_IME_SUPPORT

        GFxMovieRoot* rootVar = GetMovieRoot();
        if (rootVar)
        {
            GPtr<GFxIMEManager> pIMEManagerVar = rootVar->GetIMEManager();
            if (pIMEManagerVar && pIMEManagerVar->IsTextFieldFocused(this))
            {
                pIMEManagerVar->DoFinalize();
            }
        }
#endif
        SetDirtyFlag();
        GFxASCharacter::OnEventUnload();
    }

    virtual void ReplaceText(const wchar_t*, UPInt len, UPInt beginPos, UPInt endPos);
    virtual GRectF GetCursorBounds(UPInt cursorPos, Float* phscroll, Float* pvscroll);
    virtual UInt32 GetSelectedTextColor() const;
    virtual UInt32 GetSelectedBackgroundColor() const;

#ifndef GFC_NO_IME_SUPPORT

    virtual bool IsIMEEnabled() const { return !IsIMEDisabledFlag() && !IsReadOnly() && !IsPassword(); }
    virtual void CreateCompositionString();
    virtual void ClearCompositionString();
    virtual void ReleaseCompositionString();
    virtual void CommitCompositionString(const wchar_t* pstr, UPInt len);
    virtual void SetCompositionStringText(const wchar_t* pstr, UPInt len);
    virtual void SetCompositionStringPosition(UPInt pos);
    virtual UPInt GetCompositionStringPosition() const;
    virtual UPInt GetCompositionStringLength() const;
    virtual void SetCursorInCompositionString(UPInt pos);
    virtual void SetCompositionStringHighlighting(bool v = true);

    virtual void HighlightCompositionString(GFxTextIMEStyle::Category hcategory);
    virtual void HighlightCompositionStringText(UPInt posInCompStr, UPInt len, GFxTextIMEStyle::Category hcategory);
#endif

};

GFxCharacter* GFxEditTextCharacterDef::CreateCharacterInstance(GFxASCharacter* arentArg, GFxResourceId idArg,
GFxMovieDefImpl *bindingImplArg)
{
    GFxEditTextCharacter* chVar = new GFxEditTextCharacter(this, bindingImplArg, arentArg, idArg);
    return chVar;
}

void GSTDCALL GFx_DefineEditTextLoader(GFxLoadProcess* pArg, const GFxTagInfo& tagInfoArg)
{
    GASSERT(tagInfoArg.TagType == GFxTag_DefineEditText);

    UInt16 characterIdVar = pArg->ReadU16();

    GPtr<GFxEditTextCharacterDef> chVar = *new GFxEditTextCharacterDef();
    pArg->LogParse("EditTextChar, id = %d\n", characterIdVar);
    chVar->Read(pArg, tagInfoArg.TagType);

    pArg->AddResource(GFxResourceId(characterIdVar), chVar);
}

void GFxEditTextCharacter::SetTextFormat(const GASFnCall& fnArg)
{
    if (fnArg.ThisPtr && fnArg.ThisPtr->GetObjectType() == Object_TextField)
    {
        GFxEditTextCharacter* thisVar = static_cast<GFxEditTextCharacter*>(fnArg.ThisPtr);
        if (fnArg.NArgs == 1)
        {

            GASObject* objValVar = fnArg.Arg(0).ToObject();
            if (objValVar && objValVar->GetObjectType() == Object_TextFormat)
            {
                GASTextFormatObject* textFormatObjVar = static_cast<GASTextFormatObject*>(objValVar);
                thisVar->pDocument->SetTextFormat(textFormatObjVar->TextFormat);
                thisVar->pDocument->SetParagraphFormat(textFormatObjVar->ParagraphFormat);
                thisVar->SetDirtyFlag();
            }
        }
        else if (fnArg.NArgs == 2)
        {

            GASObject* objValVar = fnArg.Arg(1).ToObject();
            if (objValVar && objValVar->GetObjectType() == Object_TextFormat)
            {
                GASTextFormatObject* textFormatObjVar = static_cast<GASTextFormatObject*>(objValVar);
                thisVar->pDocument->SetTextFormat(textFormatObjVar->TextFormat, (UInt)fnArg.Arg(0).ToNumber(fnArg.Env));
                thisVar->pDocument->SetParagraphFormat(textFormatObjVar->ParagraphFormat, (UInt)fnArg.Arg(0).ToNumber(fnArg.Env));
                thisVar->SetDirtyFlag();
            }
        }
        else if (fnArg.NArgs >= 3)
        {

            GASObject* objValVar = fnArg.Arg(2).ToObject();
            if (objValVar && objValVar->GetObjectType() == Object_TextFormat)
            {
                UInt beginIndexVar = (UInt)fnArg.Arg(0).ToNumber(fnArg.Env);
                UInt endIndexVar = (UInt)fnArg.Arg(1).ToNumber(fnArg.Env);
                if (beginIndexVar <= endIndexVar)
                {
                    GASTextFormatObject* textFormatObjVar = static_cast<GASTextFormatObject*>(objValVar);
                    thisVar->pDocument->SetTextFormat(textFormatObjVar->TextFormat, beginIndexVar, endIndexVar);
                    thisVar->pDocument->SetParagraphFormat(textFormatObjVar->ParagraphFormat, beginIndexVar, endIndexVar);
                    thisVar->SetDirtyFlag();
                }
            }
        }
    }
}

void GFxEditTextCharacter::GetTextFormat(const GASFnCall& fnArg)
{
    if (fnArg.ThisPtr && fnArg.ThisPtr->GetObjectType() == Object_TextField)
    {
        GFxEditTextCharacter* thisVar = static_cast<GFxEditTextCharacter*>(fnArg.ThisPtr);
        UPInt beginIndexVar = 0, endIndexVar = GFC_MAX_UPINT;
        if (fnArg.NArgs >= 1)
        {

            GASNumber vVar = fnArg.Arg(0).ToNumber(fnArg.Env);
            if (vVar >= 0)
            beginIndexVar = (UInt)vVar;
        }
        if (fnArg.NArgs >= 2)
        {

            GASNumber vVar = fnArg.Arg(1).ToNumber(fnArg.Env);
            if (vVar >= 0)
            endIndexVar = (UInt)vVar;
        }
        if (beginIndexVar <= endIndexVar)
        {
            GFxTextFormat textFmtVar;
            GFxTextParagraphFormat araFmtVar;
            thisVar->pDocument->GetTextAndParagraphFormat(&textFmtVar, &araFmtVar, beginIndexVar, endIndexVar);

            GPtr<GASTextFormatObject> asTextFmtVar = *new GASTextFormatObject(fnArg.Env);
            asTextFmtVar->SetTextFormat(fnArg.Env->GetSC(), textFmtVar);
            asTextFmtVar->SetParagraphFormat(fnArg.Env->GetSC(), araFmtVar);
            fnArg.Result->SetAsObject(asTextFmtVar);
        }
        else
        fnArg.Result->SetUndefined();
    }
    else
    fnArg.Result->SetUndefined();
}

void GFxEditTextCharacter::GetNewTextFormat(const GASFnCall& fnArg)
{
    if (fnArg.ThisPtr && fnArg.ThisPtr->GetObjectType() == Object_TextField)
    {
        GFxEditTextCharacter* thisVar = static_cast<GFxEditTextCharacter*>(fnArg.ThisPtr);
        const GFxTextFormat* textFmtVar = thisVar->pDocument->GetDefaultTextFormat();
        const GFxTextParagraphFormat* paraFmtVar = thisVar->pDocument->GetDefaultParagraphFormat();

        GPtr<GASTextFormatObject> asTextFmtVar = *new GASTextFormatObject(fnArg.Env);
        if (textFmtVar)
        asTextFmtVar->SetTextFormat(fnArg.Env->GetSC(), *textFmtVar);
        if (paraFmtVar)
        asTextFmtVar->SetParagraphFormat(fnArg.Env->GetSC(), *paraFmtVar);
        fnArg.Result->SetAsObject(asTextFmtVar);
    }
    else
    fnArg.Result->SetUndefined();
}

void GFxEditTextCharacter::SetNewTextFormat(const GASFnCall& fnArg)
{
    if (fnArg.ThisPtr && fnArg.ThisPtr->GetObjectType() == Object_TextField)
    {
        GFxEditTextCharacter* thisVar = static_cast<GFxEditTextCharacter*>(fnArg.ThisPtr);
        if (fnArg.NArgs >= 1)
        {
            GASObject* objValVar = fnArg.Arg(0).ToObject();
            if (objValVar && objValVar->GetObjectType() == Object_TextFormat)
            {
                GASTextFormatObject* textFormatObjVar = static_cast<GASTextFormatObject*>(objValVar);

                const GFxTextFormat* textFmtVar = thisVar->pDocument->GetDefaultTextFormat();
                const GFxTextParagraphFormat* paraFmtVar = thisVar->pDocument->GetDefaultParagraphFormat();
                thisVar->pDocument->SetDefaultTextFormat(textFmtVar->Merge(textFormatObjVar->TextFormat));
                thisVar->pDocument->SetDefaultParagraphFormat(paraFmtVar->Merge(textFormatObjVar->ParagraphFormat));
            }
        }
    }
}

void GFxEditTextCharacter::ReplaceText(const GASFnCall& fnArg)
{
    if (fnArg.ThisPtr && fnArg.ThisPtr->GetObjectType() == Object_TextField)
    {
        GFxEditTextCharacter* thisVar = static_cast<GFxEditTextCharacter*>(fnArg.ThisPtr);
        if (fnArg.NArgs >= 3)
        {
            GASNumber startVar = fnArg.Arg(0).ToNumber(fnArg.Env);
            GASNumber endVar = fnArg.Arg(1).ToNumber(fnArg.Env);
            GASString strVar = fnArg.Arg(2).ToString(fnArg.Env);

            UInt lenVar = strVar.GetLength();
            UInt startPosVar = UInt(startVar);
            UInt endPosVar = UInt(endVar);
            if (startPosVar <= endPosVar)
            {

                const GFxTextFormat* textFmtVar;
                const GFxTextParagraphFormat* paraFmtVar;
                if (startPosVar >= thisVar->pDocument->GetLength())
                {

                    textFmtVar = thisVar->pDocument->GetDefaultTextFormat();
                    paraFmtVar = thisVar->pDocument->GetDefaultParagraphFormat();
                }
                else
                thisVar->pDocument->GetTextAndParagraphFormat(&textFmtVar, &paraFmtVar, startPosVar);

                wchar_t bufVar[1024];
                if (lenVar < sizeof(bufVar)/sizeof(bufVar[0]))
                {
                    GUTF8Util::DecodeString(bufVar, strVar.ToCStr());
                    thisVar->pDocument->ReplaceText(bufVar, startPosVar, endPosVar);
                }
                else
                {
                    wchar_t* bufPtrVar = (wchar_t*)GALLOC((lenVar + 1) * sizeof(wchar_t));
                    GUTF8Util::DecodeString(bufPtrVar, strVar.ToCStr());
                    thisVar->pDocument->ReplaceText(bufPtrVar, startPosVar, endPosVar);
                    GFREE(bufPtrVar);
                }
                if (thisVar->pDocument->HasEditorKit())
                thisVar->pDocument->GetEditorKit()->SetCursorPos(startPosVar + lenVar, false);
                if (paraFmtVar)
                thisVar->pDocument->SetParagraphFormat(*paraFmtVar, startPosVar, startPosVar + lenVar);
                if (textFmtVar)
                {
                    thisVar->pDocument->SetTextFormat(*textFmtVar, startPosVar, startPosVar + lenVar);
                }
                thisVar->SetDirtyFlag();
            }
        }
    }
}

void GFxEditTextCharacter::ReplaceSel(const GASFnCall& fnArg)
{
    if (fnArg.ThisPtr && fnArg.ThisPtr->GetObjectType() == Object_TextField)
    {
        GFxEditTextCharacter* thisVar = static_cast<GFxEditTextCharacter*>(fnArg.ThisPtr);
        if (fnArg.NArgs >= 1 && thisVar->pDocument->HasEditorKit())
        {
            GASString strVar = fnArg.Arg(0).ToString(fnArg.Env);

            const GFxTextFormat* textFmtVar = thisVar->pDocument->GetDefaultTextFormat();
            const GFxTextParagraphFormat* paraFmtVar = thisVar->pDocument->GetDefaultParagraphFormat();

            UInt lenVar = strVar.GetLength();
            UPInt startPosVar = thisVar->pDocument->GetEditorKit()->GetBeginSelection();
            UPInt endPosVar = thisVar->pDocument->GetEditorKit()->GetEndSelection();
            wchar_t bufVar[1024];
            if (lenVar < sizeof(bufVar)/sizeof(bufVar[0]))
            {
                GUTF8Util::DecodeString(bufVar, strVar.ToCStr());
                thisVar->pDocument->ReplaceText(bufVar, startPosVar, endPosVar);
            }
            else
            {
                wchar_t* bufPtrVar = (wchar_t*)GALLOC((lenVar + 1) * sizeof(wchar_t));
                GUTF8Util::DecodeString(bufPtrVar, strVar.ToCStr());
                thisVar->pDocument->ReplaceText(bufPtrVar, startPosVar, endPosVar);
                GFREE(bufPtrVar);
            }
            thisVar->pDocument->GetEditorKit()->SetCursorPos(startPosVar + lenVar, false);
            if (paraFmtVar)
            thisVar->pDocument->SetParagraphFormat(*paraFmtVar, startPosVar, startPosVar + lenVar);
            if (textFmtVar)
            thisVar->pDocument->SetTextFormat(*textFmtVar, startPosVar, startPosVar + lenVar);
            thisVar->SetDirtyFlag();
        }
    }
}

void GFxEditTextCharacter::AppendText(const GASFnCall& fnArg)
{
    if (fnArg.ThisPtr && fnArg.ThisPtr->GetObjectType() == Object_TextField)
    {
        GFxEditTextCharacter* thisVar = static_cast<GFxEditTextCharacter*>(fnArg.ThisPtr);
        if (fnArg.NArgs >= 1)
        {
            GASString strVar = fnArg.Arg(0).ToString(fnArg.Env);
            thisVar->pDocument->AppendText(strVar.ToCStr());
            thisVar->SetDirtyFlag();
        }
    }
}

void GFxEditTextCharacter::AppendHtml(const GASFnCall& fnArg)
{
    if (fnArg.ThisPtr && fnArg.ThisPtr->GetObjectType() == Object_TextField)
    {
        GFxEditTextCharacter* thisVar = static_cast<GFxEditTextCharacter*>(fnArg.ThisPtr);
        if (fnArg.NArgs >= 1)
        {
            GASString strVar = fnArg.Arg(0).ToString(fnArg.Env);
            thisVar->pDocument->AppendHtml(strVar.ToCStr());
            thisVar->SetDirtyFlag();
        }
    }
}

void GFxEditTextCharacter::RemoveTextField(const GASFnCall& fnArg)
{
    if (fnArg.ThisPtr && fnArg.ThisPtr->GetObjectType() == Object_TextField)
    {
        GFxEditTextCharacter* thisVar = static_cast<GFxEditTextCharacter*>(fnArg.ThisPtr);
        if (thisVar->GetDepth() < 16384)
        {
            thisVar->LogScriptWarning("%s.removeMovieClip() failed - depth must be >= 0\n",
            thisVar->GetName().ToCStr());
            return;
        }
        thisVar->RemoveDisplayObject();
    }
}

void GFxEditTextCharacter::GetCharBoundaries(const GASFnCall& fnArg)
{
    if (fnArg.ThisPtr && fnArg.ThisPtr->GetObjectType() == Object_TextField)
    {
        GFxEditTextCharacter* thisVar = static_cast<GFxEditTextCharacter*>(fnArg.ThisPtr);
        if (fnArg.NArgs >= 1)
        {
            UInt charIndexVar = (UInt)fnArg.Arg(0).ToNumber(fnArg.Env);
            GRectF charBoundsVar;
            charBoundsVar.Clear();
            if (thisVar->pDocument->GetCharBoundaries(&charBoundsVar, charIndexVar))
            {

#ifndef GFC_NO_FXPLAYER_AS_RECTANGLE
                GPtr<GASRectangleObject> rectVar = *new GASRectangleObject(fnArg.Env);

                GASRect gasRectVar;
                gasRectVar.Left = TwipsToPixels(GASNumber(charBoundsVar.Left));
                gasRectVar.Top = TwipsToPixels(GASNumber(charBoundsVar.Top));
                gasRectVar.Right = TwipsToPixels(GASNumber(charBoundsVar.Right));
                gasRectVar.Bottom = TwipsToPixels(GASNumber(charBoundsVar.Bottom));

                rectVar->SetProperties(fnArg.Env, gasRectVar);

#else
                GPtr<GASObject> rectVar = *new GASObject(fnArg.Env);

                GASStringContext *psc = fnArg.Env->GetSC();
                rectVar->SetConstMemberRaw(psc, "x", TwipsToPixels(GASNumber(charBoundsVar.Left)));
                rectVar->SetConstMemberRaw(psc, "y", TwipsToPixels(GASNumber(charBoundsVar.Top)));
                rectVar->SetConstMemberRaw(psc, "width", TwipsToPixels(GASNumber(charBoundsVar.Right)));
                rectVar->SetConstMemberRaw(psc, "height", TwipsToPixels(GASNumber(charBoundsVar.Bottom)));
#endif
                fnArg.Result->SetAsObject(rectVar.GetPtr());
            }
            else
            fnArg.Result->SetNull();
        }
    }
}

void GFxEditTextCharacter::GetExactCharBoundaries(const GASFnCall& fnArg)
{
    if (fnArg.ThisPtr && fnArg.ThisPtr->GetObjectType() == Object_TextField)
    {
        GFxEditTextCharacter* thisVar = static_cast<GFxEditTextCharacter*>(fnArg.ThisPtr);
        if (fnArg.NArgs >= 1)
        {
            UInt charIndexVar = (UInt)fnArg.Arg(0).ToNumber(fnArg.Env);
            GRectF charBoundsVar;
            charBoundsVar.Clear();
            if (thisVar->pDocument->GetExactCharBoundaries(&charBoundsVar, charIndexVar))
            {

#ifndef GFC_NO_FXPLAYER_AS_RECTANGLE
                GPtr<GASRectangleObject> rectVar = *new GASRectangleObject(fnArg.Env);

                GASRect gasRectVar;
                gasRectVar.Left = TwipsToPixels(GASNumber(charBoundsVar.Left));
                gasRectVar.Top = TwipsToPixels(GASNumber(charBoundsVar.Top));
                gasRectVar.Right = TwipsToPixels(GASNumber(charBoundsVar.Right));
                gasRectVar.Bottom = TwipsToPixels(GASNumber(charBoundsVar.Bottom));
                rectVar->SetProperties(fnArg.Env, gasRectVar);

#else
                GPtr<GASObject> rectVar = *new GASObject(fnArg.Env);

                GASStringContext *psc = fnArg.Env->GetSC();
                rectVar->SetConstMemberRaw(psc, "x", TwipsToPixels(GASNumber(charBoundsVar.Left)));
                rectVar->SetConstMemberRaw(psc, "y", TwipsToPixels(GASNumber(charBoundsVar.Top)));
                rectVar->SetConstMemberRaw(psc, "width", TwipsToPixels(GASNumber(charBoundsVar.Right)));
                rectVar->SetConstMemberRaw(psc, "height", TwipsToPixels(GASNumber(charBoundsVar.Bottom)));
#endif
                fnArg.Result->SetAsObject(rectVar.GetPtr());
            }
            else
            fnArg.Result->SetNull();
        }
    }
}

void GFxEditTextCharacter::GetCharIndexAtPoint(const GASFnCall& fnArg)
{
    if (fnArg.ThisPtr && fnArg.ThisPtr->GetObjectType() == Object_TextField)
    {
        GFxEditTextCharacter* thisVar = static_cast<GFxEditTextCharacter*>(fnArg.ThisPtr);
        if (fnArg.NArgs >= 2)
        {
            GASNumber xVar = fnArg.Arg(0).ToNumber(fnArg.Env);
            GASNumber yVar = fnArg.Arg(1).ToNumber(fnArg.Env);
            UPInt osVar = thisVar->pDocument->GetCharIndexAtPoint(Float(PixelsToTwips(xVar)), Float(PixelsToTwips(yVar)));
            if (!GTL::IsMax(osVar))
            fnArg.Result->SetNumber(GASNumber(osVar));
            else
            fnArg.Result->SetNumber(-1);
        }
    }
}

void GFxEditTextCharacter::GetLineIndexAtPoint(const GASFnCall& fnArg)
{
    if (fnArg.ThisPtr && fnArg.ThisPtr->GetObjectType() == Object_TextField)
    {
        GFxEditTextCharacter* thisVar = static_cast<GFxEditTextCharacter*>(fnArg.ThisPtr);
        if (fnArg.NArgs >= 2)
        {
            GASNumber xVar = fnArg.Arg(0).ToNumber(fnArg.Env);
            GASNumber yVar = fnArg.Arg(1).ToNumber(fnArg.Env);
            UInt osVar = thisVar->pDocument->GetLineIndexAtPoint(Float(PixelsToTwips(xVar)), Float(PixelsToTwips(yVar)));
            if (!GTL::IsMax(osVar))
            fnArg.Result->SetNumber(GASNumber(osVar));
            else
            fnArg.Result->SetNumber(-1);
        }
    }
}

void GFxEditTextCharacter::GetLineOffset(const GASFnCall& fnArg)
{
    if (fnArg.ThisPtr && fnArg.ThisPtr->GetObjectType() == Object_TextField)
    {
        GFxEditTextCharacter* thisVar = static_cast<GFxEditTextCharacter*>(fnArg.ThisPtr);
        if (fnArg.NArgs >= 1)
        {
            SInt lineIndexVar = SInt(fnArg.Arg(0).ToNumber(fnArg.Env));
            if (lineIndexVar < 0)
            fnArg.Result->SetNumber(-1);
            else
            {
                UPInt offVar = thisVar->pDocument->GetLineOffset(UInt(lineIndexVar));
                if (!GTL::IsMax(offVar))
                fnArg.Result->SetNumber(GASNumber(offVar));
                else
                fnArg.Result->SetNumber(-1);
            }
        }
    }
}

void GFxEditTextCharacter::GetLineLength(const GASFnCall& fnArg)
{
    if (fnArg.ThisPtr && fnArg.ThisPtr->GetObjectType() == Object_TextField)
    {
        GFxEditTextCharacter* thisVar = static_cast<GFxEditTextCharacter*>(fnArg.ThisPtr);
        if (fnArg.NArgs >= 1)
        {
            SInt lineIndexVar = SInt(fnArg.Arg(0).ToNumber(fnArg.Env));
            if (lineIndexVar < 0)
            fnArg.Result->SetNumber(-1);
            else
            {
                UPInt lenVar = thisVar->pDocument->GetLineLength(UInt(lineIndexVar));
                if (!GTL::IsMax(lenVar))
                fnArg.Result->SetNumber(GASNumber(lenVar));
                else
                fnArg.Result->SetNumber(-1);
            }
        }
    }
}

void GFxEditTextCharacter::GetLineMetrics(const GASFnCall& fnArg)
{
    if (fnArg.ThisPtr && fnArg.ThisPtr->GetObjectType() == Object_TextField)
    {
        GFxEditTextCharacter* thisVar = static_cast<GFxEditTextCharacter*>(fnArg.ThisPtr);
        if (fnArg.NArgs >= 1)
        {
            SInt lineIndexVar = SInt(fnArg.Arg(0).ToNumber(fnArg.Env));
            if (lineIndexVar < 0)
            fnArg.Result->SetUndefined();
            else
            {
                GFxTextDocView::LineMetrics metricsVar;
                bool rvVar = thisVar->pDocument->GetLineMetrics(UInt(lineIndexVar), &metricsVar);
                if (rvVar)
                {
                    GPtr<GASObject> objVar = *new GASObject(fnArg.Env);
                    objVar->SetConstMemberRaw(fnArg.Env->GetSC(), "ascent", GASValue(TwipsToPixels((GASNumber)metricsVar.Ascent)));
                    objVar->SetConstMemberRaw(fnArg.Env->GetSC(), "descent", GASValue(TwipsToPixels((GASNumber)metricsVar.Descent)));
                    objVar->SetConstMemberRaw(fnArg.Env->GetSC(), "width", GASValue(TwipsToPixels((GASNumber)metricsVar.Width)));
                    objVar->SetConstMemberRaw(fnArg.Env->GetSC(), "height", GASValue(TwipsToPixels((GASNumber)metricsVar.Height)));
                    objVar->SetConstMemberRaw(fnArg.Env->GetSC(), "leading", GASValue(TwipsToPixels((GASNumber)metricsVar.Leading)));
                    objVar->SetConstMemberRaw(fnArg.Env->GetSC(), "x", GASValue(TwipsToPixels((GASNumber)metricsVar.FirstCharXOff)));
                    fnArg.Result->SetAsObject(objVar);
                }
                else
                fnArg.Result->SetUndefined();
            }
        }
    }
}

void GFxEditTextCharacter::GetLineText(const GASFnCall& fnArg)
{
    if (fnArg.ThisPtr && fnArg.ThisPtr->GetObjectType() == Object_TextField)
    {
        GFxEditTextCharacter* thisVar = static_cast<GFxEditTextCharacter*>(fnArg.ThisPtr);
        if (fnArg.NArgs >= 1)
        {
            SInt lineIndexVar = SInt(fnArg.Arg(0).ToNumber(fnArg.Env));
            if (lineIndexVar < 0)
            fnArg.Result->SetUndefined();
            else
            {
                UPInt lenVar = 0;
                const wchar_t* textVar = thisVar->pDocument->GetLineText(UInt(lineIndexVar), &lenVar);
                if (textVar)
                {
                    GFxString strVar;
                    strVar.AppendString(textVar, (SPInt)lenVar);
                    GASString asstrVar = fnArg.Env->CreateString(strVar);
                    fnArg.Result->SetString(asstrVar);
                }
                else
                fnArg.Result->SetString(fnArg.Env->CreateConstString(""));
            }
        }
    }
}

void GFxEditTextCharacter::GetFirstCharInParagraph(const GASFnCall& fnArg)
{
    if (fnArg.ThisPtr && fnArg.ThisPtr->GetObjectType() == Object_TextField)
    {
        GFxEditTextCharacter* thisVar = static_cast<GFxEditTextCharacter*>(fnArg.ThisPtr);
        if (fnArg.NArgs >= 1)
        {
            SInt charIndexVar = SInt(fnArg.Arg(0).ToNumber(fnArg.Env));
            if (charIndexVar < 0)
            fnArg.Result->SetNumber(-1);
            else
            {
                UPInt offVar = thisVar->pDocument->GetFirstCharInParagraph(UInt(charIndexVar));
                if (!GTL::IsMax(offVar))
                fnArg.Result->SetNumber(GASNumber(offVar));
                else
                fnArg.Result->SetNumber(-1);
            }
        }
    }
}

void GFxEditTextCharacter::GetLineIndexOfChar(const GASFnCall& fnArg)
{
    if (fnArg.ThisPtr && fnArg.ThisPtr->GetObjectType() == Object_TextField)
    {
        GFxEditTextCharacter* thisVar = static_cast<GFxEditTextCharacter*>(fnArg.ThisPtr);
        if (fnArg.NArgs >= 1)
        {
            SInt charIndexVar = SInt(fnArg.Arg(0).ToNumber(fnArg.Env));
            if (charIndexVar < 0)
            fnArg.Result->SetNumber(-1);
            else
            {
                UInt offVar = thisVar->pDocument->GetLineIndexOfChar(UInt(charIndexVar));
                if (!GTL::IsMax(offVar))
                fnArg.Result->SetNumber(GASNumber(offVar));
                else
                fnArg.Result->SetNumber(-1);
            }
        }
    }
}

void GFxEditTextCharacter::ProceedImageSubstitution(const GASFnCall& fnArg, int idxArg, const GASValue* veArg)
{
    if (veArg && veArg->IsObject())
    {
        GASObject* eobjVar = veArg->ToObject();
        GASSERT(eobjVar);
        GASValue valVar;
        GFxTextDocView::ImageSubstitutor* imgSubstVar = pDocument->CreateImageSubstitutor();
        if (!imgSubstVar)
        return;
        GFxTextDocView::ImageSubstitutor::Element isElemVar;
        if (eobjVar->GetConstMemberRaw (fnArg.Env->GetSC(), "subString", &valVar))
        {
            GASString strVar = valVar.ToString(fnArg.Env);
            UPInt wstrLenVar = strVar.GetLength();
            wstrLenVar = GTL::gpmin(wstrLenVar, (UPInt)(sizeof(isElemVar.SubString)/sizeof(isElemVar.SubString[0]) - 1));

            GUTF8Util::DecodeString(isElemVar.SubString, strVar.ToCStr(), wstrLenVar + 1);
            isElemVar.SubStringLen = (UByte)wstrLenVar;

            if (isElemVar.SubStringLen > 15)
            {
                LogScriptWarning("%s.setImageSubstitutions() failed for #%d element - length of subString should not exceed 15 characters\n",
                GetName().ToCStr(), idxArg);
                return;
            }
        }
        else
        {

            LogScriptWarning("%s.setImageSubstitutions() failed for #%d element - subString should be specified\n",
            GetName().ToCStr(), idxArg);
            return;
        }
        GPtr<GFxShapeWithStyles> imgShapeVar;
        Float screenWidthVar = 0, screenHeightVar = 0;
        Float origWidthVar = 0, origHeightVar = 0;
        Float baseLineXVar = 0, baseLineYVar = 0;
        const char* idStrVar = NULL;
        if (eobjVar->GetConstMemberRaw (fnArg.Env->GetSC(), "image", &valVar))
        {
            GASObject* iobjVar = valVar.ToObject();
            if (iobjVar && iobjVar->GetObjectType() == Object_BitmapData)
            {
                GASBitmapData* bmpDataVar = static_cast<GASBitmapData*>(iobjVar);
                GFxImageResource* imgResVar = bmpDataVar->GetImage();
                imgShapeVar = *new GFxShapeWithStyles(0x1FE2);
                imgShapeVar->SetToImage(imgResVar, true);

                screenWidthVar = origWidthVar = (Float)PixelsToTwips(imgResVar->GetWidth());
                screenHeightVar = origHeightVar = (Float)PixelsToTwips(imgResVar->GetHeight());
                if (origWidthVar == 0 || origHeightVar == 0)
                {
                    LogScriptWarning("%s.setImageSubstitutions() failed for #%d element - image has one zero dimension\n",
                    GetName().ToCStr(), idxArg);
                    return;
                }
            }
        }
        if (!imgShapeVar)
        {
            LogScriptWarning("%s.setImageSubstitutions() failed for #%d element - 'image' is not specified or not a BitmapData\n",
            GetName().ToCStr(), idxArg);
            return;
        }
        if (eobjVar->GetConstMemberRaw (fnArg.Env->GetSC(), "width", &valVar))
        {
            GASNumber vVar = valVar.ToNumber(fnArg.Env);
            screenWidthVar = (Float)PixelsToTwips(vVar);
        }
        if (eobjVar->GetConstMemberRaw (fnArg.Env->GetSC(), "height", &valVar))
        {
            GASNumber vVar = valVar.ToNumber(fnArg.Env);
            screenHeightVar = (Float)PixelsToTwips(vVar);
        }
        if (eobjVar->GetConstMemberRaw (fnArg.Env->GetSC(), "baseLineX", &valVar))
        {
            GASNumber vVar = valVar.ToNumber(fnArg.Env);
            baseLineXVar = (Float)PixelsToTwips(vVar);
        }
        if (eobjVar->GetConstMemberRaw (fnArg.Env->GetSC(), "baseLineY", &valVar))
        {
            GASNumber vVar = valVar.ToNumber(fnArg.Env);
            baseLineYVar = (Float)PixelsToTwips(vVar);
        }
        else
        {

            baseLineYVar = origHeightVar - PixelsToTwips(1.0f);
        }
        if (eobjVar->GetConstMemberRaw (fnArg.Env->GetSC(), "id", &valVar))
        {
            idStrVar = valVar.ToString(fnArg.Env).ToCStr();
        }

        isElemVar.pImageDesc = *new GFxTextImageDesc;
        GASSERT(isElemVar.pImageDesc);
        isElemVar.pImageDesc->pImageShape = imgShapeVar;
        isElemVar.pImageDesc->BaseLineX = (SInt)baseLineXVar;
        isElemVar.pImageDesc->BaseLineY = (SInt)baseLineYVar;
        isElemVar.pImageDesc->ScreenWidth = (UInt)screenWidthVar;
        isElemVar.pImageDesc->ScreenHeight = (UInt)screenHeightVar;
        if (idStrVar)
        AddIdImageDescAssoc(idStrVar, isElemVar.pImageDesc);
        isElemVar.pImageDesc->Matrix.AppendTranslation(-baseLineXVar, -baseLineYVar);
        isElemVar.pImageDesc->Matrix.AppendScaling(screenWidthVar/origWidthVar, screenHeightVar/origHeightVar);

        imgSubstVar->AddImageDesc(isElemVar);
        pDocument->SetCompleteReformatReq();
        SetDirtyFlag();
    }
}

void GFxEditTextCharacter::SetImageSubstitutions(const GASFnCall& fnArg)
{
    fnArg.Result->SetBool(false);
    if (fnArg.ThisPtr && fnArg.ThisPtr->GetObjectType() == Object_TextField)
    {
        GFxEditTextCharacter* thisVar = static_cast<GFxEditTextCharacter*>(fnArg.ThisPtr);
        if (fnArg.NArgs >= 1)
        {
            if (fnArg.Arg(0).IsNull())
            {

                thisVar->ClearIdImageDescAssoc();
                thisVar->pDocument->ClearImageSubstitutor();
                thisVar->pDocument->SetCompleteReformatReq();
            }
            else
            {
                GASObject* objVar = fnArg.Arg(0).ToObject();
                if (objVar)
                {

                    if (objVar->GetObjectType() == Object_Array)
                    {
                        GASArrayObject* arrVar = static_cast<GASArrayObject*>(objVar);
                        for (int iVar = 0, nVar = arrVar->GetSize(); iVar < nVar; ++iVar)
                        {
                            GASValue* veVar = arrVar->GetElementPtr(iVar);
                            thisVar->ProceedImageSubstitution(fnArg, iVar, veVar);
                        }
                    }
                    else
                    {
                        const GASValue& vePtrVar = fnArg.Arg(0);
                        thisVar->ProceedImageSubstitution(fnArg, 0, &vePtrVar);
                    }
                }
                else
                {
                    thisVar->LogScriptWarning("%s.setImageSubstitutions() failed: parameter should be either 'null', object or array\n",
                    thisVar->GetName().ToCStr());
                }
            }
        }
    }
}

void GFxEditTextCharacter::UpdateImageSubstitution(const GASFnCall& fnArg)
{
    fnArg.Result->SetBool(false);
    if (fnArg.ThisPtr && fnArg.ThisPtr->GetObjectType() == Object_TextField)
    {
        GFxEditTextCharacter* thisVar = static_cast<GFxEditTextCharacter*>(fnArg.ThisPtr);
        if (fnArg.NArgs >= 1)
        {
            GASString idStrVar = fnArg.Arg(0).ToString(fnArg.Env);
            if (thisVar->pImageDescAssoc)
            {
                GPtr<GFxTextImageDesc>* pimgDescVar = thisVar->pImageDescAssoc->get(idStrVar.ToCStr());
                if (pimgDescVar)
                {
                    GFxTextImageDesc* imageDescVar = pimgDescVar->GetPtr();
                    GASSERT(imageDescVar);
                    if (fnArg.NArgs >= 2)
                    {
                        if (fnArg.Arg(1).IsNull() || fnArg.Arg(1).IsUndefined())
                        {

                            GFxTextDocView::ImageSubstitutor* imgSubstVar = thisVar->pDocument->CreateImageSubstitutor();
                            if (imgSubstVar)
                            {
                                imgSubstVar->RemoveImageDesc(imageDescVar);
                                thisVar->pDocument->SetCompleteReformatReq();
                                thisVar->RemoveIdImageDescAssoc(idStrVar.ToCStr());
                                thisVar->SetDirtyFlag();
                            }
                        }
                        else
                        {
                            GASObject* iobjVar = fnArg.Arg(1).ToObject();
                            if (iobjVar && iobjVar->GetObjectType() == Object_BitmapData)
                            {
                                GASBitmapData* bmpDataVar = static_cast<GASBitmapData*>(iobjVar);
                                GFxImageResource* imgResVar = bmpDataVar->GetImage();
                                GPtr<GFxShapeWithStyles> imgShapeVar = *new GFxShapeWithStyles(0x1FE2);
                                imgShapeVar->SetToImage(imgResVar, true);

                                imageDescVar->pImageShape = imgShapeVar;
                                thisVar->SetDirtyFlag();
                            }
                        }
                    }
                }
            }
        }
    }
}

void GFxEditTextCharacter::ProcessImageTags(GFxStyledText::HTMLImageTagInfoArray& imageInfoArrayArg)
{
    GASEnvironment* envVar = GetASEnvironment();

    UPInt nVar = imageInfoArrayArg.size();

    if (nVar > 0)
    SetDirtyFlag();

    for (UPInt iVar = 0; iVar < nVar; ++iVar)
    {
        GFxStyledText::HTMLImageTagInfo& imgTagInfoVar = imageInfoArrayArg[iVar];
        GASSERT(imgTagInfoVar.pTextImageDesc);

        GFxResourceBindData resBindDataVar;
        GPtr<GFxMovieDefImpl> mdVar = envVar->GetTarget()->GetResourceMovieDef();
        if (mdVar)
        {
            if (!mdVar->GetExportedResource(&resBindDataVar, imgTagInfoVar.Url))
            {
                envVar->LogScriptWarning("ProcessImageTags: can't find a resource for export name '%s'\n", imgTagInfoVar.Url.ToCStr());
                continue;
            }
            GASSERT(resBindDataVar.pResource.GetPtr() != 0);

            if (resBindDataVar.pResource->GetResourceType() == GFxResource::RT_Image)
            {

                GPtr<GASBitmapData> bmpDataVar = *GASBitmapData::LoadBitmap(envVar, imgTagInfoVar.Url);
                if (!bmpDataVar)
                {
                    envVar->LogScriptWarning("ProcessImageTags: can't load the image '%s'\n", imgTagInfoVar.Url.ToCStr());
                    continue;
                }
                GFxImageResource* imgResVar = bmpDataVar->GetImage();
                GASSERT(imgResVar);
                GPtr<GFxShapeWithStyles> imgShapeVar = *new GFxShapeWithStyles(0x1FE2);
                GASSERT(imgShapeVar);
                imgShapeVar->SetToImage(imgResVar, true);
                imgTagInfoVar.pTextImageDesc->pImageShape = imgShapeVar;

                Float origWidthVar = 0, origHeightVar = 0;
                Float screenWidthVar = 0, screenHeightVar = 0;
                screenWidthVar = origWidthVar = (Float)PixelsToTwips(imgResVar->GetWidth());
                screenHeightVar = origHeightVar = (Float)PixelsToTwips(imgResVar->GetHeight());
                if (imgTagInfoVar.Width)
                screenWidthVar = Float(imgTagInfoVar.Width);
                if (imgTagInfoVar.Height)
                screenHeightVar = Float(imgTagInfoVar.Height);

                Float baseLineYVar = origHeightVar - PixelsToTwips(1.0f);
                baseLineYVar += imgTagInfoVar.VSpace;
                imgTagInfoVar.pTextImageDesc->ScreenWidth = (UInt)screenWidthVar;
                imgTagInfoVar.pTextImageDesc->ScreenHeight = (UInt)screenHeightVar;
                imgTagInfoVar.pTextImageDesc->Matrix.AppendTranslation(0, -baseLineYVar);
                imgTagInfoVar.pTextImageDesc->Matrix.AppendScaling(screenWidthVar/origWidthVar, screenHeightVar/origHeightVar);

                pDocument->SetCompleteReformatReq();
            }
            if (resBindDataVar.pResource->GetResourceType() == GFxResource::RT_SpriteDef)
            {

            }
        }
    }
}

void GFxEditTextCharacter::CopyToClipboard(const GASFnCall& fnArg)
{
    if (fnArg.ThisPtr && fnArg.ThisPtr->GetObjectType() == Object_TextField)
    {
        GFxEditTextCharacter* thisVar = static_cast<GFxEditTextCharacter*>(fnArg.ThisPtr);
        if (thisVar->pDocument->HasEditorKit())
        {
            GFxTextEditorKit* edKitVar = thisVar->pDocument->GetEditorKit();
            bool richClipboardVar = edKitVar->DoesUseRichClipboard();
            UInt startIndexVar = (UInt)edKitVar->GetBeginSelection();
            UInt endIndexVar = (UInt)edKitVar->GetEndSelection();
            if (fnArg.NArgs >= 1)
            richClipboardVar = fnArg.Arg(0).ToBool(fnArg.Env);
            if (fnArg.NArgs >= 2)
            startIndexVar = (UInt)fnArg.Arg(1).ToNumber(fnArg.Env);
            if (fnArg.NArgs >= 3)
            endIndexVar = (UInt)fnArg.Arg(2).ToNumber(fnArg.Env);
            edKitVar->CopyToClipboard(startIndexVar, endIndexVar, richClipboardVar);
        }
    }
}

void GFxEditTextCharacter::CutToClipboard(const GASFnCall& fnArg)
{
    if (fnArg.ThisPtr && fnArg.ThisPtr->GetObjectType() == Object_TextField)
    {
        GFxEditTextCharacter* thisVar = static_cast<GFxEditTextCharacter*>(fnArg.ThisPtr);
        if (thisVar->pDocument->HasEditorKit())
        {
            GFxTextEditorKit* edKitVar = thisVar->pDocument->GetEditorKit();
            bool richClipboardVar = edKitVar->DoesUseRichClipboard();
            UInt startIndexVar = (UInt)edKitVar->GetBeginSelection();
            UInt endIndexVar = (UInt)edKitVar->GetEndSelection();
            if (fnArg.NArgs >= 1)
            richClipboardVar = fnArg.Arg(0).ToBool(fnArg.Env);
            if (fnArg.NArgs >= 2)
            startIndexVar = (UInt)fnArg.Arg(1).ToNumber(fnArg.Env);
            if (fnArg.NArgs >= 3)
            endIndexVar = (UInt)fnArg.Arg(2).ToNumber(fnArg.Env);
            edKitVar->CutToClipboard(startIndexVar, endIndexVar, richClipboardVar);
            thisVar->SetDirtyFlag();
        }
    }
}

void GFxEditTextCharacter::PasteFromClipboard(const GASFnCall& fnArg)
{
    if (fnArg.ThisPtr && fnArg.ThisPtr->GetObjectType() == Object_TextField)
    {
        GFxEditTextCharacter* thisVar = static_cast<GFxEditTextCharacter*>(fnArg.ThisPtr);
        if (thisVar->pDocument->HasEditorKit())
        {
            GFxTextEditorKit* edKitVar = thisVar->pDocument->GetEditorKit();
            bool richClipboardVar = edKitVar->DoesUseRichClipboard();
            UInt startIndexVar = (UInt)edKitVar->GetBeginSelection();
            UInt endIndexVar = (UInt)edKitVar->GetEndSelection();
            if (fnArg.NArgs >= 1)
            richClipboardVar = fnArg.Arg(0).ToBool(fnArg.Env);
            if (fnArg.NArgs >= 2)
            startIndexVar = (UInt)fnArg.Arg(1).ToNumber(fnArg.Env);
            if (fnArg.NArgs >= 3)
            endIndexVar = (UInt)fnArg.Arg(2).ToNumber(fnArg.Env);
            edKitVar->PasteFromClipboard(startIndexVar, endIndexVar, richClipboardVar);
            thisVar->SetDirtyFlag();
        }
    }
}

void GFxEditTextCharacter::ReplaceText(const wchar_t* textArg, UPInt beginPosArg, UPInt endPosArg, UPInt textLenArg)
{
    if (pDocument->HasEditorKit())
    {
        textLenArg = pDocument->ReplaceText(textArg, beginPosArg, endPosArg, textLenArg);
        pDocument->GetEditorKit()->SetCursorPos(beginPosArg + textLenArg, false);
        NotifyChanged();
    }
}

GRectF GFxEditTextCharacter::GetCursorBounds(UPInt cursorPosArg, Float* hscrollArg, Float* vscrollArg)
{
    if (pDocument->HasEditorKit())
    {
        GFxTextEditorKit* editorVar = pDocument->GetEditorKit();

        GRectF newCursorRectVar;
        if (editorVar->CalcAbsCursorRectOnScreen(cursorPosArg, &newCursorRectVar, NULL, NULL))
        {
            if (hscrollArg)
            *hscrollArg = Float(pDocument->GetHScrollOffset());
            if (vscrollArg)
            *vscrollArg = Float(pDocument->GetVScrollOffset());
            return newCursorRectVar;
        }
    }
    if (hscrollArg)
    *hscrollArg = 0;
    if (vscrollArg)
    *vscrollArg = 0;
    return GRectF();
}

#ifndef GFC_NO_IME_SUPPORT
void GFxEditTextCharacter::CreateCompositionString()
{
    if (pDocument->HasEditorKit())
    {
        GPtr<GFxTextCompositionString> csVar = pDocument->GetEditorKit()->CreateCompositionString();

        if (ASTextFieldObj)
        {
            GFxTextIMEStyle* csStylesVar = ASTextFieldObj->GetIMECompositionStringStyles();
            if (csStylesVar)
            csVar->UseStyles(*csStylesVar);
        }
        csVar->SetText(L"");
        csVar->SetPosition(pDocument->GetEditorKit()->GetCursorPos());
        SetDirtyFlag();
    }
}

void GFxEditTextCharacter::ClearCompositionString()
{
    if (pDocument->HasEditorKit())
    {
        GPtr<GFxTextCompositionString> csVar = pDocument->GetEditorKit()->GetCompositionString();
        csVar->SetText(L"");

        SetDirtyFlag();
    }
}

void GFxEditTextCharacter::ReleaseCompositionString()
{
    if (pDocument->HasEditorKit())
    {
        pDocument->GetEditorKit()->ReleaseCompositionString();
        SetDirtyFlag();
    }
}

void GFxEditTextCharacter::CommitCompositionString(const wchar_t* strArg, UPInt lenArg)
{
    if (pDocument->HasEditorKit())
    {
        GPtr<GFxTextCompositionString> csVar = pDocument->GetEditorKit()->GetCompositionString();
        if (!strArg)
        {
            strArg = csVar->GetText();
            lenArg = csVar->GetLength();
        }
        else if (lenArg == GFC_MAX_UPINT)
        {
            lenArg = gfc_wcslen(strArg);
        }

        if (pDocument->HasMaxLength() && pDocument->GetLength() + lenArg > pDocument->GetMaxLength())
        lenArg = pDocument->GetMaxLength() - pDocument->GetLength();
        pDocument->GetStyledText()->InsertString(strArg, csVar->GetPosition(), lenArg,
        csVar->GetDefaultTextFormat(), pDocument->GetDefaultParagraphFormat());
        csVar->SetText(L"");
        UPInt newCursorPosVar = csVar->GetPosition() + lenArg;
        csVar->SetPosition(newCursorPosVar);
        pDocument->GetEditorKit()->SetCursorPos(newCursorPosVar, false);
        NotifyChanged();
    }
}

void GFxEditTextCharacter::SetCompositionStringText(const wchar_t* strArg, UPInt lenArg)
{
    if (pDocument->HasEditorKit())
    {
        GPtr<GFxTextCompositionString> csVar = pDocument->GetEditorKit()->GetCompositionString();
        if (csVar)
        {
            csVar->SetText(strArg, lenArg);
            SetDirtyFlag();
        }
    }
}

void GFxEditTextCharacter::SetCompositionStringPosition(UPInt osArg)
{
    if (pDocument->HasEditorKit())
    {
        GPtr<GFxTextCompositionString> csVar = pDocument->GetEditorKit()->GetCompositionString();
        if (csVar)
        {
            csVar->SetPosition(osArg);
            SetDirtyFlag();
        }
    }
}

UPInt GFxEditTextCharacter::GetCompositionStringPosition() const
{
    if (pDocument->HasEditorKit())
    {
        GPtr<GFxTextCompositionString> csVar = pDocument->GetEditorKit()->GetCompositionString();
        if (csVar)
        {
            return csVar->GetPosition();
        }
    }
    return GFC_MAX_UPINT;
}

UPInt GFxEditTextCharacter::GetCompositionStringLength() const
{
    if (pDocument->HasEditorKit())
    {
        GPtr<GFxTextCompositionString> csVar = pDocument->GetEditorKit()->GetCompositionString();
        if (csVar)
        {
            return csVar->GetLength();
        }
    }
    return 0;
}

void GFxEditTextCharacter::SetCursorInCompositionString(UPInt osArg)
{
    if (pDocument->HasEditorKit())
    {
        GPtr<GFxTextCompositionString> csVar = pDocument->GetEditorKit()->GetCompositionString();
        if (csVar)
        {
            csVar->SetCursorPosition(osArg);
            SetDirtyFlag();
        }
    }
}

void GFxEditTextCharacter::SetCompositionStringHighlighting(bool vArg)
{
    if (pDocument->HasEditorKit())
    {
        GPtr<GFxTextCompositionString> csVar = pDocument->GetEditorKit()->GetCompositionString();
        if (csVar)
        {
            csVar->SetNoHighlighting(!vArg);
            SetDirtyFlag();
        }
    }
}

void GFxEditTextCharacter::HighlightCompositionString(GFxTextIMEStyle::Category hcategoryArg)
{
    if (pDocument->HasEditorKit())
    {
        GPtr<GFxTextCompositionString> csVar = pDocument->GetEditorKit()->GetCompositionString();
        if (csVar)
        {
            csVar->SetStyle(hcategoryArg);
            SetDirtyFlag();
        }
    }
}

void GFxEditTextCharacter::HighlightCompositionStringText(UPInt osInCompStrArg, UPInt lenArg, GFxTextIMEStyle::Category hcategoryArg)
{
    if (pDocument->HasEditorKit())
    {
        GPtr<GFxTextCompositionString> csVar = pDocument->GetEditorKit()->GetCompositionString();
        if (csVar)
        {
            csVar->HighlightText(osInCompStrArg, lenArg, hcategoryArg);
            SetDirtyFlag();
        }
    }
}
#endif

UInt32 GFxEditTextCharacter::GetSelectedTextColor() const
{
    if (pDocument->HasEditorKit())
    {
        return pDocument->GetEditorKit()->GetActiveSelectionTextColor();
    }
    return GFX_ACTIVE_SEL_TEXTCOLOR;
}

UInt32 GFxEditTextCharacter::GetSelectedBackgroundColor() const
{
    if (pDocument->HasEditorKit())
    {
        return pDocument->GetEditorKit()->GetActiveSelectionBackgroundColor();
    }
    return GFX_ACTIVE_SEL_BKCOLOR;
}

GASTextFieldObject::GASTextFieldObject(GASStringContext *scArg) : GASObject()
{
    pIMECompositionStringStyles = NULL;
    GUNUSED(scArg);
}

GASTextFieldObject::GASTextFieldObject(GASGlobalContext* gCtxtArg, GFxASCharacter* textfieldArg) :
pTextField(textfieldArg)
{
    GASStringContext* scVar = textfieldArg->GetASEnvironment()->GetSC();
    Set__proto__(scVar, gCtxtArg->GetPrototype(GASBuiltin_TextField));
    pIMECompositionStringStyles = NULL;
}

GASTextFieldObject::~GASTextFieldObject()
{
    delete pIMECompositionStringStyles;
}

GFxTextIMEStyle* GASTextFieldObject::GetIMECompositionStringStyles()
{
    if (pIMECompositionStringStyles)
    return pIMECompositionStringStyles;
    GASObject* protoVar = Get__proto__();
    if (protoVar && protoVar->GetObjectType() == GASObject::Object_TextFieldASObject)
    {
        GASTextFieldObject* textprotoVar = static_cast<GASTextFieldObject*>(protoVar);
        return textprotoVar->GetIMECompositionStringStyles();
    }
    return NULL;
}

void GASTextFieldObject::SetIMECompositionStringStyles(const GFxTextIMEStyle& imeStylesArg)
{
    if (!pIMECompositionStringStyles)
    pIMECompositionStringStyles = new GFxTextIMEStyle(imeStylesArg);
    else
    *pIMECompositionStringStyles = imeStylesArg;
}

static const GASNameFunction GAS_TextFieldFunctionTable[] =
{
    { "getDepth", &GFxASCharacter::CharacterGetDepth },
    { "getTextFormat", &GFxEditTextCharacter::GetTextFormat },
    { "getNewTextFormat", &GFxEditTextCharacter::GetNewTextFormat },
    { "setTextFormat", &GFxEditTextCharacter::SetTextFormat },
    { "setNewTextFormat", &GFxEditTextCharacter::SetNewTextFormat },
    { "replaceSel", &GFxEditTextCharacter::ReplaceSel },
    { "replaceText", &GFxEditTextCharacter::ReplaceText },
    { "removeTextField", &GFxEditTextCharacter::RemoveTextField },

    { 0, 0 }
};

static const GASNameFunction GAS_TextFieldExtFunctionTable[] =
{
    { "appendText", &GFxEditTextCharacter::AppendText },
    { "appendHtml", &GFxEditTextCharacter::AppendHtml },
    { "copyToClipboard", &GFxEditTextCharacter::CopyToClipboard },
    { "cutToClipboard", &GFxEditTextCharacter::CutToClipboard },
    { "getCharBoundaries", &GFxEditTextCharacter::GetCharBoundaries },
    { "getCharIndexAtPoint", &GFxEditTextCharacter::GetCharIndexAtPoint },
    { "getExactCharBoundaries", &GFxEditTextCharacter::GetExactCharBoundaries },
    { "getFirstCharInParagraph",&GFxEditTextCharacter::GetFirstCharInParagraph },
    { "getIMECompositionStringStyle", &GASTextFieldProto::GetIMECompositionStringStyle },
    { "getLineIndexAtPoint", &GFxEditTextCharacter::GetLineIndexAtPoint },
    { "getLineIndexOfChar", &GFxEditTextCharacter::GetLineIndexOfChar },
    { "getLineOffset", &GFxEditTextCharacter::GetLineOffset },
    { "getLineMetrics", &GFxEditTextCharacter::GetLineMetrics },
    { "getLineText", &GFxEditTextCharacter::GetLineText },
    { "getLineLength", &GFxEditTextCharacter::GetLineLength },
    { "pasteFromClipboard", &GFxEditTextCharacter::PasteFromClipboard },
    { "setIMECompositionStringStyle", &GASTextFieldProto::SetIMECompositionStringStyle },
    { "setImageSubstitutions", &GFxEditTextCharacter::SetImageSubstitutions },
    { "updateImageSubstitution",&GFxEditTextCharacter::UpdateImageSubstitution },

    { 0, 0 }
};

GASTextFieldProto::GASTextFieldProto(GASStringContext *scArg, GASObject* rototypeArg, const GASFunctionRef& constructorArg) :
GASPrototype<GASTextFieldObject>(scArg, rototypeArg, constructorArg)
{
    GASAsBroadcaster::InitializeProto(scArg, this);
    InitFunctionMembers(scArg, GAS_TextFieldFunctionTable, rototypeArg);
    SetConstMemberRaw(scArg, "scroll", GASValue::UNSET, GASPropFlags::PropFlag_DontDelete);
    SetConstMemberRaw(scArg, "hscroll", GASValue::UNSET, GASPropFlags::PropFlag_DontDelete);
    SetConstMemberRaw(scArg, "maxscroll", GASValue::UNSET, GASPropFlags::PropFlag_DontDelete);
    SetConstMemberRaw(scArg, "maxhscroll", GASValue::UNSET, GASPropFlags::PropFlag_DontDelete);

    SetConstMemberRaw(scArg, "background", GASValue::UNSET, GASPropFlags::PropFlag_DontDelete);
    SetConstMemberRaw(scArg, "backgroundColor", GASValue::UNSET, GASPropFlags::PropFlag_DontDelete);
    SetConstMemberRaw(scArg, "border", GASValue::UNSET, GASPropFlags::PropFlag_DontDelete);
    SetConstMemberRaw(scArg, "borderColor", GASValue::UNSET, GASPropFlags::PropFlag_DontDelete);
    SetConstMemberRaw(scArg, "bottomScroll", GASValue::UNSET, GASPropFlags::PropFlag_DontDelete);
    SetConstMemberRaw(scArg, "mouseWheelEnabled", GASValue::UNSET, GASPropFlags::PropFlag_DontDelete);

    InitFunctionMembers(scArg, GAS_TextFieldExtFunctionTable, NULL);

#ifndef GFC_NO_IME_SUPPORT

    SetIMECompositionStringStyles(GFxTextCompositionString::GetDefaultStyles());
#endif
}

void GASTextFieldProto::GlobalCtor(const GASFnCall& fnArg)
{
    fnArg.Result->SetAsObject(GPtr<GASObject>(*new GASTextFieldObject()));
}

void GSTDCALL GFx_CSMTextSettings(GFxLoadProcess* pArg, const GFxTagInfo& tagInfoArg)
{
    GUNUSED(tagInfoArg);
    GASSERT(tagInfoArg.TagType == GFxTag_CSMTextSettings);

    UInt16 characterIdVar = pArg->ReadU16();

    GFxStream* inVar = pArg->GetStream();

    UInt flagTypeVar = inVar->ReadUInt(2);
    UInt gridFitVar = inVar->ReadUInt(3);
    Float thicknessVar = inVar->ReadFloat();
    Float sharpnessVar = inVar->ReadFloat();

    if (inVar->IsVerboseParse())
    {
        static const char* const gridfittypes[] = { "None", "Pixel", "LCD" };
        pArg->LogParse("CSMTextSettings, id = %d\n", characterIdVar);
        pArg->LogParse("  FlagType = %s, GridFit = %s\n",
        (flagTypeVar == 0) ? "System" : "Internal", gridfittypes[gridFitVar] );
        pArg->LogParse("  Thinkness = %f, Sharpnesss = %f\n",
        (float)thicknessVar, (float)sharpnessVar);
    }

    GFxResourceHandle handleVar;
    if (pArg->GetResourceHandle(&handleVar, GFxResourceId(characterIdVar)))
    {
        GFxResource* rptrVar = handleVar.GetResourcePtr();
        if (rptrVar)
        {
            if (rptrVar->GetResourceType() == GFxResource::RT_EditTextDef)
            {
                GFxEditTextCharacterDef* chVar = static_cast<GFxEditTextCharacterDef*>(rptrVar);
                chVar->SetAAForReadability();
            }
            else if (rptrVar->GetResourceType() == GFxResource::RT_TextDef)
            {
                GFxStaticTextCharacterDef* chVar = static_cast<GFxStaticTextCharacterDef*>(rptrVar);
                chVar->SetAAForReadability();
            }
        }
    }
}

GFxTextHighlightInfo GASTextFieldProto::ParseStyle
(const GASFnCall& fnArg, UInt aramIndexArg, const GFxTextHighlightInfo& initialHInfoArg)
{
    GFxTextHighlightInfo hinfoVar = initialHInfoArg;
    if (fnArg.NArgs >= 1)
    {
        GPtr<GASObject> objVar = fnArg.Arg(aramIndexArg).ToObject();
        if (objVar)
        {
            GASValue valVar;
            if (objVar->GetMember(fnArg.Env, fnArg.Env->CreateConstString("textColor"), &valVar))
            {
                if (valVar.ToString(fnArg.Env) == "none")
                hinfoVar.ClearTextColor();
                else
                {
                    GASNumber nVar = valVar.ToNumber(fnArg.Env);
                    if (!GASNumberUtil::IsNaNOrInfinity(nVar))
                    hinfoVar.SetTextColor(((UInt32)nVar) | 0xFF000000u);
                }
            }
            if (objVar->GetMember(fnArg.Env, fnArg.Env->CreateConstString("backgroundColor"), &valVar))
            {
                if (valVar.ToString(fnArg.Env) == "none")
                hinfoVar.ClearBackgroundColor();
                else
                {
                    GASNumber nVar = valVar.ToNumber(fnArg.Env);
                    if (!GASNumberUtil::IsNaNOrInfinity(nVar))
                    hinfoVar.SetBackgroundColor(((UInt32)nVar) | 0xFF000000u);
                }
            }
            if (objVar->GetMember(fnArg.Env, fnArg.Env->CreateConstString("underlineColor"), &valVar))
            {
                if (valVar.ToString(fnArg.Env) == "none")
                hinfoVar.ClearUnderlineColor();
                else
                {
                    GASNumber nVar = valVar.ToNumber(fnArg.Env);
                    if (!GASNumberUtil::IsNaNOrInfinity(nVar))
                    hinfoVar.SetUnderlineColor(((UInt32)nVar) | 0xFF000000u);
                }
            }
            if (objVar->GetMember(fnArg.Env, fnArg.Env->CreateConstString("underlineStyle"), &valVar))
            {
                GASString strVar = valVar.ToString(fnArg.Env);
                if (strVar == "dotted")
                hinfoVar.SetDottedUnderline();
                else if (strVar == "single")
                hinfoVar.SetSingleUnderline();
                else if (strVar == "thick")
                hinfoVar.SetThickUnderline();
                else if (strVar == "ditheredSingle")
                hinfoVar.SetDitheredSingleUnderline();
                else if (strVar == "ditheredThick")
                hinfoVar.SetDitheredThickUnderline();
                else
                hinfoVar.ClearUnderlineStyle();
            }
        }
    }
    return hinfoVar;
}

void GASTextFieldProto::MakeStyle(const GASFnCall& fnArg, const GFxTextHighlightInfo& hinfoArg)
{
    GPtr<GASObject> objVar = *new GASObject(fnArg.Env);
    if (hinfoArg.HasUnderlineStyle())
    {
        const char* styleVar;
        switch(hinfoArg.GetUnderlineStyle())
        {
            case GFxTextHighlightInfo::Underline_Single: styleVar = "single"; break;
            case GFxTextHighlightInfo::Underline_Thick: styleVar = "thick"; break;
            case GFxTextHighlightInfo::Underline_Dotted: styleVar = "dotted"; break;
            case GFxTextHighlightInfo::Underline_DitheredSingle: styleVar = "ditheredSingle"; break;
            case GFxTextHighlightInfo::Underline_DitheredThick: styleVar = "ditheredThick"; break;
            default: styleVar = NULL;
        }
        if (styleVar)
        objVar->SetConstMemberRaw(fnArg.Env->GetSC(), "underlineStyle", GASValue(fnArg.Env->CreateConstString(styleVar)));
    }
    if (hinfoArg.HasUnderlineColor())
    {
        GASNumber cVar = (GASNumber)(hinfoArg.GetUnderlineColor().ToColor32() & 0xFFFFFFu);
        objVar->SetConstMemberRaw(fnArg.Env->GetSC(), "underlineColor", GASValue(cVar));
    }
    if (hinfoArg.HasBackgroundColor())
    {
        GASNumber cVar = (GASNumber)(hinfoArg.GetBackgroundColor().ToColor32() & 0xFFFFFFu);
        objVar->SetConstMemberRaw(fnArg.Env->GetSC(), "backgroundColor", GASValue(cVar));
    }
    if (hinfoArg.HasTextColor())
    {
        GASNumber cVar = (GASNumber)(hinfoArg.GetTextColor().ToColor32() & 0xFFFFFFu);
        objVar->SetConstMemberRaw(fnArg.Env->GetSC(), "textColor", GASValue(cVar));
    }
    fnArg.Result->SetAsObject(objVar);
}

static GFxTextIMEStyle::Category GFx_StringToIMEStyleCategory(const GASString& categoryStrArg)
{
    GFxTextIMEStyle::Category catVar = GFxTextIMEStyle::SC_MaxNum;
    if (categoryStrArg == "compositionSegment")
    catVar = GFxTextIMEStyle::SC_CompositionSegment;
    else if (categoryStrArg == "clauseSegment")
    catVar = GFxTextIMEStyle::SC_ClauseSegment;
    else if (categoryStrArg == "convertedSegment")
    catVar = GFxTextIMEStyle::SC_ConvertedSegment;
    else if (categoryStrArg == "phraseLengthAdj")
    catVar = GFxTextIMEStyle::SC_PhraseLengthAdj;
    else if (categoryStrArg == "lowConfSegment")
    catVar = GFxTextIMEStyle::SC_LowConfSegment;
    return catVar;
}

void GASTextFieldProto::SetIMECompositionStringStyle(const GASFnCall& fnArg)
{
    if (fnArg.ThisPtr)
    {
        GPtr<GASTextFieldObject> asTextObjVar;
        if (fnArg.ThisPtr->GetObjectType() == Object_TextField)
        {
            GFxEditTextCharacter* thisVar = static_cast<GFxEditTextCharacter*>(fnArg.ThisPtr);
            asTextObjVar = thisVar->ASTextFieldObj;
        }
        else if (fnArg.ThisPtr->GetObjectType() == Object_TextFieldASObject)
        {
            asTextObjVar = static_cast<GASTextFieldObject*>(fnArg.ThisPtr);
        }
        if (asTextObjVar)
        {
            if (fnArg.NArgs >= 1)
            {
                GASString categoryStrVar(fnArg.Arg(0).ToString(fnArg.Env));
                GFxTextIMEStyle::Category catVar = GFx_StringToIMEStyleCategory(categoryStrVar);
                if (catVar >= GFxTextIMEStyle::SC_MaxNum)
                return;

                GFxTextIMEStyle* imeStylesVar = asTextObjVar->GetIMECompositionStringStyles();
                GFxTextIMEStyle imeStylesPtrVar;
                if (imeStylesVar)
                imeStylesPtrVar = *imeStylesVar;
                imeStylesPtrVar.SetElement(catVar, ParseStyle(fnArg, 1, imeStylesPtrVar.GetElement(catVar)));
                asTextObjVar->SetIMECompositionStringStyles(imeStylesPtrVar);
            }
        }
    }
}

void GASTextFieldProto::GetIMECompositionStringStyle(const GASFnCall& fnArg)
{
    fnArg.Result->SetUndefined();
    if (fnArg.ThisPtr)
    {
        GPtr<GASTextFieldObject> asTextObjVar;
        if (fnArg.ThisPtr->GetObjectType() == Object_TextField)
        {
            GFxEditTextCharacter* thisVar = static_cast<GFxEditTextCharacter*>(fnArg.ThisPtr);
            asTextObjVar = thisVar->ASTextFieldObj;
        }
        else if (fnArg.ThisPtr->GetObjectType() == Object_TextFieldASObject)
        {
            asTextObjVar = static_cast<GASTextFieldObject*>(fnArg.ThisPtr);
        }
        if (asTextObjVar)
        {
            GFxTextIMEStyle* imeStylesVar = asTextObjVar->GetIMECompositionStringStyles();
            if (imeStylesVar)
            {
                GASString categoryStrVar(fnArg.Arg(0).ToString(fnArg.Env));
                GFxTextIMEStyle::Category catVar = GFx_StringToIMEStyleCategory(categoryStrVar);
                if (catVar >= GFxTextIMEStyle::SC_MaxNum)
                return;
                const GFxTextHighlightInfo& hinfoVar = imeStylesVar->GetElement(catVar);
                MakeStyle(fnArg, hinfoVar);
            }
        }
    }
}

GFxTextClipboard::GFxTextClipboard() :
GFxState(State_TextClipboard), pStyledText(NULL)
{
}

GFxTextClipboard::~GFxTextClipboard()
{
    ReleaseStyledText();
}

void GFxTextClipboard::ReleaseStyledText()
{
    if (pStyledText)
    {
        pStyledText->Release();
        pStyledText = NULL;
    }
}

void GFxTextClipboard::SetPlainText(const wchar_t* textArg, UPInt lenArg)
{
    PlainText.SetString(textArg, lenArg);
    OnTextStore(PlainText.ToWStr(), PlainText.GetLength());
}

void GFxTextClipboard::SetText(const GFxString& strArg)
{
    ReleaseStyledText();
    UPInt lenVar = strArg.GetLength();
    PlainText.Resize(lenVar + 1);
    GUTF8Util::DecodeString(PlainText.GetBuffer(), strArg.ToCStr(), (SPInt)lenVar);
    OnTextStore(PlainText.ToWStr(), PlainText.GetLength());
}

void GFxTextClipboard::SetText(const wchar_t* textArg, UPInt lenArg)
{
    ReleaseStyledText();
    SetPlainText(textArg, lenArg);
}

const GFxWStringBuffer& GFxTextClipboard::GetText() const
{
    return PlainText;
}

void GFxTextClipboard::SetStyledText(class GFxStyledText* styledTextArg)
{
    if (pStyledText)
    pStyledText->Release();
    pStyledText = styledTextArg;
    if (pStyledText)
    pStyledText->AddRef();
}

void GFxTextClipboard::SetTextAndStyledText(const wchar_t* textArg, UPInt lenArg, class GFxStyledText* styledTextArg)
{
    SetText(textArg, lenArg);
    SetStyledText(styledTextArg);
}

class GFxStyledText* GFxTextClipboard::GetStyledText() const
{
    return pStyledText;
}

GFxTextKeyMap::GFxTextKeyMap() : GFxState(State_TextKeyMap)
{

}

namespace
{
    struct KeyMapEntryComparator
    {
        int Compare(const GFxTextKeyMap::KeyMapEntry& p1Arg, const GFxTextKeyMap::KeyMapEntry& p2Arg) const
        {
            return (int)p1Arg.KeyCode - (int)p2Arg.KeyCode;
        }
    };

    struct KeyCodeComparator
    {
        int Compare(const GFxTextKeyMap::KeyMapEntry& p1Arg, UInt keyCodeArg) const
        {
            return (int)p1Arg.KeyCode - (int)keyCodeArg;
        }
    };
}

void GFxTextKeyMap::AddKeyEntry(const KeyMapEntry& keyMapEntryArg)
{
    UPInt iVar = GTL::find_lower_bound(Map, keyMapEntryArg, KeyMapEntryComparator());
    Map.insert(iVar, keyMapEntryArg);
}

const GFxTextKeyMap::KeyMapEntry* GFxTextKeyMap::FindFirstEntry(UInt keyCodeArg) const
{
    UPInt iVar = GTL::find_lower_bound(Map, keyCodeArg, KeyCodeComparator());
    if (iVar < Map.size() && Map[iVar].KeyCode == keyCodeArg)
    return &Map[iVar];
    return NULL;
}

const GFxTextKeyMap::KeyMapEntry* GFxTextKeyMap::FindNextEntry(const KeyMapEntry* curArg) const
{
    UPInt curIdxVar = curArg - &Map[0];
    if (curIdxVar + 1 < Map.size() && Map[curIdxVar + 1].KeyCode == curArg->KeyCode)
    {
        return &Map[curIdxVar + 1];
    }
    return NULL;
}

const GFxTextKeyMap::KeyMapEntry* GFxTextKeyMap::Find(UInt keyCodeArg, const GFxSpecialKeysState& specKeysArg, KeyState stateArg) const
{
    const KeyMapEntry* pVar = FindFirstEntry(keyCodeArg);
    while(pVar)
    {
        if (pVar->State == stateArg && (pVar->SpecKeysPressed & specKeysArg.States) == pVar->SpecKeysPressed)
        return pVar;
        pVar = FindNextEntry(pVar);
    }
    return NULL;
}

GFxTextKeyMap* GFxTextKeyMap::InitWindowsKeyMap()
{
    AddKeyEntry(GFxTextKeyMap::KeyMapEntry(KeyAct_EnterSelectionMode, GFxKey::Shift));
    AddKeyEntry(GFxTextKeyMap::KeyMapEntry(KeyAct_LeaveSelectionMode, GFxKey::Shift, 0, State_Up));

    AddKeyEntry(GFxTextKeyMap::KeyMapEntry(KeyAct_Up, GFxKey::Up));
    AddKeyEntry(GFxTextKeyMap::KeyMapEntry(KeyAct_Down, GFxKey::Down));
    AddKeyEntry(GFxTextKeyMap::KeyMapEntry(KeyAct_Left, GFxKey::Left));
    AddKeyEntry(GFxTextKeyMap::KeyMapEntry(KeyAct_Right, GFxKey::Right));
    AddKeyEntry(GFxTextKeyMap::KeyMapEntry(KeyAct_PageUp, GFxKey::PageUp));
    AddKeyEntry(GFxTextKeyMap::KeyMapEntry(KeyAct_PageDown, GFxKey::PageDown));
    AddKeyEntry(GFxTextKeyMap::KeyMapEntry(KeyAct_LineHome, GFxKey::Home));
    AddKeyEntry(GFxTextKeyMap::KeyMapEntry(KeyAct_LineEnd, GFxKey::End));
    AddKeyEntry(GFxTextKeyMap::KeyMapEntry(KeyAct_PageHome, GFxKey::PageUp, GFxSpecialKeysState::Key_CtrlPressed));
    AddKeyEntry(GFxTextKeyMap::KeyMapEntry(KeyAct_PageEnd, GFxKey::PageDown, GFxSpecialKeysState::Key_CtrlPressed));
    AddKeyEntry(GFxTextKeyMap::KeyMapEntry(KeyAct_DocHome, GFxKey::Home, GFxSpecialKeysState::Key_CtrlPressed));
    AddKeyEntry(GFxTextKeyMap::KeyMapEntry(KeyAct_DocEnd, GFxKey::End, GFxSpecialKeysState::Key_CtrlPressed));
    AddKeyEntry(GFxTextKeyMap::KeyMapEntry(KeyAct_Backspace, GFxKey::Backspace));
    AddKeyEntry(GFxTextKeyMap::KeyMapEntry(KeyAct_Delete, GFxKey::Delete));
    AddKeyEntry(GFxTextKeyMap::KeyMapEntry(KeyAct_Return, GFxKey::Return));

    AddKeyEntry(GFxTextKeyMap::KeyMapEntry(KeyAct_Copy, GFxKey::C, GFxSpecialKeysState::Key_CtrlPressed));
    AddKeyEntry(GFxTextKeyMap::KeyMapEntry(KeyAct_Copy, GFxKey::Insert, GFxSpecialKeysState::Key_CtrlPressed));
    AddKeyEntry(GFxTextKeyMap::KeyMapEntry(KeyAct_Paste, GFxKey::V, GFxSpecialKeysState::Key_CtrlPressed));
    AddKeyEntry(GFxTextKeyMap::KeyMapEntry(KeyAct_Paste, GFxKey::Insert, GFxSpecialKeysState::Key_ShiftPressed));
    AddKeyEntry(GFxTextKeyMap::KeyMapEntry(KeyAct_Cut, GFxKey::X, GFxSpecialKeysState::Key_CtrlPressed));
    AddKeyEntry(GFxTextKeyMap::KeyMapEntry(KeyAct_Cut, GFxKey::Delete, GFxSpecialKeysState::Key_ShiftPressed));
    AddKeyEntry(GFxTextKeyMap::KeyMapEntry(KeyAct_SelectAll, GFxKey::A, GFxSpecialKeysState::Key_CtrlPressed));
    return this;
}

GFxTextKeyMap* GFxTextKeyMap::InitMacKeyMap()
{
    return InitWindowsKeyMap();
}


