#pragma once

#include "CResRef.h"

// The resource reference with the constructor and the C-string members
// (0x00A29E50..0x00A29F40): a CResRef that ResRef::ResRef zeroes and that
// ToString/ToCString read through. Every CResRef member works on it unchanged.
class ResRef : public CResRef
{
  public:
    ResRef();
    // the CResRef constructors, so a ResRef is built the way a CResRef is
    // from a C string or a wide string
    template <class C> ResRef(const C *s) : CResRef(s)
    {
    }
    ResRef(const ECBase::ECString &s) : CResRef(s)
    {
    }
    ResRef(const char *name, unsigned char length);
    // a CResRef assigns into a ResRef through CResRef::operator= 0x00A2A090
    using CResRef::operator=;
    // 0x00A29E70: copies up to `length` characters of name, clearing the rest
    ResRef *Set(const char *name, unsigned char length);
    // 0x00A29EE0: assigns the NUL-terminated name to the string
    void ToString(ECBase::ECString *outString) const;
    // 0x00A29F30
    char *GetBuffer();
    // 0x00A29F40: moves the name to the front of the object, terminates it
    // there and returns the object as a C string
    char *ToCString() const;
};
