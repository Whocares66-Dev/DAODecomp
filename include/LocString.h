// Canonical declaration of LocString (sizeof == 0x28). Consolidated from the 68 per-file stand-ins.
//
// Layout (proven-layouts.tsv, "own" rows):
//   0x00 resolved   u8   (0x01..0x03 are padding; unk1..unk3 in two files)
//   0x04 stringId   u32  (talkTableId / unk4 in other files: same slot)
//   0x08 text       ECBase::ECString (0x1c)
//   0x24 tlkFlag, 0x25 hasText, 0x26 isLiteral (u8 each), 0x27 pad
//
// Disagreements settled here:
//  * 0x00: "resolved" (written by the ctor, 0x004D1BD0) over "unk0"; pad0[3] kept, no unk1..3 members.
//  * 0x04: "stringId" over "talkTableId"/"unk4"; both alt names exposed through an anonymous union so
//    bodies written against either name still compile with identical bytes.
//  * GetText: declared void* (the matched definition 0x004D1EB0). Callers that wanted ECBase::ECString* cast.
//  * operator== exists in two matched forms (0x004D1F00 non-const ref, 0x004D1F60 const); both declared.
#ifndef LOCSTRING_H
#define LOCSTRING_H

// The copy constructor, destructor and copy assignment are declared only on request: files whose original
// callers use the compiler-generated (inlined member-wise) versions must NOT see a declaration, because
// declaring it turns the inline expansion into a call. Define before including:
//   LOCSTRING_COPY_CTOR  (0x005D40D0)   LOCSTRING_DTOR  (0x00401C90)   LOCSTRING_ASSIGN  (0x00401E90)
#include <StdWString.h>

class LocString {
public:
    LocString();                              // 0x004D1BD0
    LocString(unsigned int stringId);         // 0x004D1C70
    LocString(const wchar_t* s);              // 0x004D1CD0
#ifdef LOCSTRING_COPY_CTOR
    LocString(const LocString& other);        // 0x005D40D0 (out of line)
#else
    // Inline member-wise copy (as 0x006F8320 wrote it). The implicit one would also copy pad0/pad27 and the
    // compiler then emits different code for callers that inline the copy (e.g. 0x006B23B0).
    LocString(const LocString& o)
        : resolved(o.resolved), stringId(o.stringId), text(o.text),
          tlkFlag(o.tlkFlag), hasText(o.hasText), isLiteral(o.isLiteral) {}
#endif
#ifdef LOCSTRING_DTOR
    ~LocString();                             // 0x00401C90
#endif
#ifdef LOCSTRING_ASSIGN
    LocString& operator=(const LocString& other);   // 0x00401E90
#endif
    bool operator==(LocString& other);              // 0x004D1F00
    bool operator==(const LocString& other) const;  // 0x004D1F60
    bool operator!=(const LocString& other) const;  // 0x004D1F60 family
    void Reset();                             // 0x004D1B80
    void SetText(const ECBase::ECString& text);  // 0x004D1BB0: assigns through ECString::operator=(const ECString&) 0x004C2AB0
    LocString& AssignText(const ECBase::ECString& text);  // 0x004D1C30: Reset, then SetText(text), return *this
    void* SetStringId(unsigned int stringId); // 0x004D1C50
    void Resolve();
    unsigned char EnsureResolved();           // 0x004D1E90
#ifdef LOCSTRING_GETTEXT_VOID
    void* GetText();                          // 0x004D1EB0 (as the definition 0x004D1EB0 spells it)
#elif defined(LOCSTRING_GETTEXT_REF)
    const ECBase::ECString& GetText();            // 0x00606B00 spells it as a reference: same bytes, pointer in eax
#else
    ECBase::ECString* GetText();                  // same bytes: callers dereference the result
#endif
    int HasText();                            // 0x004D1ED0

    union {
        unsigned char resolved;
        unsigned char unk0;
    };
    unsigned char unk1;     // 0x01..0x03 padding; separate bytes, not char[3], so /GS sees no character array
    unsigned char unk2;
    unsigned char unk3;
    union {
        unsigned int stringId;
        int talkTableId;
        int unk04;      // alias used by 0x005DDF60
    };
    ECBase::ECString text;
    union { unsigned char tlkFlag; unsigned char b24; };
    union { unsigned char hasText; unsigned char b25; };
    union { unsigned char isLiteral; unsigned char b26; };
    char pad27;

    // From 0x006CC570 (HeroInfo::ReadMetaGender): the compiler-inlined member-wise copy.
    __forceinline LocString* CopyTo(LocString* d) const {
        d->resolved = resolved;
        d->stringId = stringId;
        d->text = text;
        d->tlkFlag = tlkFlag;
        d->hasText = hasText;
        d->isLiteral = isLiteral;
        return d;
    }
};

#endif
