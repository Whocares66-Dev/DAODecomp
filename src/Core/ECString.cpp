#include <xlocale>
namespace std { template<> const ctype<wchar_t>& use_facet<ctype<wchar_t> >(const locale&); }
#include "../../include/ECBase/ECString.h"

#include <windows.h>
#include <stdarg.h>
#include <sstream>
#include <vector>

#pragma intrinsic(wcslen)

__declspec(noinline) ECBase::ECString::ECString() {}
ECBase::ECString::~ECString() {}

// From src/Core/0x004C0A10_ECBase_ECString_ToInt64.cpp
// FUNCTION: 0x004C0A10
unsigned long long ECBase::ECString::ToInt64()
{
    wchar_t* end = _Myptr() + _Mysize;
    wchar_t* s = _Myptr();
    return _wcstoui64(s, &end, 0);
}

// From src/Core/0x004C0A50_ECBase_ECString_EqualsNoCase.cpp
// FUNCTION: 0x004C0A50
bool ECBase::ECString::EqualsNoCase(ECString* other)
{
    unsigned n = size();
    if (n != (unsigned)other->size())
        return false;
    const wchar_t* b = other->c_str();
    const wchar_t* a = c_str();
    return WideEqualNoCase(a, b, n);
}

// From src/Core/0x004C0AA0_ECBase_ECString_EqualsNoCase.cpp
// FUNCTION: 0x004C0AA0
bool ECBase::ECString::EqualsNoCase(const wchar_t* str)
{
    if (str == 0)
        str = s_emptyChars;
    if (size() != wcslen(str))
        return false;
    return WideEqualNoCase(c_str(), str, size());
}

// From src/Core/0x004C0B00_ECBase_ECString_PrefixEqualsNoCase.cpp
// FUNCTION: 0x004C0B00
bool ECBase::ECString::PrefixEqualsNoCase(ECString* other, unsigned n)
{
    unsigned len = size();
    if (len < n) {
        if (len == (unsigned)other->size())
            n = len;
        else
            return false;
    } else {
        if ((unsigned)other->size() < n)
            return false;
    }
    const wchar_t* b = other->c_str();
    const wchar_t* a = c_str();
    return WideEqualNoCase(a, b, n);
}

// From src/Core/0x004C0B60_ECBase_ECString_EqualsNoCase_constwchar_t_unsignedint.cpp
// FUNCTION: 0x004C0B60
bool ECBase::ECString::EqualsNoCase(const wchar_t* s, unsigned count)
{
 if (!s) s = s_emptyChars;
 unsigned len = size();
 unsigned n = count;

 if (len < n) {
   if (len == wcslen(s)) n = len; else return false;

 } else {
   if (wcslen(s) < n) return false;

 }
 const wchar_t* a = c_str();
 return WideEqualNoCase(a, s, n);
}

// From src/Core/0x004C0DE0_ECBase_ECString_operator.cpp
// FUNCTION: 0x004C0DE0
bool ECBase::ECString::operator==(const ECString& other)
{
    unsigned n = other._Mysize;
    const wchar_t* s = other.c_str();
    int r = compare(0, _Mysize, s, n);
    return r == 0;
}

// From src/Core/0x004C0E10_ECBase_ECString_operator.cpp
// FUNCTION: 0x004C0E10
bool ECBase::ECString::operator==(const wchar_t* text) {
    if (!text) text = s_emptyChars;
    return compare(0, _Mysize, text, wcslen(text)) == 0;
}

// From src/Core/0x004C0E50_ECBase_ECString_operator.cpp
// FUNCTION: 0x004C0E50
bool ECBase::ECString::operator!=(ECString* other)
{
    unsigned n = other->_Mysize;
    const wchar_t* s = other->c_str();
    return compare(0, _Mysize, s, n) != 0;
}

// From src/Core/0x004C0EC0_ECBase_ECString_EndsWith.cpp
// FUNCTION: 0x004C0EC0
bool ECBase::ECString::EndsWith(void* suffix, unsigned n)
{
    ECString* s = (ECString*)suffix;
    unsigned len = (unsigned)size();
    if (len < n) {
        if (len == (unsigned)s->size())
            n = len;
        else
            return false;
    } else {
        if ((unsigned)s->size() < n)
            return false;
    }
    return FUN_004C0BF0(len - n, n, suffix, (unsigned)s->size() - n, n) == 0;
}

// From src/Core/0x004C0FB0_ECBase_ECString_Find.cpp
// FUNCTION: 0x004C0FB0
int ECBase::ECString::Find(const wchar_t* chars, unsigned start)
{
    if (!chars) chars = s_emptyChars;
    if (start > (unsigned)size()) return -1;
    return FUN_004C03F0(chars, start, wcslen(chars));
}

// From src/Core/0x004C1150_ECBase_ECString_Crc32.cpp
// FUNCTION: 0x004C1150
unsigned int ECBase::ECString::Crc32()
{
return Crc32Wide((void*)c_str(), size());
}

