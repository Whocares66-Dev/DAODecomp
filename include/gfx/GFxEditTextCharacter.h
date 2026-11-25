#ifndef INC_GFXEDITTEXTCHARACTER_H
#define INC_GFXEDITTEXTCHARACTER_H

#include "GFxCharacter.h"
#include "GFxText.h"
#include "Text/GFxTextDocView.h"
#include "GFxResourceHandle.h"

// GFxEditTextCharacter: RTTI bases GASTextField -> GFxASCharacter (exe COL 0x00B87840; GASTextField has no vftable
// of its own). Size 0xF4: operator new (push 0xF4) at 0x0092F870 before the constructor 0x0092A0B0.
// vftables: +0x00 0x00B49FCC (95 slots: the 72 of GFxASCharacter plus the 23 abstract slots of GASTextField),
// +0x10 0x00B49FBC (GFxLogBase), +0x6C 0x00B49F5C (GASObjectInterface); the constructor stores all three.
// Member offsets are those the constructor stores or its readers use; ranges no code identified stay pad_XXXX.
class GFxEditTextCharacter : public GASTextField
{
public:
    // The nested listener at +0xD4: its constructor 0x00920870 calls the GRefCountBase constructor 0x00418F90,
    // stores vftable 0x00B49640 and HandlersMask = 0x0E at +0x10; the object spans 0x18 bytes (+0xD4..+0xEC).
    class TextDocumentListener : public GFxTextDocView::DocumentListener
    {
    public:
        UInt8 pad_0014[4];  // written (zero) by the GFxEditTextCharacter constructor at +0xE8
    };

    GFxEditTextCharacterDef* pDef;      // +0x98 constructor argument; its +0x4C/+0x50/+0x54 are read in the constructor
    GPtr<GFxTextDocView> pDocument;     // +0x9C zeroed, then the document view (new 0x150, ctor 0x00998530) is stored
    GFxResourceBinding* pBinding;       // +0xA0 address of a member (+0x1C of the binding movie def) stored by the ctor
    UInt32 Alignment;                   // +0xA4 from pDef+0x54
    GColor BackgroundColor;             // +0xA8
    GColor BorderColor;                 // +0xAC
    GASString VariableName;             // +0xB0 string-table entry (ctor 0x009803E0, refcount at +0xC incremented)
    UInt8 pad_00B4[0x10];               // +0xB4 byte zeroed by the ctor; 0xB4..0xC4
    UInt16 Flags;                       // +0xC4 bit tests and or/and masks 0x01..0x2000
    UInt8 pad_00C6[2];
    UInt8 pad_00C8[4];                  // +0xC8 4-byte object: ctor 0x0090F280 stores vftable 0x00C16D9C
    UInt32 pad_00CC;                    // +0xCC zeroed by the ctor
    bool pad_00D0;                      // +0xD0 set true by the ctor
    UInt8 pad_00D1[3];
    TextDocumentListener TextDocListener;   // +0xD4
    GPtr<GASTextFieldObject> ASTextFieldObj;  // +0xEC new 0x3C object (ctor 0x00929900) stored with release of the old
    void* pad_00F0;                     // +0xF0 zeroed by the ctor; lazily allocated pointer

    // The 23 slots 72..94 of vftable 0x00B49FCC, in slot order (the abstract GASTextField virtuals).
    virtual void SetSelection(SPInt beginIndex, SPInt endIndex);
    virtual SPInt GetCaretIndex();
    virtual UPInt GetBeginIndex();
    virtual UPInt GetEndIndex();
    virtual void SetOverwriteMode(bool = true);
    virtual void SetWideCursor(bool = true);
    virtual void ReplaceText(const wchar_t*, UPInt beginPos, UPInt endPos, UPInt textLen = GFC_MAX_UPINT);
    virtual bool IsIMEEnabled() const;
    virtual void CreateCompositionString();
    virtual void ClearCompositionString();
    virtual void ReleaseCompositionString();
    virtual void CommitCompositionString(const wchar_t* pstr = NULL, UPInt len = GFC_MAX_UPINT);
    virtual void SetCompositionStringText(const wchar_t* pstr, UPInt len);
    virtual void SetCompositionStringPosition(UPInt pos);
    virtual UPInt GetCompositionStringPosition() const;
    virtual UPInt GetCompositionStringLength() const;
    virtual void SetCursorInCompositionString(UPInt pos);
    virtual void SetCompositionStringHighlighting(bool v = true);
    virtual void HighlightCompositionString(GFxTextIMEStyle::Category);
    virtual void HighlightCompositionStringText(UPInt posInCompStr, UPInt len, GFxTextIMEStyle::Category);
    virtual GRectF GetCursorBounds(UPInt cursorPos, Float* phscroll = NULL, Float* pvscroll = NULL);
    virtual UInt32 GetSelectedTextColor() const;
    virtual UInt32 GetSelectedBackgroundColor() const;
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
