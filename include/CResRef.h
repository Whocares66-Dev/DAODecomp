#pragma once

#include "ECBase/ECString.h"

// Resource reference: 0x41 bytes (CResRef::CResRef 0x00A29E50 stores the last
// dword at +0x3D; CResRef::CopyLowered 0x00A2A090 copies 0x10 dwords and one
// byte). The name is a NUL-terminated string of up to 0x20 characters at +0x21
// (CResRef::name, CResRef::Set 0x00A29E70). 1-aligned: IRoomLayout holds one at
// +0x6D (0x00A29488 lea ecx,[esi+0x6d]).
#pragma pack(push, 1)
class CResRef
{
  public:
    // 0x41 bytes with character arrays (CResRef's layout: name at +0x21). /GS
    // treats a named local CResRef as a buffer and moves it up to the cookie,
    // above the function's strings (CCArea::CreatePoolCreatures 0x00687570: the
    // CResRef at esp+0xA4, above its two ECStrings at 0x6C and 0x88). A
    // temporary one stays below them and brings no cookie of its own
    // (EC::ChunkManager::LoadInteriorRooms 0x005C8F90: three temporaries at
    // esp+0x18, 0x5E and 0x9F under the string at 0xE0; GUI::Recipe::Recipe
    // 0x00726BE0 has one and no cookie). CopyLowered 0x00A2A090 copies it as
    // 0x10 dwords and one byte.
    // +0x0..+0x20: the C-string view ToCString fills in from the name (and
    // terminates), so it is written through a const object
    mutable char cstring[0x20];
    mutable unsigned char terminator;
    // +0x21; f is the same storage as the C-string accessor GetBuffer returns
    union {
        char name[0x20];
        char f[1];
    };

    // 0x00A29E50: zeroes the name (+0x21..+0x40); IRoomLayout::name is
    // constructed by it
    CResRef();
    CResRef(const char *name, unsigned char length)
    {
        Set(name, length);
    }
    // 0x00A29E70 (the same class: the 0x00A29E50..0x00A2A3D0 members are
    // contiguous): copies up to `length` characters of name, clearing the rest
    CResRef *Set(const char *name, unsigned char length);
    // 0x00A29EE0: assigns the NUL-terminated name to the string
    void ToString(ECBase::ECString *outString) const;
    // 0x00A29F30
    char *GetBuffer();
    // 0x00A29F40: moves the name to the front of the object, terminates it
    // there and returns the object as a C string
    char *ToCString() const;
    __forceinline CResRef(const char *s)
    {
        FromCString((char *)s);
    }
    // CResRef::FromWideCString 0x00A2A1E0 over the default one
    // (CCCreature 0x006B9620, from L"gen_im_copper.uti")
    __forceinline CResRef(const wchar_t *s)
    {
        FromWideCString((unsigned short *)s);
    }
    // CResRef::FromWString 0x00A2A2B0, from the engine string
    // (EC::ChunkManager::LoadInteriorRooms 0x005C906F passes GetRoomName's, and
    // at 0x005C90BC the result of ECString::operator+ 0x004C3420)
    CResRef(const ECBase::ECString &name);

    // Signatures as the matched definitions declare them (classview.py over the
    // matched src/ files). returns int: its callers test eax
    // (CreatureAbilities::RebuildMovieQuickSlots 0x0062E680 +0xD5,
    // CCTrigger::Load 0x0079A1D0)
    int IsNotEmpty() const;           // 0x00A29F60
    unsigned char GetLength() const;  // 0x00A29F70
    int IsNotEqualNoCase(char *name); // 0x00A29F90
    int Equals(const CResRef *other);          // 0x00A29FE0
    // 0x00A2A090: ecx this, stack: the result then src, ret 8; lowers src's 0x20
    // name bytes into this (+0x21) and copies the 0x41 bytes of this to the
    // result, which it returns in eax: a CResRef returned by value.
    CResRef CopyLowered(const CResRef &src);
    // the same 0x00A2A090 with the hidden result as an explicit argument:
    // LoadInteriorRooms 0x005C8F90 passes the address of a field of its stack
    // struct, which a returned CResRef cannot target
    void CopyLowered(CResRef *result, const CResRef *src);
    // 0x00A2A0D0: the same shape (result first, ret 8; ghidra_fixes), lowers up
    // to 0x20 characters of the C string into this (+0x21) and returns a copy of
    // this by value.
    CResRef SetFromCString(const char *name);
    // 0x00A2A140: the same shape (result first, ret 8): clears +0x21..+0x40,
    // lowers up to 0x20 of the NUL-terminated wide characters at [esp+8] into
    // this, returns a copy of this by value.
    CResRef SetFromWideCString(const wchar_t *name);
    void *FromCString(char *name);                  // 0x00A2A1C0
    CResRef *FromWideCString(unsigned short *name); // 0x00A2A1E0
    // returns int: CCPlaceable::LoadFromAreaInstance 0x0074EFE0 tests eax after
    // the call (+0x102)
    int IsNotEqual(const CResRef *other); // 0x00A2A200
    // 0x00A2A220: the same shape (result first, ret 8): reads the string's size
    // +0x14, capacity +0x18 and buffer +4, lowers up to 0x20 characters into
    // this, returns a copy of this by value.
    CResRef SetFromWString(const ECBase::ECString &name);
    int EqualsWString(void *wstring);    // 0x00A2A2D0
    int NotEqualsWString(void *wstring); // 0x00A2A3D0
};

#pragma pack(pop)

typedef char chk_sizeof_CResRef[sizeof(CResRef) == 0x41 ? 1 : -1];
