// No project PCH here: inline functions from a precompiled header are listed after this unit's own functions
// and defer every caller by a pass; the exe's order has them at their definitions (dev/compiler_tips.md,
// "Function emission order inside an object").
#include <xlocale>
#include "ECBase/ECString.h"
#include <windows.h>
#include <stdarg.h>
#include <stdio.h>
#include <stdlib.h>
#include <sstream>
#include <vector>

__declspec(noinline) inline ECBase::ECString::~ECString()
{
}

// The CRT's inline wide-character comparison (wchar.h), emitted out of line by the string comparisons above.
// FUNCTION: 0x00413800 wmemcmp

// The CRT's counted swprintf (<swprintf.inl>), a static copy in each unit: the ECBase::ECString number
// constructors call it; the exe keeps this unit's copy.
// FUNCTION: 0x004C0330 swprintf

// Delimiter and console-key constants stored in ECString.obj's .rdata (GOG 0x00AF02B8..0x00AF02C3, 12 B),
// immediately before L"%ld" (0x00AF02C4).
extern const wchar_t g_consoleLineBreak[] = L"[";
extern const wchar_t g_consolePromptDelim[] = L"]";
extern const unsigned short DAT_00AF02C0 = 0x60;

// FUNCTION: 0x004C0350
bool WideEqualNoCase(const wchar_t *a, const wchar_t *b, unsigned count)
{
    unsigned i = 0;
    if (count > 0)
    {
        const wchar_t *pb = b;
        int off = (int)a - (int)pb;
        do
        {
            wchar_t ca = *(const wchar_t *)((unsigned)pb + off);
            wchar_t cb = pb[0];
            if (ca != cb)
            {
                if ((unsigned short)(ca - 0x41) <= 0x19)
                {
                    ca = ca + 0x20;
                }
                if ((unsigned short)(cb - 0x41) <= 0x19)
                {
                    cb = cb + 0x20;
                }
                if (ca != cb)
                {
                    return false;
                }
            }
            ++i;
            ++pb;
        } while (i < count);
    }
    return true;
}

// From src/Core/0x004C0950_ECBase_ECString_WideToLongSigned.cpp
// FUNCTION: 0x004C0950
long ECBase::ECString::WideToLongSigned() const
{
    wchar_t *end = (wchar_t *)(c_str() + size());
    return wcstol(c_str(), &end, 0);
}

// From src/Core/0x004C0990_ECBase_ECString_WideToLong.cpp
// FUNCTION: 0x004C0990
int ECBase::ECString::WideToLong() const
{
    wchar_t *end = (wchar_t *)(c_str() + size());
    return (int)wcstoul(c_str(), &end, 0);
}

// From src/Core/0x004C09D0_ECBase_ECString_WideToFloat.cpp
// FUNCTION: 0x004C09D0
float ECBase::ECString::WideToFloat() const
{
    wchar_t *end = (wchar_t *)(c_str() + size());
    return (float)wcstod(c_str(), &end);
}

// From src/Core/0x004C0A10_ECBase_ECString_ToInt64.cpp
// FUNCTION: 0x004C0A10
unsigned long long ECBase::ECString::ToInt64()
{
    wchar_t *end = (wchar_t *)(c_str() + size());
    return _wcstoui64(c_str(), &end, 0);
}

// From src/Core/0x004C0A50_ECBase_ECString_EqualsNoCase.cpp
// FUNCTION: 0x004C0A50
bool ECBase::ECString::EqualsNoCase(const ECString &other) const
{
    unsigned n = size();
    if (n != (unsigned)other.size())
        return false;
    const wchar_t *b = other.c_str();
    const wchar_t *a = c_str();
    return WideEqualNoCase(a, b, n);
}

// From src/Core/0x004C0AA0_ECBase_ECString_EqualsNoCase.cpp
// FUNCTION: 0x004C0AA0
bool ECBase::ECString::EqualsNoCase(const wchar_t *str) const
{
    if (str == 0)
        str = s_emptyChars;
    if (size() != wcslen(str))
        return false;
    return WideEqualNoCase(c_str(), str, size());
}