// From src/Core/0x004C25F0_ECBase_ECString_Insert.cpp
// FUNCTION: 0x004C25F0
void ECBase::ECString::Insert(const wchar_t* value, unsigned position)
{
    if (!value) value = s_emptyChars;
    if (position <= size())
        insert(position, value, wcslen(value));
}

// From src/Core/0x004C2AD0_ECBase_ECString_Assign.cpp
// FUNCTION: 0x004C2AD0
ECBase::ECString* ECBase::ECString::Assign(const wchar_t* value)
{
    if (value == 0) {
        value = s_emptyChars;
    }
    assign(value, wcslen(value));
    return this;
}

// From src/Core/0x004C2BF0_ECBase_ECString_AssignUtf8.cpp
// FUNCTION: 0x004C2BF0
void ECBase::ECString::AssignUtf8(const char* s) {
 erase(0, -1);
 if (s && *s) {
  int len = (int)strlen(s);
  if (len > 0) {
   int count = MultiByteToWideChar(65001, 0, s, len, 0, 0);
   if (count > 0) {
    wchar_t* buf = new wchar_t[count + 1];
    if (buf) {
     wmemset(buf, 0, count + 1);
     if (MultiByteToWideChar(65001, 0, s, len, buf, count) > 0) assign(buf);
     delete[] buf;
    }
   }
  }
 }
}

// From src/Core/0x004C2CC0_ECBase_ECString_ToUtf8.cpp
// FUNCTION: 0x004C2CC0
std::string ECBase::ECString::ToUtf8()
{
    int count = 0;
    std::string tmp;
    tmp.erase(0, 0xffffffffu);
    const wchar_t* s = c_str();
    if (s[0] != 0) {
        count = size();
        if (count > 0) {
            int len = WideCharToMultiByte(0xfde9, 0, c_str(), count, NULL, 0, NULL, NULL);
            if (len > 0) {
                char* buf = (char*)operator_new(len + 1);
                if (buf != 0) {
                    memset(buf, 0, len + 1);
                    s = c_str();
                    len = WideCharToMultiByte(0xfde9, 0, s, count, buf, len, NULL, NULL);
                    if (len > 0)
                        tmp.assign(buf);
                    operator_delete(buf);
                }
            }
        }
    }
    return std::string(tmp.c_str());
}

// From src/Core/0x004C2E50_ECBase_ECString_StartsWith.cpp
// FUNCTION: 0x004C2E50
bool ECBase::ECString::StartsWith(wchar_t* s, unsigned n)
{
    if (!s) s = s_emptyChars;
    wchar_t* str = s;
    unsigned length = size();
    if (length < n) {
        if (length == wcslen(str)) n = length;
        else return false;
    } else {
        if (wcslen(str) < n) return false;
    }
    return compare(0, n, BaseString(str), 0, n) == 0;
}


#pragma intrinsic(wcslen)
#pragma inline_depth(0)
// From src/Core/0x004C2FC0_ECBase_ECString_ReplaceFirst.cpp
// FUNCTION: 0x004C2FC0
int ECBase::ECString::ReplaceFirst(ECString* from, ECString* to, int start)
{
    int r = find(*from, start);
    if (r != -1) {
        replace(r, from->_Mysize, *to);
        return r;
    }
    return -1;
}


#pragma inline_depth(8)
// From src/Core/0x004C3000_ECBase_ECString_ReplaceAll.cpp
// FUNCTION: 0x004C3000
void ECBase::ECString::ReplaceAll(ECString* from, ECString* to)
{
    int start = 0;
    int r;
    do {
        r = ReplaceFirst(from, to, start);
        if (r != -1)
            start = to->size() + r;
    } while (r != -1);
}

// From src/Core/0x004C3030_ECBase_ECString_Format.cpp
// FUNCTION: 0x004C3030
void __cdecl ECBase::ECString::Format(void* dest, unsigned short* format, ...)
{
    wchar_t buf[1024];
    ECString* self = (ECString*)dest;
    va_list args;
    va_start(args, format);
    unsigned count = 0x400;
    wchar_t* out = buf;
    int n = _vscwprintf((const wchar_t*)format, args);
    if (n > 0x3ff) {
        count = n + 1;
        out = new wchar_t[count];
    }
    int r = _vswprintf_c_l(out, count, (const wchar_t*)format, 0, args);
    if (r >= 0) {
        self->Assign(out);
        if (out != buf)
            operator_delete(out);
    }
}

#pragma strict_gs_check(on)
// From src/Core/0x004C30F0_ECBase_ECString_Left.cpp
// FUNCTION: 0x004C30F0
ECBase::ECString ECBase::ECString::Left(unsigned n) {
    ECString result;
    unsigned count = length();
    if (n < count)
        count = n;
    result.assign(static_cast<const BaseString&>(*this).substr(0, count), 0, ~0u);
    return result;
}


// From src/Core/0x004C31A0_ECBase_ECString_Right.cpp
// FUNCTION: 0x004C31A0
ECBase::ECString ECBase::ECString::Right(unsigned n)
{
    ECString result;

    unsigned len = size();
    if (n >= len)
        n = len;
    result.assign(static_cast<const BaseString&>(*this).substr(len - n, 0xffffffff), 0, 0xffffffff);
    return result;
}


