#ifndef INC_GFXTEXT_H
#define INC_GFXTEXT_H

#include "GRefCount.h"
#include "GFxCharacter.h"
#include "GFxObject.h"

#include "GFxAction.h"
#include "Text/GFxStyledText.h"
#include "Text/GFxTextEditorKit.h"
#include "GFxObjectProto.h"

struct GFxEditTextCharacterDef : public GFxCharacterDef
{
    GFxResourcePtr<GFxFontResource> pFont;
    GFxResourceId FontId;

    GRectF TextRect;
    Float TextHeight;

    GColor Color;
    int MaxLength;

    Float LeftMargin;
    Float RightMargin;
    Float Indent;
    Float Leading;
    GFxString DefaultText;
    GFxString VariableName;

    enum
    {
        Flags_WordWrap = 0x1,
        Flags_Multiline = 0x2,
        Flags_Password = 0x4,
        Flags_ReadOnly = 0x8,
        Flags_AutoSize = 0x10,
        Flags_Selectable = 0x20,
        Flags_Border = 0x40,
        Flags_Html = 0x80,
        Flags_UseDeviceFont = 0x100,
        Flags_HasLayout = 0x200,
        Flags_AAReadability = 0x400,
        Flags_EmptyTextDef = 0x800
    };
    UInt16 Flags;
    enum alignment
    {
        ALIGN_LEFT = 0,
        ALIGN_RIGHT,
        ALIGN_CENTER,
        ALIGN_JUSTIFY,
    };
    alignment Alignment;

    GFxEditTextCharacterDef();  // 0x009249B0
    ~GFxEditTextCharacterDef(); // 0x009206C0

    void SetWordWrap(bool vArg = true)
    {
        (vArg) ? Flags |= Flags_WordWrap : Flags &= (~Flags_WordWrap);
    }
    void ClearWordWrap()
    {
        SetWordWrap(false);
    }
    bool IsWordWrap() const
    {
        return (Flags & Flags_WordWrap) != 0;
    }

    void SetMultiline(bool vArg = true)
    {
        (vArg) ? Flags |= Flags_Multiline : Flags &= (~Flags_Multiline);
    }
    void ClearMultiline()
    {
        SetMultiline(false);
    }
    bool IsMultiline() const
    {
        return (Flags & Flags_Multiline) != 0;
    }

    void SetPassword(bool vArg = true)
    {
        (vArg) ? Flags |= Flags_Password : Flags &= (~Flags_Password);
    }
    void ClearPassword()
    {
        SetPassword(false);
    }
    bool IsPassword() const
    {
        return (Flags & Flags_Password) != 0;
    }

    void SetReadOnly(bool vArg = true)
    {
        (vArg) ? Flags |= Flags_ReadOnly : Flags &= (~Flags_ReadOnly);
    }
    void ClearReadOnly()
    {
        SetReadOnly(false);
    }
    bool IsReadOnly() const
    {
        return (Flags & Flags_ReadOnly) != 0;
    }

    void SetAutoSize(bool vArg = true)
    {
        (vArg) ? Flags |= Flags_AutoSize : Flags &= (~Flags_AutoSize);
    }
    void ClearAutoSize()
    {
        SetAutoSize(false);
    }
    bool IsAutoSize() const
    {
        return (Flags & Flags_AutoSize) != 0;
    }

    void SetSelectable(bool vArg = true)
    {
        (vArg) ? Flags |= Flags_Selectable : Flags &= (~Flags_Selectable);
    }
    void ClearSelectable()
    {
        SetSelectable(false);
    }
    bool IsSelectable() const
    {
        return (Flags & Flags_Selectable) != 0;
    }

    void SetBorder(bool vArg = true)
    {
        (vArg) ? Flags |= Flags_Border : Flags &= (~Flags_Border);
    }
    void ClearBorder()
    {
        SetBorder(false);
    }
    bool IsBorder() const
    {
        return (Flags & Flags_Border) != 0;
    }

    void SetHtml(bool vArg = true)
    {
        (vArg) ? Flags |= Flags_Html : Flags &= (~Flags_Html);
    }
    void ClearHtml()
    {
        SetHtml(false);
    }
    bool IsHtml() const
    {
        return (Flags & Flags_Html) != 0;
    }

    void SetUseDeviceFont(bool vArg = true)
    {
        (vArg) ? Flags |= Flags_UseDeviceFont : Flags &= (~Flags_UseDeviceFont);
    }
    void ClearUseDeviceFont()
    {
        SetUseDeviceFont(false);
    }
    bool DoesUseDeviceFont() const
    {
        return (Flags & Flags_UseDeviceFont) != 0;
    }

    void SetHasLayout(bool vArg = true)
    {
        (vArg) ? Flags |= Flags_HasLayout : Flags &= (~Flags_HasLayout);
    }
    void ClearHasLayout()
    {
        SetHasLayout(false);
    }
    bool HasLayout() const
    {
        return (Flags & Flags_HasLayout) != 0;
    }

