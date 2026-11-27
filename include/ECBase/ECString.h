#pragma once
#ifndef DAO_ECBASE_ECSTRING_H
#define DAO_ECBASE_ECSTRING_H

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
    ECString& operator=(const ECString& other);                                     // 0x004C2AB0
    static wchar_t s_emptyChars[];
    BaseString& textref() { return *this; }
    const BaseString& textref() const { return *this; }
    using BaseString::find;
    using BaseString::replace;
    using BaseString::rfind;
    using BaseString::append;

    // Out-of-line append overloads proven in the exe:
    // 0x004C36A0 = append(right, 0, npos); 0x004C36C0 maps null to s_emptyChars, then append(text, length).
    ECString& append(const ECString& other);                                        // 0x004C36A0
    ECString& append(const wchar_t* text);                                          // 0x004C36C0
    ECString& append(unsigned long value);                                          // 0x004C3780
    ECString& append(long value);                                                   // 0x004C3700

    size_type find(const ECString& value, size_type offset) const;                  // 0x004C0F70
    size_type find(wchar_t ch, size_type offset) const;                             // 0x004C1000
    BaseString& replace(size_type offset, size_type count, const ECString& value);  // 0x004C2F70
    unsigned rfind(const wchar_t* text);                                            // 0x004C1030
    // Non-const so it is preferred over inherited rfind(wchar_t, size_type = npos) const on non-const strings.
    unsigned rfind(wchar_t ch);                                                     // 0x004C1070

    unsigned long long ToInt64();                                                   // 0x004C0A10
    bool EqualsNoCase(ECString* other);                                             // 0x004C0A50
    // Transitional: pointer form above stays until callers pass references.
    bool EqualsNoCase(const ECString& other);                                       // 0x004C0A50
    bool EqualsNoCase(const wchar_t* str);                                          // 0x004C0AA0
    bool PrefixEqualsNoCase(ECString* other, unsigned n);                           // 0x004C0B00
    bool EqualsNoCase(const wchar_t* s, unsigned count);                            // 0x004C0B60

    bool operator==(const ECString& other);                                         // 0x004C0DE0
    bool operator==(const wchar_t* text);                                           // 0x004C0E10
    bool operator!=(ECString* other);                                               // 0x004C0E50
    // compare(0, size, text, wcslen(text)) != 0; null text compares as empty (s_emptyChars 0x00C2BDFC)
    bool operator!=(const wchar_t* text) const;                                     // 0x004C0E80
    bool operator>(const ECString& other) const;                                    // 0x004C1240
    // Not const, like operator==: std::less<ECString> compares const operands and keeps std's inline operator<.
    bool operator<(const ECString& other);                                          // 0x00414600

    ECString ToIdentifier() const;                                                  // 0x004C3BC0
    ECString ToLowerAscii() const;                                                  // 0x004C3970
    ECString& ToLowerAscii(ECString& out) const;                                    // 0x004C3A50
    ECString ToUpperAscii() const;                                                  // 0x004C3800
    ECString& ToUpperAscii(ECString& out) const;                                    // 0x004C38E0
    ECString& IntToWide(int value);                                                 // 0x004C2B10
    ECString& FloatToWide(float value);                                             // 0x004C2B80

    long WideToLongSigned() const;                                                  // 0x004C0950
    int WideToLong() const;                                                         // 0x004C0990
    float WideToFloat() const;                                                      // 0x004C09D0

    ECString operator+(const ECString& other) const;                                // 0x004C3360
    ECString operator+(const wchar_t* text) const;                                  // 0x004C3420
    ECString operator+(wchar_t ch) const;                                           // 0x004BF350
    ECString operator+(long n) const;                                               // 0x004C3510
    ECString operator+(unsigned long n) const;                                      // 0x004C3580

    bool EndsWith(void* suffix, unsigned n);                                        // 0x004C0EC0
    bool EndsWithNoCase(const ECString& suffix, unsigned count) const;              // 0x004C0F10
    int Find(const wchar_t* chars, unsigned start);                                 // 0x004C0FB0
    unsigned int Crc32();                                                           // 0x004C1150
    unsigned int LowerCaseCrc32();                                                  // 0x005CC6F0
    void Insert(const wchar_t* value, unsigned position);                           // 0x004C25F0
    ECString* Assign(const wchar_t* value);                                         // 0x004C2AD0
    void AssignUtf8(const char*);                                                   // 0x004C2BF0
    std::string ToUtf8();                                                           // 0x004C2CC0
    // Each wide character's low byte, no code page, into a pool char string returned by value.
    PoolCharString ToNarrow() const;                                                // 0x004C3AE0
    bool StartsWith(wchar_t* s, unsigned n);                                        // 0x004C2E50
    int ReplaceFirst(ECString* from, ECString* to, int start);                      // 0x004C2FC0
    void ReplaceAll(ECString* from, ECString* to);                                  // 0x004C3000
    // Transitional: unsigned short* form stays until callers drop literal casts.
    static void __cdecl Format(void* dest, const wchar_t* format, ...);             // 0x004C3030
    static void __cdecl Format(void* dest, unsigned short* format, ...);            // 0x004C3030

    // Folded with PoolString's default ctor (0x004C0D90), copy ctor (0x004C2510), and dtor (0x004C0DB0).
    __declspec(noalias) ~ECString();
    ECString();
    ECString(const ECString& other);
    ECString(const wchar_t* text);                                                  // 0x004C2480
    ECString(const wchar_t* text, unsigned count);                                  // 0x004C2540
    explicit ECString(const BaseString& text) : BaseString(text) {}
    ECString(const char* text);                                                     // 0x004C4140
    ECString(const char* text, unsigned n);                                         // 0x004C42B0
    // Converting constructors (empties this, formats value with format or default format when null).
    ECString(long value, const wchar_t* format);                                    // 0x004C2770
    ECString(unsigned long value, const wchar_t* format);                           // 0x004C2840
    ECString(float value, const wchar_t* format);                                   // 0x004C2910
    ECString(double value, const wchar_t* format);                                  // 0x004C29E0

    ECString Left(unsigned n);                                                      // 0x004C30F0
    ECString Right(unsigned n);                                                     // 0x004C31A0
    ECString CheckedSubstring(unsigned offset, unsigned count) const;               // 0x004C3250
    ECString Trim(const wchar_t* chars);                                            // 0x004C3310
    bool RemoveInvalidCharacters(bool lowercase, bool addAtDot, bool addPunctuation); // 0x004C3CF0
    void Assign(const char* s);                                                     // 0x004C4430
    void Split(void* delims, void* out);                                            // 0x004C4C20
    std::wostream& WriteTo(std::wostream& stream) const;                            // 0x004C4BC0
    std::wistream& ReadFrom(std::wistream& stream);                                 // 0x004C4BE0

    __forceinline unsigned GetLength() const { return (unsigned)length(); }
    __forceinline wchar_t CharAt(unsigned i) const {
        if (i > GetLength()) return 0;
        return (*this)[i];
    }
    wchar_t& _Ptr_at_clamped(unsigned int offset);                                  // 0x00403E00
    static int __stdcall HasExtensionOfThree(const ECString* self);                 // 0x004CA910
    static void __cdecl AssignInt(int, ECString*);                                  // 0x006BF9F0
};

