#pragma once

#include "ECMemory/StringAllocator.h"
#include <string>

bool __cdecl WideEqualNoCase(const wchar_t*, const wchar_t*, unsigned);
unsigned int __cdecl Crc32Wide(const void*, int);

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
    // 0x004C1070, out of line: rfind(&ch, npos, 1) through 0x004C04C0, one stack argument (ret 4). Non-const, so it is
    // preferred over the inherited rfind(wchar_t, size_type = npos) const for a non-const string
    // (ECResMan::GetFileExtension 0x004E6EE0, StripPathAndExtension 0x0052BEC0).
    unsigned rfind(wchar_t ch);
    unsigned long long ToInt64();
    bool EqualsNoCase(ECString* other);
    // 0x004C0A50 again: the same function, taking its argument by reference. CCPlaceable::HasLosMask 0x0074D250 passes
    // a temporary built from a narrow literal (ECString(const char*) 0x004C4140). Transitional: the pointer form above
    // stays until its callers pass references.
    bool EqualsNoCase(const ECString& other);
    bool EqualsNoCase(const wchar_t* str);
    bool PrefixEqualsNoCase(ECString* other, unsigned n);
    bool EqualsNoCase(const wchar_t* s, unsigned count);
    bool operator==(const ECString& other);
    bool operator==(const wchar_t* text);
    bool operator!=(ECString* other);
    // 0x004C0E80: compare(0, size, text, wcslen(text)) != 0; a null text compares as empty (0x00C2BDFC)
    bool operator!=(const wchar_t* text) const;
    // 0x004C1240 (INFERRED name): true when other < *this: other.compare(0, other.size(), this's characters,
    // this's size) < 0, ret 4 (CCModule::LoadModuleIFO 0x00601E40: minVersion > "1.30").
    bool operator>(const ECString& other) const;
    // 0x00414600: compare(0, size(), other's characters, other's size) (0x00414170) < 0, __thiscall, ret 4. Its one
    // caller in the exe is ResourceSource::ComesBefore 0x004E6660 (call at 0x004E66B4). Not const, like operator==:
    // std::less<ECString> compares const operands and must keep std's inline operator< (InputModes' map
    // 0x0088ECA0 and 0x008909D0 inline the compare; a const member would be called out of line there).
    bool operator<(const ECString& other);
    // 0x004C3BC0 (INFERRED name): a copy keeping only the characters iswalnum accepts and '_' (LoadModuleIFO).
    ECString ToIdentifier() const;
    // 0x004C3970: __thiscall, the hidden result slot pushed (ret 4); the result is a copy of this string with its ASCII
    // letters lowercased (size read at +0x14).
    ECString ToLowerAscii() const;
    // 0x004C3A50: __thiscall, ret 4: writes the lowercase copy into the string passed in and returns it.
    ECString& ToLowerAscii(ECString& out) const;
    // 0x004C3800: ToLowerAscii() 0x004C3970's twin: the hidden result slot pushed (ret 4), uppercased ASCII letters.
    // The address library names it String::ToUpperAscii; the checker accepts the ECString name (dev/2026-11-24-cluster-ES2.md).
    ECString ToUpperAscii() const;
    // 0x004C38E0: ToLowerAscii(ECString&) 0x004C3A50's twin: writes the uppercase copy into the string passed in and
    // returns it (ret 4). Library name String::ToUpperAscii (accepted as above).
    ECString& ToUpperAscii(ECString& out) const;
    // 0x004C2B10: swprintf_s(buffer[0x20], L"%ld", value), then assign(buffer, length) on this; returns this (ret 4).
    // The library names it String::IntToWide (reported: the body is an ECString member).
    ECString& IntToWide(int value);
    // 0x004C2B80: the same with the (double)value and the format at 0x00AF02D4; returns this (ret 4). Library name
    // String::FloatToWide (reported).
    ECString& FloatToWide(float value);
    // the text-to-number helpers, out of line, __thiscall on the string (capacity +0x18, buffer or pointer +4):
    long WideToLongSigned() const;  // 0x004C0950
    int WideToLong() const;         // 0x004C0990: wcstoul
    float WideToFloat() const;      // 0x004C09D0
    // 0x004C3360 and 0x004C3420: __thiscall with the left operand in ecx and the result buffer pushed (callers such as
    // 0x0062A3B0); the address library lists them as free std::operator+ (reported for reconciliation, 2026-11-23).
    ECString operator+(const ECString& other) const;
    ECString operator+(const wchar_t* text) const;
    // 0x004BF350: left operand in ecx, result slot and the character pushed (ret 8) (ECLog::OpenLogFile 0x004BF3D0,
    // AIMaster::AppendCommaText 0x006705F0, CMusicThemeContent_FMOD::Restart 0x005C4060).
    ECString operator+(wchar_t ch) const;
    int FUN_004C0E80(const wchar_t* value);
    int FUN_004C0BF0(unsigned a, unsigned b, void* c, unsigned d, unsigned e);
    bool EndsWith(void* suffix, unsigned n);
    // 0x004C0F10 (INFERRED name): EndsWith 0x004C0EC0's case-insensitive sibling: false when either string is shorter
    // than count, otherwise WideEqualNoCase on the last count characters of both (ret 8).
    bool EndsWithNoCase(const ECString& suffix, unsigned count) const;
    int FUN_004C03F0(const wchar_t* chars, unsigned start, unsigned len);
    void FUN_004C3F90(unsigned int n);  // 0x004C3F90: truncates to n characters
    int Find(const wchar_t* chars, unsigned start);
    unsigned int Crc32();
    // 0x005CC6F0 (the address library: String::LowerCaseCrc32): Crc32Wide over ToLowerAscii()'s characters, inlined.
    unsigned int LowerCaseCrc32();
    void Insert(const wchar_t* value, unsigned position);
    ECString* Assign(const wchar_t* value);
    void AssignUtf8(const char*);
    std::string ToUtf8();
    // 0x004C3AE0: each wide character's low byte, no code page, into a pool char string returned by value.
    PoolCharString ToNarrow() const;
    bool StartsWith(wchar_t* s, unsigned n);
    int ReplaceFirst(ECString* from, ECString* to, int start);
    void ReplaceAll(ECString* from, ECString* to);
    // 0x004C3030: the format is a wide string. The unsigned short* form is transitional: its callers still cast their
    // literals and move to the const wchar_t* form as their files are converted.
    static void __cdecl Format(void* dest, const wchar_t* format, ...);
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
    int FUN_004C10C0(const wchar_t* chars, int n);
    int FUN_004C1120(const wchar_t* chars, int n);
    ECString CheckedSubstring(unsigned offset, unsigned count) const;
    // 0x004C3310: returns the string without the leading and trailing characters of the set (find_first_not_of 0x004C10C0,
    // find_last_not_of 0x004C1120).
    ECString Trim(const wchar_t* chars);
    bool RemoveInvalidCharacters(bool lowercase, bool addAtDot, bool addPunctuation);
    ECString(const char* text, unsigned n);
    void Assign(const char* s);
    int FUN_004C1090(void* delims, unsigned pos);
    ECString operator+(long n) const;  // 0x004C3510: *this + ECString(n, 0) (0x004C2770) through operator+(const ECString&) 0x004C3360
    // 0x004C3580 (the address library's 4564, unnamed upstream): *this + ECString(n, 0) built through the
    // (unsigned long, format) constructor 0x004C2840, then operator+(const ECString&) 0x004C3360; ret 8
    // (PortraitRenderer::Setup 0x007F3E20)
    ECString operator+(unsigned long n) const;
    void Split(void* delims, void* out);
    // 0x004C4BC0 (INFERRED name): writes the string to the stream through std::operator<< 0x004C45A0 and returns it
    // (string in ecx, the stream pushed, ret 4) (ResetWideStringStream 0x0050F440).
    std::wostream& WriteTo(std::wostream& stream) const;
    // 0x004C4BE0 (INFERRED name; ID 4594, unnamed upstream): reads the string from the stream through std::operator>>
    // 0x004C4830, empties it when the stream fails (failbit|badbit), and returns the stream (string in ecx, the stream
    // pushed, ret 4) (InputStringDataStream::ReadString 0x004EAB70).
    std::wistream& ReadFrom(std::wistream& stream);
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

// 0x004C35F0 (ECBase::operator+(const wchar_t*,const ECBase::ECString&), the address library's 4565): cdecl
// (result, text, string): an empty result for a null text, else std::operator+ 0x004C26B0 assigned into it
// (Command::GetDisplayName 0x00744A80, PortraitRenderer::Setup 0x007F3E20).
ECString operator+(const wchar_t* text, const ECString& s);
}


// Attribute<ECString> spacing proves a 0x1C-byte value with no extra fields.
typedef char ECString_size_must_be_0x1C[sizeof(ECBase::ECString) == 0x1C ? 1 : -1];

