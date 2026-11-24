#pragma once

#include "ECMemory/StringAllocator.h"
#include <string>

bool __cdecl WideEqualNoCase(const wchar_t*, const wchar_t*, unsigned);
unsigned int __cdecl Crc32Wide(void*, int);

namespace ECBase {

typedef std::basic_string<wchar_t, std::char_traits<wchar_t>, ECMemory::StringAllocator<wchar_t> > PoolString;
typedef std::basic_string<char, std::char_traits<char>, ECMemory::StringAllocator<char> > PoolCharString;

class ECString : public PoolString {
public:
    typedef PoolString BaseString;
    // No `using BaseString::operator=`: the original assigns a literal through the implicit conversion to ECString and
    // ECString::operator=(const ECString&) 0x004C2AB0 (e.g. CProjectile::QueueAbilityCastImpact 0x007E71C0).
    ECString& operator=(const ECString& other);
    static wchar_t s_emptyChars[];
    BaseString& textref() { return *this; }
    const BaseString& textref() const { return *this; }
    using BaseString::find;
    using BaseString::replace;
    using BaseString::rfind;
    using BaseString::append;
    // Out of line in the exe: 0x004C36A0 = append(right, 0, npos); 0x004C36C0 maps a null text to s_emptyChars, then
    // append(text, length). Callers such as Online::HttpRequest::BuildHeaders (0x004B1CB0) call them.
    ECString& append(const ECString& other);
    ECString& append(const wchar_t* text);
    // 0x004C3780: builds ECString(value, 0) and calls append(const ECString&) 0x004C36A0 (GuiMovie::AddTokenObserverWithID).
    ECString& append(unsigned long value);
    // 0x004C3700: builds ECString(value, 0) through 0x004C2770 and calls append(const ECString&) 0x004C36A0
    // (ScriptCommand::DISPLAYPORTRAITMESSAGE 0x00661F40).
    ECString& append(long value);
    size_type find(const ECString& value, size_type offset) const;
    // 0x004C1000, out of line in the exe (SmartData::TokenPath::SplitText 0x005C8070 calls it).
    size_type find(wchar_t ch, size_type offset) const;
    BaseString& replace(size_type offset, size_type count, const ECString& value);
    unsigned rfind(const wchar_t* text);
    unsigned long long ToInt64();
    bool EqualsNoCase(ECString* other);
    bool EqualsNoCase(const wchar_t* str);
    bool PrefixEqualsNoCase(ECString* other, unsigned n);
    bool EqualsNoCase(const wchar_t* s, unsigned count);
    bool operator==(const ECString& other);
    bool operator==(const wchar_t* text);
    bool operator!=(ECString* other);
    // 0x004C3360 and 0x004C3420: __thiscall with the left operand in ecx and the result buffer pushed (callers such as
    // 0x0062A3B0); the address library lists them as free std::operator+ (reported for reconciliation, 2026-11-23).
    ECString operator+(const ECString& other) const;
    ECString operator+(const wchar_t* text) const;
    int FUN_004C0E80(const wchar_t* value);
    int FUN_004C0BF0(unsigned a, unsigned b, void* c, unsigned d, unsigned e);
    bool EndsWith(void* suffix, unsigned n);
    int FUN_004C03F0(const wchar_t* chars, unsigned start, unsigned len);
    int Find(const wchar_t* chars, unsigned start);
    unsigned int Crc32();
    void Insert(const wchar_t* value, unsigned position);
    ECString* Assign(const wchar_t* value);
    void AssignUtf8(const char*);
    std::string ToUtf8();
    // 0x004C3AE0: each wide character's low byte, no code page, into a pool char string returned by value.
    PoolCharString ToNarrow() const;
    bool StartsWith(wchar_t* s, unsigned n);
    int ReplaceFirst(ECString* from, ECString* to, int start);
    void ReplaceAll(ECString* from, ECString* to);
    static void __cdecl Format(void* dest, unsigned short* format, ...);
    ~ECString();
    ECString Left(unsigned n);
    ECString();
    ECString(const ECString& other);
    ECString(const wchar_t* text);
    ECString(const wchar_t* text, unsigned count);
    explicit ECString(const BaseString& text) : BaseString(text) {}
    ECString(const char* text);
    ECString Right(unsigned n);
    int FUN_004C10F0(const wchar_t*, unsigned);
    int FUN_004C10C0(void* chars, int n);
    int FUN_004C1120(void* chars, int n);
    ECString CheckedSubstring(unsigned offset, unsigned count) const;
    ECString Trim(void* chars);
    bool RemoveInvalidCharacters(bool lowercase, bool addAtDot, bool addPunctuation);
    ECString(const char* text, unsigned n);
    void Assign(const char* s);
    int FUN_004C1090(void* delims, unsigned pos);
    ECString operator+(long n) const;  // 0x004C3510: *this + ECString(n, 0) (0x004C2770) through operator+(const ECString&) 0x004C3360
    void Split(void* delims, void* out);
    __forceinline unsigned GetLength() const { return (unsigned)length(); }
    __forceinline wchar_t CharAt(unsigned i) const {
        if (i > GetLength()) return 0;
        return (*this)[i];
    }
    static int __stdcall HasExtensionOfThree(const ECString* self);
    static void __cdecl AssignInt(int, ECString*);
    // A converting constructor, out of line in the exe (0x004C2770, the address library's 4542, 2026-11-23): empties
    // this, then formats the value, with a default format when the format is null. Its siblings (unsigned long) 4543
    // and (float) 4544 are not declared yet: nothing calls them by these names, and declaring a second member here
    // reorders one instruction in GraphicsStructures::BuildPrimitiveBlueprint 0x00557590 (dev/2026-11-23-big-headers.md).
    ECString(long value, const wchar_t* format);
};

}


// Attribute<ECString> spacing proves a 0x1C-byte value with no extra fields.
typedef char ECString_size_must_be_0x1C[sizeof(ECBase::ECString) == 0x1C ? 1 : -1];