    void SetAAForReadability(bool vArg = true)
    {
        (vArg) ? Flags |= Flags_AAReadability : Flags &= (~Flags_AAReadability);
    }
    void ClearAAForReadability()
    {
        SetAAForReadability(false);
    }
    bool IsAAForReadability() const
    {
        return (Flags & Flags_AAReadability) != 0;
    }

    void SetEmptyTextDef(bool vArg = true)
    {
        (vArg) ? Flags |= Flags_EmptyTextDef : Flags &= (~Flags_EmptyTextDef);
    }
    void ClearEmptyTextDef()
    {
        SetEmptyTextDef(false);
    }
    bool IsEmptyTextDef() const
    {
        return (Flags & Flags_EmptyTextDef) != 0;
    }

    GFxCharacter *CreateCharacterInstance(GFxASCharacter *parent, GFxResourceId id, GFxMovieDefImpl *pbindingImpl);

    void InitEmptyTextDef();

    void Read(GFxLoadProcess *p, GFxTagType tagType);

    UInt GetResourceTypeCode() const
    {
        return MakeTypeCode(RT_EditTextDef);
    }
};

class GFxStaticTextRecord : public GNewOverrideBase
{
  public:
    class GlyphEntry
    {
      public:
        UInt GlyphIndex;
        Float GlyphAdvance;

        GlyphEntry(UInt indexArg = (~0u), Float advanceArg = 0.0f)
        {
            GlyphIndex = indexArg;
            GlyphAdvance = advanceArg;
        }
    };

    GTL::garray<GlyphEntry> Glyphs;
    GFxResourcePtr<GFxFontResource> pFont;

    GColor Color;
    GPointF Offset;
    Float TextHeight;
    UInt16 FontId;

    GFxStaticTextRecord();

    void Read(GFxStream *in, int glyphCount, int glyphBits, int advanceBits);

    Float GetCumulativeAdvance() const;
};

class GFxStaticTextRecordList
{
  public:
    GTL::garray<GFxStaticTextRecord *> Records;

    GFxStaticTextRecordList()
    {
    }

    ~GFxStaticTextRecordList()
    {
        Clear();
    }

    void Clear();

    UInt GetSize() const
    {
        return (UInt)Records.size();
    }

    GFxStaticTextRecord *AddRecord();
};

class GFxStaticTextCharacterDef : public GFxCharacterDef
{
  public:
    GRectF TextRect;
    GRenderer::Matrix MatrixPriv;
    GFxStaticTextRecordList TextRecords;
    enum
    {
        Flags_AAReadability = 0x01,
        Flags_HasInstances = 0x02
    };
    UByte Flags;

    GFxStaticTextCharacterDef();
    GFxCharacter *CreateCharacterInstance(GFxASCharacter *parent, GFxResourceId id, GFxMovieDefImpl *pbindingImpl);

    void SetAAForReadability(bool vArg = true)
    {
        (vArg) ? Flags |= Flags_AAReadability : Flags &= (~Flags_AAReadability);
    }
    void ClearAAForReadability()
    {
        SetAAForReadability(false);
    }
    bool IsAAForReadability() const
    {
        return (Flags & Flags_AAReadability) != 0;
    }

    void SetHasInstances(bool vArg = true)
    {
        (vArg) ? Flags |= Flags_HasInstances : Flags &= (~Flags_HasInstances);
    }
    void ClearHasInstances()
    {
        SetHasInstances(false);
    }
    bool HasInstances() const
    {
        return (Flags & Flags_HasInstances) != 0;
    }

    void Read(GFxLoadProcess *p, GFxTagType tagType);

    virtual GRectF GetBoundsLocal() const
    {
        return TextRect;
    }

    virtual bool DefPointTestLocal(const GPointF &pt, bool testShape = 0, const GFxCharacter *pinst = 0) const;

    virtual UInt GetResourceTypeCode() const
    {
        return MakeTypeCode(RT_TextDef);
    }
};

class GASTextField : public GFxASCharacter
{
  public:
    GASTextField(GFxMovieDefImpl *bindingDefImplArg, GFxASCharacter *arentArg, GFxResourceId idArg)
        : GFxASCharacter(bindingDefImplArg, arentArg, idArg)
    {
    }

    virtual void SetSelection(SPInt beginIndex, SPInt endIndex) = 0;
    virtual SPInt GetCaretIndex() = 0;
    virtual UPInt GetBeginIndex() = 0;
    virtual UPInt GetEndIndex() = 0;
    virtual void SetOverwriteMode(bool = true) = 0;
    virtual void SetWideCursor(bool = true) = 0;
    virtual void ReplaceText(const wchar_t *, UPInt beginPos, UPInt endPos, UPInt textLen = GFC_MAX_UPINT) = 0;
#ifndef GFC_NO_IME_SUPPORT
    virtual bool IsIMEEnabled() const = 0;

