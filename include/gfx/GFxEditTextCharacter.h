#ifndef INC_GFXEDITTEXTCHARACTER_H
#define INC_GFXEDITTEXTCHARACTER_H

#include "GFxCharacter.h"
#include "GFxText.h"
#include "Text/GFxTextDocView.h"
#include "GFxResourceHandle.h"
#include "GFxPlayerImpl.h"
#include "GASStyleSheetProto.h"

// GFxEditTextCharacter: RTTI bases GASTextField -> GFxASCharacter (exe COL
// 0x00B87840; GASTextField has no vftable of its own). Size 0xF4: operator new
// (push 0xF4) at 0x0092F870 before the constructor 0x0092A0B0. vftables: +0x00
// 0x00B49FCC (95 slots: the 73 of GFxASCharacter plus the 22 abstract slots of
// GASTextField), +0x10 0x00B49FBC (GFxLogBase), +0x6C 0x00B49F5C
// (GASObjectInterface); the constructor stores all three. Member offsets are
// those the constructor stores or its readers use; ranges no code identified
// stay pad_XXXX.
class GFxEditTextCharacter : public GASTextField
{
  public:
    // The nested listener at +0xD4: its constructor 0x00920870 calls the
    // GRefCountBase constructor 0x00418F90, stores vftable 0x00B49640 and
    // HandlersMask = 0x0E at +0x10; the object spans 0x18 bytes (+0xD4..+0xEC).
    class TextDocumentListener : public GFxTextDocView::DocumentListener
    {
      public:
        TextDocumentListener(); // 0x00920870