#pragma strict_gs_check(off)
// From src/Core/0x004C3310_ECBase_ECString_Trim.cpp
// FUNCTION: 0x004C3310
ECBase::ECString ECBase::ECString::Trim(void* chars)
{

    unsigned first = FUN_004C10C0(chars, 0);
    unsigned last = FUN_004C1120(chars, -1);
    int count = 1 - (int)first;
    count += (int)last;
    return CheckedSubstring(first, count);
}


// From src/Core/0x004C3CF0_ECBase_ECString_RemoveInvalidCharacters.cpp
// FUNCTION: 0x004C3CF0
bool ECBase::ECString::RemoveInvalidCharacters(bool lowercase, bool addAtDot, bool addPunctuation)
{
    bool removed = false;
    if (size() == 0)
        return false;
    unsigned n = size();
    wchar_t allowed[128];
    if (lowercase)
        wcscpy(allowed, L"abcdefghijklmnopqrstuvwxyz0123456789'_-");
    else
        wcscpy(allowed, L"ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz0123456789");
    if (addAtDot)
        wcscat(allowed, L"@.");
    if (addPunctuation)
        wcscat(allowed, L".',_- ");
    for (unsigned i = 0; i < n; ++i) {
        if (lowercase && textref()[i] >= L'A' && textref()[i] <= L'Z')
            textref()[i] = textref()[i] + L' ';
        if (!wcschr(allowed, textref()[i])) {
            for (unsigned j = i; j < n; ++j)
                textref()[j] = textref()[j + 1];
            --i;
            --n;
            removed = true;
        }
    }
    if (removed)
        resize(n);
    return removed;
}

// From src/Core/0x004C42B0_ECBase_ECString_ECString.cpp
// FUNCTION: 0x004C42B0
ECBase::ECString::ECString(const char* text, unsigned n) : BaseString(allocator_type()) {
    if (text && *text) {
        unsigned count = n;
        for (unsigned i = 0; i < n; ++i) { if (!text[i]) { count = i; break; } }
        std::string value(text, count);
        assign(value.begin(), value.end());
    }
}

// From src/Core/0x004C4430_ECBase_ECString_Assign_constchar.cpp
// FUNCTION: 0x004C4430
void ECBase::ECString::Assign(const char* s)
{
    if (!s || !*s) {
        erase();
        return;
    }
    std::string tmp(s);
    assign(tmp.begin(), tmp.end());
}

#pragma inline_depth(0)
// From src/Core/0x004C4C20_ECBase_ECString_Split.cpp
// FUNCTION: 0x004C4C20
void ECBase::ECString::Split(void* delims, void* out)
{
    std::vector<ECString>* o = static_cast<std::vector<ECString>*>(out);
    unsigned start = 0;
    int found = FUN_004C1090(delims, 0);
    while (found != -1) {
        if (start < (unsigned)found) {
            o->push_back(CheckedSubstring(static_cast<int>(start), found - static_cast<int>(start)));
        }
        start = found + 1;
        found = FUN_004C1090(delims, start);
    }
    if (start < _Mysize) {
        o->push_back(CheckedSubstring(static_cast<int>(start), -1));
    }
}


#pragma inline_depth(8)
// From src/Core/0x004CA910_ECBase_ECString_HasExtensionOfThree.cpp
// FUNCTION: 0x004CA910
int __stdcall ECBase::ECString::HasExtensionOfThree(const ECString* self) {
    if (self->GetLength() > 4) {
        unsigned idx = self->GetLength() - 4;
        if (self->CharAt(idx) == L'.') return 1;
    }
    return 0;
}

// From src/Core/0x006BF9F0_ECBase_ECString_AssignInt.cpp
// FUNCTION: 0x006BF9F0
void __cdecl ECBase::ECString::AssignInt(int value, ECString* out) {
    std::wstringstream stream;
    stream << (unsigned __int64)(__int64)value;
    out->Assign(stream.str().c_str());
}

// FUNCTION: 0x00403880 std::basic_ostream<wchar_t,std::char_traits<wchar_t> >::`scalar deleting destructor'
// FUNCTION: 0x004064F0 std::basic_stringstream<wchar_t,std::char_traits<wchar_t>,std::allocator<wchar_t> >::`scalar deleting destructor'
// FUNCTION: 0x004E12F0 std::basic_ios<wchar_t,std::char_traits<wchar_t> >::`scalar deleting destructor'

// The checked substring at 0x004C3250 returns an empty string for an invalid offset.
ECBase::ECString ECBase::ECString::CheckedSubstring(unsigned offset, unsigned count) const
{
    ECString result;
    if (offset <= size()) {
        if (count > size() - offset)
            count = size() - offset;
        result.assign(BaseString::substr(offset, count), 0, BaseString::npos);
    }
    return result;
}

// The replacement at 0x004C2F70 reads the replacement text through its terminator.
ECBase::PoolString& ECBase::ECString::replace(size_type offset, size_type count, const ECString& value)
{
    return BaseString::replace(offset, count, value.c_str());
}