// From src/Core/0x004C0B00_ECBase_ECString_PrefixEqualsNoCase.cpp
// FUNCTION: 0x004C0B00
bool ECBase::ECString::PrefixEqualsNoCase(ECString *other, unsigned n)
{
    unsigned len = size();
    if (len < n)
    {
        if (len == (unsigned)other->size())
            n = len;
        else
            return false;
    }
    else
    {
        if ((unsigned)other->size() < n)
            return false;
    }
    const wchar_t *b = other->c_str();
    const wchar_t *a = c_str();
    return WideEqualNoCase(a, b, n);
}

// From
// src/Core/0x004C0B60_ECBase_ECString_EqualsNoCase_constwchar_t_unsignedint.cpp
// FUNCTION: 0x004C0B60
bool ECBase::ECString::EqualsNoCase(const wchar_t *s, unsigned count) const
{
    if (!s)
        s = s_emptyChars;
    unsigned len = size();
    unsigned n = count;

    if (len < n)
    {
        if (len == wcslen(s))
            n = len;
        else
            return false;
    }
    else
    {
        if (wcslen(s) < n)
            return false;
    }
    const wchar_t *a = c_str();
    return WideEqualNoCase(a, s, n);
}

// FUNCTION: 0x004C0D90
__declspec(noinline) ECBase::ECString::ECString()
{
}

// From src/Core/0x004C0DE0_ECBase_ECString_operator.cpp
// FUNCTION: 0x004C0DE0
bool ECBase::ECString::operator==(const ECString &other)
{
    unsigned n = other._Mysize;
    const wchar_t *s = other.c_str();
    int r = compare(0, _Mysize, s, n);
    return r == 0;
}

// From src/Core/0x004C0E10_ECBase_ECString_operator.cpp
// FUNCTION: 0x004C0E10
bool ECBase::ECString::operator==(const wchar_t *text)
{
    if (!text)
        text = s_emptyChars;
    return compare(0, _Mysize, text, wcslen(text)) == 0;
}

// From src/Core/0x004C0E50_ECBase_ECString_operator.cpp
// FUNCTION: 0x004C0E50
bool ECBase::ECString::operator!=(ECString *other)
{
    unsigned n = other->_Mysize;
    const wchar_t *s = other->c_str();
    return compare(0, _Mysize, s, n) != 0;
}

// FUNCTION: 0x004C0E80
bool ECBase::ECString::operator!=(const wchar_t *text) const
{
    if (!text)
        text = s_emptyChars;
    return compare(0, _Mysize, text, wcslen(text)) != 0;
}

#pragma inline_depth(0)
// From src/Core/0x004C0EC0_ECBase_ECString_EndsWith.cpp
// FUNCTION: 0x004C0EC0
bool ECBase::ECString::EndsWith(void *suffix, unsigned n)
{
    ECString *s = (ECString *)suffix;
    unsigned len = (unsigned)_Mysize;
    if (len < n)
    {
        if (len == (unsigned)s->_Mysize)
            n = len;
        else
            return false;
    }
    else
    {
        if ((unsigned)s->_Mysize < n)
            return false;
    }
    return BaseString::compare(len - n, n, *s, (unsigned)s->_Mysize - n, n) == 0;
}

#pragma inline_depth(8)
// From src/Core/0x004C0F10_ECBase_ECString_EndsWithNoCase.cpp
// FUNCTION: 0x004C0F10
bool ECBase::ECString::EndsWithNoCase(const ECString &suffix, unsigned count) const
{
    const unsigned thisLength = size();
    if (thisLength < count)
    {
        if (thisLength == suffix.size())
            count = thisLength;
        else
            return false;
    }
    else if (suffix.size() < count)
    {
        return false;
    }

    return WideEqualNoCase(c_str() + (size() - count), suffix.c_str() + (suffix.size() - count), count);
}

#pragma inline_depth()
// FUNCTION: 0x004C0F70
ECBase::ECString::size_type ECBase::ECString::find(const ECString &value, size_type offset) const
{
    if (offset > _Mysize)
        return (size_type)-1;
    size_type n = value._Mysize;
    return BaseString::find(value.c_str(), offset, n);
}

