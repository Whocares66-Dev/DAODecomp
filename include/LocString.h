// Canonical declaration of LocString (sizeof == 0x28; +0x01..+0x03 and +0x27 are
// compiler padding: the implicit assignment 0x00401E90 copies the six members only).
#ifndef LOCSTRING_H
#define LOCSTRING_H

#include "ECBase/ECString.h"

// The copy constructor, destructor and copy assignment are compiler-generated: VC8 expands them in place in most
// callers and emits them out of line where it does not (copy 0x005D40D0, destructor 0x00401C90 from unwind
// funclets only, assignment 0x00401E90).
class LocString
{
  public:
    LocString();                                         // 0x004D1BD0
    LocString(unsigned int stringId);                    // 0x004D1C70
    LocString(const wchar_t *s);                         // 0x004D1CD0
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
    bool HasText() const;                                // 0x004D1ED0

    // Resolving a string ID caches the lookup result without changing the ID or literal flags.
    mutable unsigned char resolved; // +0x00
    unsigned int stringId;          // +0x04
    mutable ECBase::ECString text;  // +0x08
    unsigned char tlkFlag;          // +0x24
    mutable unsigned char hasText;  // +0x25
    unsigned char isLiteral;        // +0x26

    // The implicit assignment's member-wise copy, for destinations held as a TlkString
    // (an attribute's value), which the implicit assignment does not accept.
    LocString *CopyTo(LocString *d) const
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
inline void AssignLocString(LocString &dst, const LocString &src)
{
    dst.resolved = src.resolved;
    dst.stringId = src.stringId;
    dst.text = src.text;
    dst.tlkFlag = src.tlkFlag;
    dst.hasText = src.hasText;
    dst.isLiteral = src.isLiteral;
}

#endif