        void FUN_00927F90(GFxTextDocView &view); // 0x00927F90
        void UpdateLineFormatHandler();          // 0x0092AC10
        virtual bool View_OnLineFormat(GFxTextDocView &view,
                                       GFxTextDocView::LineFormatDesc &desc); // 0x009208F0 slot 1
        virtual GFxString GetCharacterPath();                                 // 0x00920A10 slot 9
        virtual void View_OnMaxScrollChanged(GFxTextDocView &view);           // 0x009281F0
        virtual void Editor_OnChanged(GFxTextEditorKit &editor);              // 0x00928200
        virtual void View_OnChanged(GFxTextDocView &view);                    // 0x009208D0
        virtual void View_OnHScroll(GFxTextDocView &view,
                                    UInt newScroll); // 0x009281E0
        virtual void View_OnVScroll(GFxTextDocView &view,
                                    UInt newScroll); // 0x009281E0 (folded)
    };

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
        Flags_OriginalIsHtml = 0x1000,    // set by SetTextValue when the stored text is HTML
        Flags_NeedUpdateGeomData = 0x2000 // set by UpdateAutosizeSettings, cleared by UpdateAndGetGeomData
    };

    GFxEditTextCharacterDef *pDef;                // +0x98 constructor argument; its +0x4C/+0x50/+0x54 are read in
                                                  // the constructor
    GPtr<GFxTextDocView> pDocument;               // +0x9C zeroed, then the document view (new
                                                  // 0x150, ctor 0x00998530) is stored
    GFxResourceBinding *pBinding;                 // +0xA0 address of a member (+0x1C of the
                                                  // binding movie def) stored by the ctor
    GFxEditTextCharacterDef::alignment Alignment; // +0xA4 from pDef+0x54
    GColor BackgroundColor;                       // +0xA8
    GColor BorderColor;                           // +0xAC
    GASString VariableName;                       // +0xB0 string-table entry (ctor 0x009803E0, refcount
                                                  // at +0xC incremented)
    GASValue VariableVal;                         // +0xB4..+0xC3 (16 bytes)
    UInt16 Flags;                                 // +0xC4 bit tests and or/and masks 0x01..0x2000
    UInt8 pad_00C6[2];
    GFxString unkC8; // +0xC8 4-byte GFxString (ctor 0x0090F280)
    // The style-sheet holder: SetMember 0x0092E340 allocates 0x30 bytes, zeroes
    // +0x04..+0x0C and stores the style sheet at +0x00 with AddRef/Release.
    struct CSSHolder : public GNewOverrideBase
    {
        // A link's span of text: 0x009287F0 stores the span's saved format and zeroes the two counts; the array's
        // resize (0x00925040) zeroes new elements and releases the format of removed ones.
        struct UrlZone
        {
            GPtr<GFxTextFormat> SavedFmt; // +0x00 of the range's data
            UInt32 SavedState0;
            UInt32 SavedState1;
            UrlZone() : SavedState0(0), SavedState1(0)
            {
            }
            // GRangeData<UrlZone>::IsDataEqual (0x00922D90) compares all three fields.
            bool operator==(const UrlZone &other) const
            {
                return SavedFmt == other.SavedFmt && SavedState0 == other.SavedState0 &&
                       SavedState1 == other.SavedState1;
            }
        };
        GPtr<GASStyleSheetObject> pASStyleSheet; // +0x00
        GRangeDataArray<UrlZone> UrlZones;       // +0x04..+0x0F zeroed on construction
        UInt8 pad_0010[0x20];
    };
    // Owning pointer: the holder at +0xCC (zeroed by the ctor), the owner flag at
    // +0xD0 (set true by the ctor).
    struct CSSHolderPtr
    {
        CSSHolder *pObject; // +0xCC
        bool Owner;         // +0xD0
        CSSHolderPtr() : pObject(NULL), Owner(true)
        {
        }
        // Inlined into ~GFxEditTextCharacter (0x0092E220); the holder is deleted
        // out of line.
        ~CSSHolderPtr()
        {
            if (pObject)
            {
                if (Owner)
                {
                    Owner = false;
                    Delete(pObject);
                }
                pObject = NULL;
            }
            Owner = false;
        }
        static void Delete(CSSHolder *p); // 0x00928AD0
        // Out of line at 0x0092E1E0 (SetMember 0x0092E340): the owner flag is
        // computed as owner && p (xor/test/setne), the shape of a Reset with
        // an owner argument.
        CSSHolderPtr &Reset(CSSHolder *p = NULL, bool owner = true)
        {
            if (pObject != p)
            {
                if (pObject && Owner)
                {
                    Owner = false;
                    Delete(pObject);
                }
                pObject = p;
            }
            Owner = owner && p;
            return *this;
        }
        CSSHolderPtr &operator=(CSSHolder *p)
        {
            return Reset(p);
        }
        CSSHolder *operator->() const
        {
            return pObject;
        }
        operator bool() const
        {
            return pObject != NULL;
        }
    } pCSS;
    bool HasStyleSheet() const
    {
        return pCSS && pCSS->pASStyleSheet;
    }
    TextDocumentListener TextDocListener;         // +0xD4..+0xE7 (0x14 bytes)
    struct ShadowParams : public GNewOverrideBase // read by Display 0x0092C080
    {
        ShadowParams(GASStringContext *psc); // 0x0092DDB0
        GColor ShadowColor;                  // +0x00 blue, green, red bytes at +0, +1, +2
        GASString ShadowStyleStr;            // +0x04 the context's empty builtin, stored by
                                             // the constructor 0x0092DDB0
        GTL::garray<GPointF> ShadowOffsets;  // +0x08 data, +0x0C size
        GTL::garray<GPointF> TextOffsets;    // +0x14 data, +0x18 size
    };
    ShadowParams *pShadow;                   // +0xE8 zeroed by the ctor
    GPtr<GASTextFieldObject> ASTextFieldObj; // +0xEC new 0x3C object (ctor 0x00929900) stored with
                                             // release of the old
    typedef GFxStringHash<GPtr<GFxTextImageDesc> > ImageDescHash;
    ImageDescHash *pImageDescAssoc; // +0xF0, allocated by AddIdImageDescAssoc

    GFxEditTextCharacter(GFxEditTextCharacterDef *def, GFxMovieDefImpl *pbindingDefImpl, GFxASCharacter *parent,
                         GFxResourceId id);  // 0x0092A0B0
    virtual ~GFxEditTextCharacter() throw(); // 0x0092E220

    void SetHtml(bool v = true)
    {
        (v) ? Flags |= Flags_Html : Flags &= (~Flags_Html);
    }
    bool IsHtml() const
    {
        return (Flags & Flags_Html) != 0;
    }
    void SetPassword(bool v = true)
    {
        (v) ? Flags |= Flags_Password : Flags &= (~Flags_Password);
    }
    bool IsPassword() const
    {
        return (Flags & Flags_Password) != 0;
    }
    void SetMouseWheelEnabled(bool v = true)
    {
        (v) ? Flags |= Flags_MouseWheelEnabled : Flags &= (~Flags_MouseWheelEnabled);
    }
    bool IsReadOnly() const
    {
        return (pDocument->GetEditorKit()) ? pDocument->GetEditorKit()->IsReadOnly() : pDef->IsReadOnly();
    }
    bool IsSelectable() const
    {
        return (pDocument->GetEditorKit()) ? pDocument->GetEditorKit()->IsSelectable() : pDef->IsSelectable();
    }
    void SetAutoSize(bool v = true)
    {
        (v) ? Flags |= Flags_AutoSize : Flags &= (~Flags_AutoSize);
    }
    bool IsAutoSize() const
    {
        return (Flags & Flags_AutoSize) != 0;
    }
    bool IsNoTranslate() const
    {
        return (Flags & Flags_NoTranslate) != 0;
    }
    bool IsCondenseWhite() const
    {
        return (Flags & Flags_CondenseWhite) != 0;
    }
    bool IsHandCursor() const
    {
        return (Flags & Flags_HandCursor) != 0;
    }
    void SetHandCursor(bool value)
    {
        if (value)
            Flags |= Flags_HandCursor;
        else
            Flags &= ~Flags_HandCursor;
    }
    bool IsMouseWheelEnabled() const
    {
        return (Flags & Flags_MouseWheelEnabled) != 0;
    }
    bool DoesUseRichClipboard() const
    {
        return (Flags & Flags_UseRichClipboard) != 0;
    }
    bool DoesAlwaysShowSelection() const
    {
        return (Flags & Flags_AlwaysShowSelection) != 0;
    }
    bool IsNoAutoSelection() const
    {
        return (Flags & Flags_NoAutoSelection) != 0;
    }
    bool IsIMEDisabledFlag() const
    {
        return (Flags & Flags_IMEDisabled) != 0;
    }
    void SetCondenseWhite(bool v = true)
    {
        (v) ? Flags |= Flags_CondenseWhite : Flags &= (~Flags_CondenseWhite);
    }
    void SetNoTranslate(bool v = true)
    {
        (v) ? Flags |= Flags_NoTranslate : Flags &= (~Flags_NoTranslate);
    }
    void SetUseRichClipboard(bool v = true)
    {
        (v) ? Flags |= Flags_UseRichClipboard : Flags &= (~Flags_UseRichClipboard);
    }
    void SetAlwaysShowSelection(bool v = true)
    {
        (v) ? Flags |= Flags_AlwaysShowSelection : Flags &= (~Flags_AlwaysShowSelection);
    }
    void SetNoAutoSelection(bool v = true)
    {
        (v) ? Flags |= Flags_NoAutoSelection : Flags &= (~Flags_NoAutoSelection);
    }
    void SetIMEDisabledFlag(bool v = true)
    {
        (v) ? Flags |= Flags_IMEDisabled : Flags &= (~Flags_IMEDisabled);
    }
    void SetNeedUpdateGeomData(bool v = true)
    {
        (v) ? Flags |= Flags_NeedUpdateGeomData : Flags &= (~Flags_NeedUpdateGeomData);
    }
    void SetSelectable(bool v = true)
    {
        GFxTextEditorKit *peditor = pDocument->GetEditorKit();
        if (v)
        {
            peditor = CreateEditorKit();
            peditor->SetSelectable();
        }
        else if (peditor)
            peditor->ClearSelectable();
    }
    void UpdateAutosizeSettings()
    {
        const bool autoSizeByX = (IsAutoSize() && !(pDocument->IsWordWrap() && pDocument->IsMultiline()));
        const bool autoSizeByY = IsAutoSize();
        if (autoSizeByX)
            pDocument->SetAutoSizeX();
        else
            pDocument->ClearAutoSizeX();
        if (autoSizeByY)
            pDocument->SetAutoSizeY();
        else
            pDocument->ClearAutoSizeY();
        SetNeedUpdateGeomData(); // 0x0092AC80 sets 0x2000 on both paths
    }
    void SetDirtyFlag() // emitted out of line at 0x0091FE10 where the caller is
                        // too big to inline it
    {
        GFxMovieRoot *proot = GetMovieRoot();
        if (proot)
            proot->SetDirtyFlag();
    }
    void ResetBlink(bool state = 1,
                    bool blocked = 0) // out of line at 0x0092B0B0 in SetMember 0x0092E340
    {
        if (pDocument->HasEditorKit())
        {
            pDocument->GetEditorKit()->ResetBlink(state, blocked);
            SetDirtyFlag();
        }
    }

    GFxTextEditorKit *CreateEditorKit(); // 0x00920760
    void GetInitialFormats(GFxTextFormat *text,
                           GFxTextParagraphFormat *paragraph);                        // 0x009256D0
    void SetInitialFormatsAsDefault();                                                // 0x009267E0
    void SetTextValue(const char *pnewText, bool html);                               // 0x00928BB0
    void UpdateVariable();                                                            // 0x00920A60
    bool UpdateTextFromVariable();                                                    // 0x00929B70
    void ApplyLinkStyle(unsigned action, unsigned index, const GRange *pair) throw(); // 0x00925E10
    void NotifyChanged();                                                             // 0x00927440
    void FUN_009287F0(); // 0x009287F0 (groups the text's link ranges into the style sheet holder)
    bool IsUrlUnderMouseCursor(UInt mouseIndex, GPointF *ppnt = NULL,
                               GRange *purlRangePos = NULL); // 0x0092BCE0

    // Overrides of virtuals the bases already declare (no new slot; the exe's
    // slot of each is noted).
    virtual GFxASCharacter *GetTopMostMouseEntity(const GPointF &pt, bool testAll = false,
                                                  const GFxASCharacter *ignoreMC = NULL); // 0x0092AD00 slot 13
    virtual bool DoesAcceptMouseFocus() const;                                            // 0x0092AF80 slot 46
    virtual bool PointTestLocal(const GPointF &pt,
                                UInt8 hitTestMask = 0) const; // 0x0092B020
    virtual bool OnMouseWheelEvent(int mwDelta);              // 0x0092B3A0
    virtual void OnEventUnload();                             // 0x0092B4B0
    virtual void SetFilters(const GFxTextFilter &filters);    // 0x0092B8F0
    virtual UPInt GetEndIndex();                              // 0x0092B220
    virtual bool IsTabable() const;                           // 0x0092AE50
    virtual void ClearCompositionString();                    // 0x009220B0
    virtual bool OnButtonEvent(const GFxEventId &id);         // 0x0092BD90 slot 55
    virtual void AdvanceFrame(bool nextFrame,
                              Float framePos = 0.0f); // 0x0092E0F0
    virtual UInt GetCursorType() const;               // 0x0092AFD0 slot 72
    virtual void SetSelection(SPInt beginIndex,
                              SPInt endIndex);            // 0x0092B0F0 slot 73
    virtual SPInt GetCaretIndex();                        // 0x0092B160 slot 74
    virtual UPInt GetBeginIndex();                        // 0x0092B1C0 slot 75
    virtual void SetOverwriteMode(bool overwMode = true); // 0x0092B440 slot 77
    virtual void SetWideCursor(bool wideCursor = true);   // 0x0092B470 slot 78
    virtual void ReplaceText(const wchar_t *ptext, UPInt beginPos, UPInt endPos,
                             UPInt textLen = GFC_MAX_UPINT);                                     // 0x009275A0 slot 79
    virtual bool IsIMEEnabled() const;                                                           // 0x0092B510 slot 80
    virtual void CreateCompositionString();                                                      // 0x00923D10 slot 81
    virtual void ReleaseCompositionString();                                                     // 0x00922110 slot 83
    virtual void CommitCompositionString(const wchar_t *text = NULL, UPInt len = GFC_MAX_UPINT); // 0x009275F0 slot 84
    virtual void SetCompositionStringText(const wchar_t *pstr,
                                          UPInt len);     // 0x00922140 slot 85
    virtual void SetCompositionStringPosition(UPInt pos); // 0x009221A0 slot 86
    virtual UPInt GetCompositionStringPosition() const;   // 0x00922200 slot 87
    virtual UPInt GetCompositionStringLength() const;     // 0x00922240 slot 88
    virtual void SetCursorInCompositionString(UPInt pos); // 0x00922290 slot 89
    virtual void HighlightCompositionStringText(UPInt posInCompStr, UPInt len,
                                                GFxTextIMEStyle::Category hcategory); // 0x009222F0 slot 90
    virtual GFxFontResource *GetFontResource();                                       // 0x00923C40 slot 91
    virtual GRectF GetCursorBounds(UPInt cursorPos, Float *phscroll = NULL,
                                   Float *pvscroll = NULL); // 0x00923B60 slot 92
    virtual UInt32 GetSelectedTextColor() const;            // 0x00922350 slot 93
    virtual UInt32 GetSelectedBackgroundColor() const;      // 0x00922370 slot 94

    virtual void Display(GFxDisplayContext &context); // 0x0092C080 slot 24

    virtual GFxCharacterDef *GetCharacterDef() const
    {
        return pDef;
    }
    virtual ObjectType GetObjectType() const
    {
        return Object_TextField;
    }
    virtual const char *GetTextValue(GASEnvironment * = NULL) const
    {
        return "";
    }
    virtual bool IsFocusRectEnabled() const
    {
        return false;
    }
    virtual void OnFocus(FocusEventType event, GFxASCharacter *oldOrNewFocusCh, GFxFocusMovedType fmt);

    virtual UInt32 GetStandardMemberBitMask() const; // 0x0092AAC0
    virtual GRectF GetBounds(const Matrix &t) const; // 0x0092C050
    virtual GASObject *GetASObject();                // 0x0092AC70
    virtual GASObject *GetASObject() const;          // 0x0092AC70

    // Refreshes the geometry data's X/Y from the view rectangle's top-left corner through the matrix.
    GeomDataType &UpdateAndGetGeomData(GeomDataType &geomData, bool force = false); // 0x0092C6C0
    virtual void OnEventLoad();                                                     // 0x0092D800
    virtual bool OnKeyEvent(const GFxEventId &id, int *keyMask);                    // 0x0092DDF0
    virtual bool OnCharEvent(UInt32 wcharCode);                                     // 0x0092DF90
    // Queued by OnKeyEvent/OnCharEvent; params: 0 key down, 1 key up (then the key code with the
    // special-key state << 16) or 2 char (then the character).
    static void KeyProcessing(const GASFnCall &fn);                                              // 0x0092B280
    virtual void PropagateMouseEvent(const GFxEventId &id);                                      // 0x0092D8C0
    virtual bool SetStandardMember(StandardMember member, const GASValue &val, bool opcodeFlag); // 0x0092B910
    using GFxASCharacter::GetMember;
    virtual bool GetMember(GASEnvironment *env, const GASString &name, GASValue *value); // 0x0092C7B0
    using GFxASCharacter::SetMember;
    virtual bool SetMember(GASEnvironment *penv, const GASString &name, const GASValue &val,
                           const GASPropFlags &flags = GASPropFlags()); // 0x0092E340

    void ProcessImageTags(GFxStyledText::HTMLImageTagInfoArray &imageInfoArray); // 0x00923710
    void AddIdImageDescAssoc(const char *idStr,
                             GFxTextImageDesc *pdesc); // 0x00928FD0
    void RemoveIdImageDescAssoc(const char *id);       // 0x00926AA0
    void ClearIdImageDescAssoc();                      // 0x00928AA0
    void ProceedImageSubstitution(const GASFnCall &fn, int idx,
                                  const GASValue *pve); // 0x00929080
};