#pragma inline_depth(0)
// From src/Core/0x004C0FB0_ECBase_ECString_Find.cpp
// FUNCTION: 0x004C0FB0
int ECBase::ECString::Find(const wchar_t *chars, unsigned start)
{
    if (!chars)
        chars = s_emptyChars;
    if (start > (unsigned)_Mysize)
        return -1;
    return (int)BaseString::find(chars, start, wcslen(chars));
}

#pragma inline_depth()
// FUNCTION: 0x004C1000
ECBase::ECString::size_type ECBase::ECString::find(wchar_t ch, size_type offset) const
{
    if (offset > _Mysize)
        return (size_type)-1;
    return BaseString::find(ch, offset);
}

// FUNCTION: 0x004C1030
unsigned ECBase::ECString::rfind(const wchar_t *text)
{
    if (!text)
        text = s_emptyChars;
    return BaseString::rfind(text, (size_type)-1, wcslen(text));
}

// FUNCTION: 0x004C1070
unsigned ECBase::ECString::rfind(wchar_t ch)
{
    return BaseString::rfind(ch, (size_type)-1);
}

// FUNCTION: 0x004C1090
ECBase::ECString::size_type ECBase::ECString::find_first_of(const wchar_t *chars, size_type offset) const
{
    return BaseString::find_first_of(chars, offset, traits_type::length(chars));
}

// FUNCTION: 0x004C10C0
ECBase::ECString::size_type ECBase::ECString::find_first_not_of(const wchar_t *chars, size_type offset) const
{
    return BaseString::find_first_not_of(chars, offset, traits_type::length(chars));
}

// FUNCTION: 0x004C10F0
ECBase::ECString::size_type ECBase::ECString::find_last_of(const wchar_t *chars, size_type offset) const
{
    return BaseString::find_last_of(chars, offset, traits_type::length(chars));
}

// FUNCTION: 0x004C1120
ECBase::ECString::size_type ECBase::ECString::find_last_not_of(const wchar_t *chars, size_type offset) const
{
    return BaseString::find_last_not_of(chars, offset, traits_type::length(chars));
}

#pragma inline_depth(8)
// From src/Core/0x004C1150_ECBase_ECString_Crc32.cpp
// FUNCTION: 0x004C1150
unsigned int ECBase::ECString::Crc32()
{
    return Crc32Wide((void *)c_str(), size());
}

#pragma inline_depth()
// FUNCTION: 0x004C1240
bool ECBase::ECString::operator>(const ECString &other) const
{
    unsigned n = _Mysize;
    const wchar_t *s = c_str();
    return other.compare(0, other._Mysize, s, n) < 0;
}

#pragma inline_depth(8)
// FUNCTION: 0x004C2480
ECBase::ECString::ECString(const wchar_t *text)
{
    if (!text)
        text = s_emptyChars;
    assign(text, wcslen(text));
}

#pragma inline_depth()
// FUNCTION: 0x004C2510
__declspec(noinline) ECBase::ECString::ECString(const ECString &other) : BaseString(other)
{
}

#pragma inline_depth(8)
// From
// src/Core/0x004C2540_ECBase_ECString_ECString_constwchar_t_unsignedint.cpp
// FUNCTION: 0x004C2540
ECBase::ECString::ECString(const wchar_t *text, unsigned count)
{
    if (!text)
        text = s_emptyChars;
    for (unsigned i = 0; i < count; ++i)
    {
        if (!text[i])
        {
            count = i;
            break;
        }
    }
    assign(text, count);
}

// FUNCTION: 0x004C25D0
void ECBase::ECString::Insert(const ECString &value, unsigned position)
{
    if (position <= size())
        insert(position, value, 0, npos);
}

// From src/Core/0x004C25F0_ECBase_ECString_Insert.cpp
// FUNCTION: 0x004C25F0
void ECBase::ECString::Insert(const wchar_t *value, unsigned position)
{
    if (!value)
        value = s_emptyChars;
    if (position <= size())
        insert(position, value, wcslen(value));
}

