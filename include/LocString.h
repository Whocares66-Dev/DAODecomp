// Canonical declaration of LocString (sizeof == 0x28; +0x01..+0x03 and +0x27 are
// compiler padding: the implicit assignment 0x00401E90 copies the six members only).
#ifndef LOCSTRING_H
#define LOCSTRING_H

// The copy constructor, destructor and copy assignment are declared only on
// request: files whose original callers use the compiler-generated (inlined
// member-wise) versions must NOT see a declaration, because declaring it turns
// the inline expansion into a call. Define before including:
//   LOCSTRING_COPY_CTOR  (0x005D40D0)   LOCSTRING_DTOR  (0x00401C90)
//   LOCSTRING_ASSIGN  (0x00401E90)
#include "ECBase/ECString.h"

class LocString
{
  public:
    LocString();                      // 0x004D1BD0
    LocString(unsigned int stringId); // 0x004D1C70
    LocString(const wchar_t *s);      // 0x004D1CD0
#ifdef LOCSTRING_COPY_CTOR
    LocString(const LocString &other); // 0x005D40D0 (out of line)
#else
    // Inline member-wise copy (as 0x006F8320 wrote it).
    LocString(const LocString &o)
        : resolved(o.resolved), stringId(o.stringId), text(o.text), tlkFlag(o.tlkFlag), hasText(o.hasText),
          isLiteral(o.isLiteral)
    {
    }
#endif
#ifdef LOCSTRING_DTOR
    ~LocString(); // 0x00401C90
#endif
#ifdef LOCSTRING_ASSIGN
    LocString &operator=(const LocString &other); // 0x00401E90
#endif
    bool operator==(const LocString &other) const;       // 0x004D1F00
    bool operator!=(const LocString &other) const;       // 0x004D1F60
    void Reset();                                        // 0x004D1B80
    void SetText(const ECBase::ECString &text);          // 0x004D1BB0: assigns through
                                                         // ECString::operator=(const ECString&) 0x004C2AB0
    LocString &AssignText(const ECBase::ECString &text); // 0x004D1C30: Reset, then SetText(text), return *this
    void *SetStringId(unsigned int stringId);            // 0x004D1C50
    void Resolve() const;                                // 0x004D1D50
    unsigned char EnsureResolved() const;                // 0x004D1E90
    ECBase::ECString *GetText() const;                   // 0x004D1EB0
    int HasText() const;                                 // 0x004D1ED0

    // Resolving a string ID caches the lookup result without changing the ID or literal flags.
    mutable unsigned char resolved; // +0x00
    unsigned int stringId;          // +0x04
    mutable ECBase::ECString text;  // +0x08
    unsigned char tlkFlag;          // +0x24
    mutable unsigned char hasText;  // +0x25
    unsigned char isLiteral;        // +0x26

    // From 0x006CC570 (SaveLoadProxy::ReadMetaGender): the compiler-inlined
    // member-wise copy.
    __forceinline LocString *CopyTo(LocString *d) const
    {
        d->resolved = resolved;
        d->stringId = stringId;
        d->text = text;
        d->tlkFlag = tlkFlag;
        d->hasText = hasText;
        d->isLiteral = isLiteral;
        return d;
    }
};

// Copies a localised string member by member (the stored text, not a resolve).
__forceinline void AssignLocString(LocString &dst, const LocString &src)
{
    dst.resolved = src.resolved;
    dst.stringId = src.stringId;
    dst.text = src.text;
    dst.tlkFlag = src.tlkFlag;
    dst.hasText = src.hasText;
    dst.isLiteral = src.isLiteral;
}

#endif