typedef char GFxEditTextCharacter_size[sizeof(GFxEditTextCharacter) == 0xF4 ? 1 : -1];
typedef char GFxEditTextCharacter_pDef[offsetof(GFxEditTextCharacter, pDef) == 0x98 ? 1 : -1];
typedef char GFxEditTextCharacter_pDocument[offsetof(GFxEditTextCharacter, pDocument) == 0x9C ? 1 : -1];
typedef char GFxEditTextCharacter_pBinding[offsetof(GFxEditTextCharacter, pBinding) == 0xA0 ? 1 : -1];
typedef char GFxEditTextCharacter_BackgroundColor[offsetof(GFxEditTextCharacter, BackgroundColor) == 0xA8 ? 1 : -1];
typedef char GFxEditTextCharacter_VariableName[offsetof(GFxEditTextCharacter, VariableName) == 0xB0 ? 1 : -1];
typedef char GFxEditTextCharacter_Flags[offsetof(GFxEditTextCharacter, Flags) == 0xC4 ? 1 : -1];
typedef char GFxEditTextCharacter_TextDocListener[offsetof(GFxEditTextCharacter, TextDocListener) == 0xD4 ? 1 : -1];
typedef char GFxEditTextCharacter_ASTextFieldObj[offsetof(GFxEditTextCharacter, ASTextFieldObj) == 0xEC ? 1 : -1];

#endif