// From src/Core/0x004C2770_ECBase_ECString_ECString_long_constwchar_t.cpp
// FUNCTION: 0x004C2770
ECBase::ECString::ECString(long value, const wchar_t *format)
{
    wchar_t buf[32];
    if (format != 0)
        swprintf(buf, 31, format, value);
    else
        swprintf(buf, 31, L"%ld", value);
    assign(buf, wcslen(buf));
}

// From
// src/Core/0x004C2840_ECBase_ECString_ECString_unsignedlong_constwchar_t.cpp
// FUNCTION: 0x004C2840
ECBase::ECString::ECString(unsigned long value, const wchar_t *format)
{
    wchar_t buf[32];
    if (format != 0)
        swprintf(buf, 31, format, value);
    else
        swprintf(buf, 31, L"%lu", value);
    assign(buf, wcslen(buf));
}

// From src/Core/0x004C2910_ECBase_ECString_ECString_float_constwchar_t.cpp
// FUNCTION: 0x004C2910
ECBase::ECString::ECString(float value, const wchar_t *format)
{
    wchar_t buf[32];
    if (format != 0)
        swprintf(buf, 31, format, (double)value);
    else
        swprintf(buf, 31, L"%f", (double)value);
    assign(buf, wcslen(buf));
}

// From src/Core/0x004C29E0_ECBase_ECString_ECString_double_constwchar_t.cpp
// FUNCTION: 0x004C29E0
ECBase::ECString::ECString(double value, const wchar_t *format)
{
    wchar_t buf[32];
    if (format != 0)
        swprintf(buf, 31, format, value);
    else
        swprintf(buf, 31, L"%f", value);
    assign(buf, wcslen(buf));
}

// FUNCTION: 0x004C2AB0
ECBase::ECString &ECBase::ECString::operator=(const ECString &other)
{
    BaseString::assign(other, 0, (size_type)-1);
    return *this;
}

// From src/Core/0x004C2AD0_ECBase_ECString_Assign.cpp
// FUNCTION: 0x004C2AD0
ECBase::ECString *ECBase::ECString::Assign(const wchar_t *value)
{
    if (value == 0)
    {
        value = s_emptyChars;
    }
    assign(value, wcslen(value));
    return this;
}

// From src/Core/0x004C2B10_ECBase_ECString_IntToWide.cpp
// FUNCTION: 0x004C2B10
ECBase::ECString &ECBase::ECString::IntToWide(int value)
{
    wchar_t buf[32];
    swprintf(buf, 31, L"%ld", value);
    assign(buf, wcslen(buf));
    return *this;
}

// From src/Core/0x004C2B80_ECBase_ECString_FloatToWide.cpp
// FUNCTION: 0x004C2B80
ECBase::ECString &ECBase::ECString::FloatToWide(float value)
{
    wchar_t buf[32];
    swprintf(buf, 31, L"%f", (double)value);
    assign(buf, wcslen(buf));
    return *this;
}

// From src/Core/0x004C2BF0_ECBase_ECString_AssignUtf8.cpp
// FUNCTION: 0x004C2BF0
void ECBase::ECString::AssignUtf8(const char *s)
{
    erase(0, -1);
    if (s && *s)
    {
        int len = (int)strlen(s);
        if (len > 0)
        {
            int count = MultiByteToWideChar(65001, 0, s, len, 0, 0);
            if (count > 0)
            {
                wchar_t *buf = new wchar_t[count + 1];
                if (buf)
                {
                    wmemset(buf, 0, count + 1);
                    if (MultiByteToWideChar(65001, 0, s, len, buf, count) > 0)
                        assign(buf);
                    delete[] buf;
                }
            }
        }
    }
}

// From src/Core/0x004C2CC0_ECBase_ECString_ToUtf8.cpp
// FUNCTION: 0x004C2CC0
ECBase::PoolCharString ECBase::ECString::ToUtf8()
{
    int count = 0;
    PoolCharString tmp;
    tmp.erase(0, 0xffffffffu);
    const wchar_t *s = c_str();
    if (s[0] != 0)
    {
        count = size();
        if (count > 0)
        {
            int len = WideCharToMultiByte(0xfde9, 0, c_str(), count, NULL, 0, NULL, NULL);
            if (len > 0)
            {
                char *buf = (char *)::operator new(len + 1);
                if (buf != 0)
                {
                    memset(buf, 0, len + 1);
                    s = c_str();
                    len = WideCharToMultiByte(0xfde9, 0, s, count, buf, len, NULL, NULL);
                    if (len > 0)
                        tmp.assign(buf);
                    ::operator delete(buf);
                }
            }
        }
    }
    return PoolCharString(tmp.c_str());
}