ECString operator+(const wchar_t* text, const ECString& s);                         // 0x004C35F0
}

namespace std {
// Out-of-line PoolString 2-arg find_*_of COMDATs in DAOrigins.exe (IDs 4510..4513):
// 0x004C1090 find_first_of, 0x004C10C0 find_first_not_of, 0x004C10F0 find_last_of, 0x004C1120 find_last_not_of.
template<> basic_string<wchar_t, char_traits<wchar_t>, ECMemory::StringAllocator<wchar_t> >::size_type basic_string<wchar_t, char_traits<wchar_t>, ECMemory::StringAllocator<wchar_t> >::find_first_of(const wchar_t*, size_type) const;
template<> basic_string<wchar_t, char_traits<wchar_t>, ECMemory::StringAllocator<wchar_t> >::size_type basic_string<wchar_t, char_traits<wchar_t>, ECMemory::StringAllocator<wchar_t> >::find_first_not_of(const wchar_t*, size_type) const;
template<> basic_string<wchar_t, char_traits<wchar_t>, ECMemory::StringAllocator<wchar_t> >::size_type basic_string<wchar_t, char_traits<wchar_t>, ECMemory::StringAllocator<wchar_t> >::find_last_of(const wchar_t*, size_type) const;
template<> basic_string<wchar_t, char_traits<wchar_t>, ECMemory::StringAllocator<wchar_t> >::size_type basic_string<wchar_t, char_traits<wchar_t>, ECMemory::StringAllocator<wchar_t> >::find_last_not_of(const wchar_t*, size_type) const;
}


// Attribute<ECString> spacing proves a 0x1C-byte value with no extra fields.
typedef char ECString_size_must_be_0x1C[sizeof(ECBase::ECString) == 0x1C ? 1 : -1];
#endif // DAO_ECBASE_ECSTRING_H