    virtual void CreateCompositionString() = 0;
    virtual void ClearCompositionString() = 0;
    virtual void ReleaseCompositionString() = 0;

    virtual void CommitCompositionString(const wchar_t *pstr = NULL, UPInt len = GFC_MAX_UPINT) = 0;
    virtual void SetCompositionStringText(const wchar_t *pstr, UPInt len) = 0;
    virtual void SetCompositionStringPosition(UPInt pos) = 0;
    virtual UPInt GetCompositionStringPosition() const = 0;
    virtual UPInt GetCompositionStringLength() const = 0;
    virtual void SetCursorInCompositionString(UPInt pos) = 0;

    virtual void HighlightCompositionStringText(UPInt posInCompStr, UPInt len, GFxTextIMEStyle::Category) = 0;
#endif

    virtual GFxFontResource *GetFontResource() = 0;
    virtual GRectF GetCursorBounds(UPInt cursorPos, Float *phscroll = NULL, Float *pvscroll = NULL) = 0;
    virtual UInt32 GetSelectedTextColor() const = 0;
    virtual UInt32 GetSelectedBackgroundColor() const = 0;
};

class GASTextFieldObject : public GASObject
{
    friend class GASTextFieldProto;

    GWeakPtr<GFxASCharacter> pTextField;

  protected:
    GFxTextIMEStyle *pIMECompositionStringStyles;

    GASTextFieldObject(GASStringContext *psc = 0);

  public:
    GASTextFieldObject(GASStringContext *psc, GASObject *pprototype);        // 0x009297C0
    GASTextFieldObject(GASEnvironment *penv);                                // 0x00929890
    GASTextFieldObject(GASGlobalContext *gCtxt, GFxASCharacter *ptextfield); // 0x00929900
    ~GASTextFieldObject();

    virtual ObjectType GetObjectType() const
    {
        return Object_TextFieldASObject;
    }

    GFxASCharacter *GetASCharacter()
    {
        return GPtr<GFxASCharacter>(pTextField);
    }

    GFxTextIMEStyle *GetIMECompositionStringStyles();
    void SetIMECompositionStringStyles(const GFxTextIMEStyle &imeStyles);
};

class GASTextFieldProto : public GASPrototype<GASTextFieldObject>
{
    static GFxTextHighlightInfo ParseStyle(const GASFnCall &fn, UInt paramIndex,
                                           const GFxTextHighlightInfo &initialHInfo); // 0x009223E0
    static void MakeStyle(const GASFnCall &fn, const GFxTextHighlightInfo &hinfo);

  public:
    GASTextFieldProto(GASStringContext *psc, GASObject *prototype,
                      const GASFunctionRef &constructor); // 0x00929C80

    static void setTextFormat(const GASFnCall &fn);           // 0x00920B20
    static void replaceText(const GASFnCall &fn);             // 0x00920E70
    static void updateImageSubstitution(const GASFnCall &fn); // 0x00928520
    static void getNewTextFormat(const GASFnCall &fn);        // 0x00920DA0
    static void replaceSel(const GASFnCall &fn);              // 0x009210B0
    static void appendText(const GASFnCall &fn);              // 0x00921280
    static void appendHtml(const GASFnCall &fn);              // 0x00921330
    static void getCharIndexAtPoint(const GASFnCall &fn);     // 0x009213E0
    static void getLineIndexAtPoint(const GASFnCall &fn);     // 0x009214E0
    static void getLineOffset(const GASFnCall &fn);           // 0x009215E0
    static void getLineLength(const GASFnCall &fn);           // 0x009216B0
    static void getLineMetrics(const GASFnCall &fn);          // 0x00921780
    static void getLineText(const GASFnCall &fn);             // 0x00921A30
    static void getFirstCharInParagraph(const GASFnCall &fn); // 0x00921B50
    static void getLineIndexOfChar(const GASFnCall &fn);      // 0x00921C20
    static void copyToClipboard(const GASFnCall &fn);         // 0x00921CF0
    static void cutToClipboard(const GASFnCall &fn);          // 0x00921E10
    static void pasteFromClipboard(const GASFnCall &fn);      // 0x00921F60
    static void removeTextField(const GASFnCall &fn);         // 0x009236B0
    static void getCharBoundaries(const GASFnCall &fn);       // 0x00924AF0
    static void getExactCharBoundaries(const GASFnCall &fn);  // 0x00924C60
    static void getTextFormat(const GASFnCall &fn);           // 0x00925B50
    static void setNewTextFormat(const GASFnCall &fn);        // 0x00925D20
    static void setImageSubstitutions(const GASFnCall &fn);   // 0x009296A0

    static void GlobalCtor(const GASFnCall &fn);
    static void SetIMECompositionStringStyle(const GASFnCall &fn);
    static void GetIMECompositionStringStyle(const GASFnCall &fn);
};

#endif