// From src/Core/0x004C2E50_ECBase_ECString_StartsWith.cpp
// FUNCTION: 0x004C2E50
bool ECBase::ECString::StartsWith(wchar_t *s, unsigned n)
{
    if (!s)
        s = s_emptyChars;
    wchar_t *str = s;
    unsigned length = size();
    if (length < n)
    {
        if (length == wcslen(str))
            n = length;
        else
            return false;
    }
    else
    {
        if (wcslen(str) < n)
            return false;
    }
    return compare(0, n, BaseString(str), 0, n) == 0;
}

// The replacement at 0x004C2F70 reads the replacement text through its
// terminator.
// FUNCTION: 0x004C2F70
ECBase::PoolString &ECBase::ECString::replace(size_type offset, size_type count, const ECString &value)
{
    return BaseString::replace(offset, count, value.c_str());
}

#pragma inline_depth(0)
#pragma intrinsic(wcslen)

// From src/Core/0x004C2FC0_ECBase_ECString_ReplaceFirst.cpp
// FUNCTION: 0x004C2FC0
int ECBase::ECString::ReplaceFirst(ECString *from, ECString *to, int start)
{
    int r = find(*from, start);
    if (r != -1)
    {
        replace(r, from->_Mysize, *to);
        return r;
    }
    return -1;
}

#pragma inline_depth(8)
// From src/Core/0x004C3000_ECBase_ECString_ReplaceAll.cpp
// FUNCTION: 0x004C3000
void ECBase::ECString::ReplaceAll(ECString *from, ECString *to)
{
    int start = 0;
    int r;
    do
    {
        r = ReplaceFirst(from, to, start);
        if (r != -1)
            start = to->size() + r;
    } while (r != -1);
}

// From src/Core/0x004C3030_ECBase_ECString_Format.cpp
// FUNCTION: 0x004C3030
void __cdecl ECBase::ECString::Format(void *dest, const wchar_t *format, ...)
{
    wchar_t buf[1024];
    ECString *self = (ECString *)dest;
    va_list args;
    va_start(args, format);
    unsigned count = 0x400;
    wchar_t *out = buf;
    int n = _vscwprintf(format, args);
    if (n > 0x3ff)
    {
        count = n + 1;
        out = new wchar_t[count];
    }
    int r = _vswprintf_c_l(out, count, format, 0, args);
    if (r >= 0)
    {
        self->Assign(out);
        if (out != buf)
            ::operator delete(out);
    }
}

// From src/Core/0x004C30F0_ECBase_ECString_Left.cpp
// FUNCTION: 0x004C30F0
ECBase::ECString ECBase::ECString::Left(unsigned n)
{
    ECString result;
    unsigned count = length();
    if (n < count)
        count = n;
    result.assign(static_cast<const BaseString &>(*this).substr(0, count), 0, ~0u);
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
    result.assign(static_cast<const BaseString &>(*this).substr(len - n, 0xffffffff), 0, 0xffffffff);
    return result;
}

// The checked substring at 0x004C3250 returns an empty string for an invalid
// offset.
// FUNCTION: 0x004C3250
ECBase::ECString ECBase::ECString::CheckedSubstring(unsigned offset, unsigned count) const
{
    ECString result;
    if (offset <= size())
    {
        if (count > size() - offset)
            count = size() - offset;
        result.assign(BaseString::substr(offset, count), 0, BaseString::npos);
    }
    return result;
}

// From src/Core/0x004C3310_ECBase_ECString_Trim.cpp
// FUNCTION: 0x004C3310
ECBase::ECString ECBase::ECString::Trim(const wchar_t *chars)
{

    unsigned first = (unsigned)find_first_not_of(chars, 0);
    unsigned last = (unsigned)find_last_not_of(chars, npos);
    int count = 1 - (int)first;
    count += (int)last;
    return CheckedSubstring(first, count);
}

// From
// src/Core/0x004C3360_ECBase_ECString_operator_constECBase_ECString_const.cpp
// FUNCTION: 0x004C3360
ECBase::ECString ECBase::ECString::operator+(const ECBase::ECString &right) const
{
    ECString result;
    result.reserve(size() + right.size());
    result.BaseString::assign(*this);
    result.BaseString::append(right);
    return result;
}

// From src/Core/0x004C3420_ECBase_ECString_operator_constwchar_t_const.cpp
// FUNCTION: 0x004C3420
ECBase::ECString ECBase::ECString::operator+(const wchar_t *text) const
{
    if (!text)
    {
        text = s_emptyChars;
    }
    size_t len = wcslen(text);
    ECString result;
    result.reserve(size() + len);
    result.BaseString::assign(*this);
    result.BaseString::append(text, wcslen(text));
    return result;
}

// From src/Core/0x004C3510_ECBase_ECString_operator_long_const.cpp
// FUNCTION: 0x004C3510
ECBase::ECString ECBase::ECString::operator+(long n) const
{
    return *this + ECString(n, 0);
}

// From src/Core/0x004C3580_ECBase_ECString_operator_unsignedlong_const.cpp
// FUNCTION: 0x004C3580
ECBase::ECString ECBase::ECString::operator+(unsigned long n) const
{
    return *this + ECString(n, 0);
}

// From
// src/Core/0x004C35F0_ECBase_operator_constwchar_t_constECBase_ECString.cpp
// FUNCTION: 0x004C35F0
ECBase::ECString ECBase::operator+(const wchar_t *text, const ECBase::ECString &s)
{
    if (!text)
        text = ECString::s_emptyChars;
    ECString result;
    result.assign(text + static_cast<const ECString::BaseString &>(s), 0, ECString::npos);
    return result;
}

// FUNCTION: 0x004C36A0
ECBase::ECString &ECBase::ECString::append(const ECString &other)
{
    BaseString::append(other);
    return *this;
}

// FUNCTION: 0x004C36C0
ECBase::ECString &ECBase::ECString::append(const wchar_t *text)
{
    if (!text)
        text = s_emptyChars;
    BaseString::append(text);
    return *this;
}

// FUNCTION: 0x004C3700
ECBase::ECString &ECBase::ECString::append(long value)
{
    ECString text(value, 0);
    return append(text);
}

// FUNCTION: 0x004C3780
ECBase::ECString &ECBase::ECString::append(unsigned long value)
{
    ECString text(value, 0);
    return append(text);
}

// FUNCTION: 0x004C3800
ECBase::ECString ECBase::ECString::ToUpperAscii() const
{
    ECString result;
    result.resize(size());
    for (unsigned i = 0; i < size(); ++i)
    {
        wchar_t c = (*this)[i];
        if (c >= L'a' && c <= L'z')
        {
            c -= 32;
        }
        result[i] = c;
    }
    return result;
}

#pragma inline_depth()
// FUNCTION: 0x004C38E0
ECBase::ECString &ECBase::ECString::ToUpperAscii(ECString &out) const
{
    out.resize(size());
    for (size_type i = 0; i < size(); ++i)
    {
        wchar_t c = (*this)[i];
        if (static_cast<unsigned short>(c - L'a') <= L'z' - L'a')
            c -= L'a' - L'A';
        out[i] = c;
    }
    return out;
}

#pragma inline_depth(8)
// From src/Core/0x004C3970_ECBase_ECString_ToLowerAscii_const.cpp
// FUNCTION: 0x004C3970
ECBase::ECString ECBase::ECString::ToLowerAscii() const
{
    ECString result;
    result.resize(size());
    for (unsigned i = 0; i < size(); ++i)
    {
        wchar_t c = (*this)[i];
        if (c >= L'A' && c <= L'Z')
        {
            c += 32;
        }
        result[i] = c;
    }
    return result;
}

#pragma inline_depth()
// FUNCTION: 0x004C3A50
ECBase::ECString &ECBase::ECString::ToLowerAscii(ECString &out) const
{
    out.resize(size());
    for (size_type i = 0; i < size(); ++i)
    {
        wchar_t c = (*this)[i];
        if (static_cast<unsigned short>(c - L'A') <= L'Z' - L'A')
            c += L'a' - L'A';
        out[i] = c;
    }
    return out;
}

#pragma inline_depth(8)
// From src/Core/0x004C3AE0_ECBase_ECString_ToNarrow.cpp
// FUNCTION: 0x004C3AE0
ECBase::PoolCharString ECBase::ECString::ToNarrow() const
{
    PoolCharString result;
    int n = (int)size();
    result.resize(n);
    const wchar_t *p = c_str();
    for (int i = 0; i < n; ++i)
        result[i] = (char)p[i];
    return result;
}

// FUNCTION: 0x004C3BC0
ECBase::ECString ECBase::ECString::ToIdentifier() const
{
    ECString result;
    wchar_t buffer[64];
    int count = 0;
    unsigned n = size();
    for (unsigned i = 0; i < n; ++i)
    {
        if (iswalnum((*this)[i]) || (*this)[i] == L'_')
        {
            buffer[count++] = (*this)[i];
            if (count > 62)
                break;
        }
    }
    buffer[count] = 0;
    result.Assign(buffer);
    return result;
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
    for (unsigned i = 0; i < n; ++i)
    {
        if (lowercase && textref()[i] >= L'A' && textref()[i] <= L'Z')
            textref()[i] = textref()[i] + L' ';
        if (!wcschr(allowed, textref()[i]))
        {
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

// FUNCTION: 0x004C4140
ECBase::ECString::ECString(const char *text) : BaseString(allocator_type())
{
    if (text && *text)
    {
        PoolCharString value(text);
        assign(value.begin(), value.end());
    }
}

// From src/Core/0x004C42B0_ECBase_ECString_ECString.cpp
// FUNCTION: 0x004C42B0
ECBase::ECString::ECString(const char *text, unsigned n) : BaseString(allocator_type())
{
    if (text && *text)
    {
        unsigned count = n;
        for (unsigned i = 0; i < n; ++i)
        {
            if (!text[i])
            {
                count = i;
                break;
            }
        }
        PoolCharString value(text, count);
        assign(value.begin(), value.end());
    }
}

// From src/Core/0x004C4430_ECBase_ECString_Assign_constchar.cpp
// FUNCTION: 0x004C4430
void ECBase::ECString::Assign(const char *s)
{
    if (!s || !*s)
    {
        erase();
        return;
    }
    PoolCharString tmp(s);
    assign(tmp.begin(), tmp.end());
}

#pragma inline_depth(0)
// FUNCTION: 0x004C4BC0
std::wostream &ECBase::ECString::WriteTo(std::wostream &stream) const
{
    return stream << *this;
}

#pragma inline_depth(8)
// FUNCTION: 0x004C4BE0
std::wistream &ECBase::ECString::ReadFrom(std::wistream &stream)
{
    if ((stream >> *this).rdstate() & (std::ios_base::failbit | std::ios_base::badbit))
        BaseString::assign(static_cast<const wchar_t *>(L""), static_cast<size_type>(0));
    return stream;
}

wchar_t ECBase::ECString::s_emptyChars[2];

#pragma inline_depth(0)
// From src/Core/0x004C4C20_ECBase_ECString_Split.cpp
// FUNCTION: 0x004C4C20
void ECBase::ECString::Split(void *delims, void *out)
{
    std::vector<ECString> *o = static_cast<std::vector<ECString> *>(out);
    unsigned start = 0;
    int found = (int)find_first_of((const wchar_t *)delims, 0);
    while (found != -1)
    {
        if (start < (unsigned)found)
        {
            o->push_back(CheckedSubstring(static_cast<int>(start), found - static_cast<int>(start)));
        }
        start = found + 1;
        found = (int)find_first_of((const wchar_t *)delims, start);
    }
    if (start < _Mysize)
    {
        o->push_back(CheckedSubstring(static_cast<int>(start), -1));
    }
}

#pragma inline_depth()
