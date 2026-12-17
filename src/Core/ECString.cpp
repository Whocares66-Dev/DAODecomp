// Build without the project PCH so VC8 emits inline functions at their definitions.
// See "Function emission order inside an object" in dev/compiler_tips.md.
#include "ECBase/ECString.h"
#include "ECBase/ECDynArray.h"
#include <windows.h>
#include <stdarg.h>
#include <stdio.h>
#include <stdlib.h>
#include <istream>
#include <string>
#include <wchar.h>

ECBase::ECString::~ECString()
{
}

// The CRT's wide-character comparison from wchar.h is emitted out of line for the string comparisons.
// FUNCTION: 0x00413800 wmemcmp

// The numeric constructors call this translation unit's copy of the CRT's counted swprintf.
// FUNCTION: 0x004C0330 swprintf

// Delimiter and console-key constants stored in ECString.obj's .rdata (GOG 0x00AF02B8..0x00AF02C3, 12 B),
// immediately before L"%ld" (0x00AF02C4).
extern const wchar_t g_consoleLineBreak[] = L"[";
extern const wchar_t g_consolePromptDelim[] = L"]";
extern const unsigned short g_consoleToggleKey = 0x60;

static inline void UpperAscii(wchar_t &c)
{
    if (c >= L'a' && c <= L'z')
        c -= L'a' - L'A';
}

static inline void LowerAscii(wchar_t &c)
{
    if (c >= L'A' && c <= L'Z')
        c += L'a' - L'A';
}

// FUNCTION: 0x004C0350
bool WideEqualNoCase(const wchar_t *a, const wchar_t *b, unsigned count)
{
    for (unsigned i = 0; i < count; ++i)
    {
        wchar_t ca = a[i];
        wchar_t cb = b[i];
        if (ca != cb)
        {
            LowerAscii(ca);
            LowerAscii(cb);
            if (ca != cb)
                return false;
        }
    }
    return true;
}

// The numeric conversions initialize the CRT output pointer to the end of the string.
// The CRT accepts a writable pointer for this output even though it only reads the text.
static inline wchar_t *ConversionEnd(const ECBase::ECString &text)
{
    return const_cast<wchar_t *>(text.c_str() + text.size());
}

// FUNCTION: 0x004C0950
long ECBase::ECString::WideToLongSigned() const
{
    wchar_t *end = ConversionEnd(*this);
    return wcstol(c_str(), &end, 0);
}

// FUNCTION: 0x004C0990
int ECBase::ECString::WideToLong() const
{
    wchar_t *end = ConversionEnd(*this);
    return wcstoul(c_str(), &end, 0);
}

// FUNCTION: 0x004C09D0
float ECBase::ECString::WideToFloat() const
{
    wchar_t *end = ConversionEnd(*this);
    return static_cast<float>(wcstod(c_str(), &end));
}

// FUNCTION: 0x004C0A10
unsigned long long ECBase::ECString::ToInt64()
{
    wchar_t *end = ConversionEnd(*this);
    return _wcstoui64(c_str(), &end, 0);
}

// FUNCTION: 0x004C0A50
bool ECBase::ECString::EqualsNoCase(const ECString &other) const
{
    unsigned n = size();
    if (n != other.size())
        return false;
    return WideEqualNoCase(c_str(), other.c_str(), n);
}

// FUNCTION: 0x004C0AA0
bool ECBase::ECString::EqualsNoCase(const wchar_t *str) const
{
    if (!str)
        str = s_emptyChars;
    if (size() != wcslen(str))
        return false;
    return WideEqualNoCase(c_str(), str, size());
}

// FUNCTION: 0x004C0B00
bool ECBase::ECString::PrefixEqualsNoCase(const ECString *other, unsigned n) const
{
    unsigned len = size();
    if (len < n)
    {
        if (len == other->size())
            n = len;
        else
            return false;
    }
    else if (other->size() < n)
        return false;
    return WideEqualNoCase(c_str(), other->c_str(), n);
}

// FUNCTION: 0x004C0B60
bool ECBase::ECString::EqualsNoCase(const wchar_t *s, unsigned count) const
{
    if (!s)
        s = s_emptyChars;
    unsigned len = size();
    if (len < count)
    {
        if (len == wcslen(s))
            count = len;
        else
            return false;
    }
    else if (wcslen(s) < count)
        return false;
    return WideEqualNoCase(c_str(), s, count);
}

// FUNCTION: 0x004C0D90
ECBase::ECString::ECString()
{
}

// FUNCTION: 0x004C0DE0
bool ECBase::ECString::operator==(const ECString &other) const
{
    return compare(other) == 0;
}

// FUNCTION: 0x004C0E10
bool ECBase::ECString::operator==(const wchar_t *text) const
{
    if (!text)
        text = s_emptyChars;
    return compare(text) == 0;
}

// FUNCTION: 0x004C0E50
bool ECBase::ECString::operator!=(const ECString *other) const
{
    return compare(*other) != 0;
}

// FUNCTION: 0x004C0E80
bool ECBase::ECString::operator!=(const wchar_t *text) const
{
    if (!text)
        text = s_emptyChars;
    return compare(text) != 0;
}

// FUNCTION: 0x004C0EC0
bool ECBase::ECString::EndsWith(const ECString &suffix, unsigned n) const
{
    unsigned len = size();
    if (len < n)
    {
        if (len == suffix.size())
            n = len;
        else
            return false;
    }
    else if (suffix.size() < n)
        return false;
    return BaseString::compare(len - n, n, suffix, suffix.size() - n, n) == 0;
}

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

// FUNCTION: 0x004C0F70
ECBase::ECString::size_type ECBase::ECString::find(const ECString &value, size_type offset) const
{
    if (offset > size())
        return npos;
    return BaseString::find(value, offset);
}

// FUNCTION: 0x004C0FB0
int ECBase::ECString::Find(const wchar_t *chars, unsigned start) const
{
    if (!chars)
        chars = s_emptyChars;
    if (start > size())
        return -1;
    return BaseString::find(chars, start);
}

// FUNCTION: 0x004C1000
ECBase::ECString::size_type ECBase::ECString::find(wchar_t ch, size_type offset) const
{
    if (offset > size())
        return npos;
    return BaseString::find(ch, offset);
}

// FUNCTION: 0x004C1030
unsigned ECBase::ECString::rfind(const wchar_t *text) const
{
    if (!text)
        text = s_emptyChars;
    return BaseString::rfind(text);
}

// FUNCTION: 0x004C1070
unsigned ECBase::ECString::rfind(wchar_t ch) const
{
    return BaseString::rfind(ch);
}

// FUNCTION: 0x004C1090
ECBase::ECString::size_type ECBase::ECString::find_first_of(const wchar_t *chars, size_type offset) const
{
    return BaseString::find_first_of(chars, offset);
}

// FUNCTION: 0x004C10C0
ECBase::ECString::size_type ECBase::ECString::find_first_not_of(const wchar_t *chars, size_type offset) const
{
    return BaseString::find_first_not_of(chars, offset);
}

// FUNCTION: 0x004C10F0
ECBase::ECString::size_type ECBase::ECString::find_last_of(const wchar_t *chars, size_type offset) const
{
    return BaseString::find_last_of(chars, offset);
}

// FUNCTION: 0x004C1120
ECBase::ECString::size_type ECBase::ECString::find_last_not_of(const wchar_t *chars, size_type offset) const
{
    return BaseString::find_last_not_of(chars, offset);
}

// FUNCTION: 0x004C1150
unsigned int ECBase::ECString::Crc32()
{
    return Crc32Wide(c_str(), size());
}

// FUNCTION: 0x004C1240
bool ECBase::ECString::operator>(const ECString &other) const
{
    return other.compare(*this) < 0;
}

// FUNCTION: 0x004C1ED0
void ECBase::ECString::Reserve(size_type n)
{
    reserve(n);
}

// FUNCTION: 0x004C2480
ECBase::ECString::ECString(const wchar_t *text)
{
    if (!text)
        text = s_emptyChars;
    assign(text);
}

// FUNCTION: 0x004C2510
ECBase::ECString::ECString(const ECString &other) : BaseString(other)
{
}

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
        insert(position, value);
}

// FUNCTION: 0x004C25F0
void ECBase::ECString::Insert(const wchar_t *value, unsigned position)
{
    if (!value)
        value = s_emptyChars;
    if (position <= size())
        insert(position, value);
}

template <class T, size_t N>
static inline void FormatNumber(wchar_t (&buf)[N], const wchar_t *format, const wchar_t *fallback, T value)
{
    if (format)
        swprintf(buf, N - 1, format, value);
    else
        swprintf(buf, N - 1, fallback, value);
}

// FUNCTION: 0x004C2770
ECBase::ECString::ECString(long value, const wchar_t *format)
{
    wchar_t buf[32];
    FormatNumber(buf, format, L"%ld", value);
    assign(buf);
}

// FUNCTION: 0x004C2840
ECBase::ECString::ECString(unsigned long value, const wchar_t *format)
{
    wchar_t buf[32];
    FormatNumber(buf, format, L"%lu", value);
    assign(buf);
}

// FUNCTION: 0x004C2910
ECBase::ECString::ECString(float value, const wchar_t *format)
{
    wchar_t buf[32];
    FormatNumber(buf, format, L"%f", value);
    assign(buf);
}

// FUNCTION: 0x004C29E0
ECBase::ECString::ECString(double value, const wchar_t *format)
{
    wchar_t buf[32];
    FormatNumber(buf, format, L"%f", value);
    assign(buf);
}

// FUNCTION: 0x004C2AB0
ECBase::ECString &ECBase::ECString::operator=(const ECString &other)
{
    BaseString::assign(other);
    return *this;
}

// FUNCTION: 0x004C2AD0
ECBase::ECString *ECBase::ECString::Assign(const wchar_t *value)
{
    if (!value)
        value = s_emptyChars;
    assign(value);
    return this;
}

// FUNCTION: 0x004C2B10
ECBase::ECString &ECBase::ECString::IntToWide(int value)
{
    wchar_t buf[32];
    swprintf(buf, _countof(buf) - 1, L"%ld", static_cast<long>(value));
    assign(buf);
    return *this;
}

// FUNCTION: 0x004C2B80
ECBase::ECString &ECBase::ECString::FloatToWide(float value)
{
    wchar_t buf[32];
    swprintf(buf, _countof(buf) - 1, L"%f", value);
    assign(buf);
    return *this;
}

// FUNCTION: 0x004C2BF0
void ECBase::ECString::AssignUtf8(const char *s)
{
    erase();
    if (!s || !*s)
        return;
    int len = strlen(s);
    if (len <= 0)
        return;
    int count = MultiByteToWideChar(CP_UTF8, 0, s, len, 0, 0);
    if (count <= 0)
        return;
    wchar_t *buf = new wchar_t[count + 1];
    if (buf)
    {
        wmemset(buf, 0, count + 1);
        if (MultiByteToWideChar(CP_UTF8, 0, s, len, buf, count) > 0)
            assign(buf);
        delete[] buf;
    }
}

// FUNCTION: 0x004C2CC0
ECBase::PoolCharString ECBase::ECString::ToUtf8()
{
    PoolCharString tmp;
    tmp.erase();
    const int count = *c_str() ? static_cast<int>(size()) : 0;
    if (count > 0)
    {
        int len = WideCharToMultiByte(CP_UTF8, 0, c_str(), count, 0, 0, 0, 0);
        if (len > 0)
        {
            char *buf = new char[len + 1];
            if (buf)
            {
                memset(buf, 0, len + 1);
                if (WideCharToMultiByte(CP_UTF8, 0, c_str(), count, buf, len, 0, 0) > 0)
                    tmp.assign(buf);
                delete[] buf;
            }
        }
    }
    return PoolCharString(tmp.c_str());
}

// FUNCTION: 0x004C2E50
bool ECBase::ECString::StartsWith(const wchar_t *s, unsigned n) const
{
    if (!s)
        s = s_emptyChars;
    unsigned length = size();
    if (length < n)
    {
        if (length == wcslen(s))
            n = length;
        else
            return false;
    }
    else if (wcslen(s) < n)
        return false;
    return compare(0, n, BaseString(s), 0, n) == 0;
}

// The replacement text is read through its terminator.
// FUNCTION: 0x004C2F70
ECBase::PoolString &ECBase::ECString::replace(size_type offset, size_type count, const ECString &value)
{
    return BaseString::replace(offset, count, value.c_str());
}

// FUNCTION: 0x004C2FC0
int ECBase::ECString::ReplaceFirst(const ECString &from, const ECString &to, int start)
{
    size_type found = find(from, start);
    if (found != npos)
    {
        replace(found, from.size(), to);
        return found;
    }
    return -1;
}

// FUNCTION: 0x004C3000
void ECBase::ECString::ReplaceAll(const ECString &from, const ECString &to)
{
    int start = 0;
    int found;
    do
    {
        found = ReplaceFirst(from, to, start);
        if (found != -1)
            start = to.size() + found;
    } while (found != -1);
}

// FUNCTION: 0x004C3030
void __cdecl ECBase::ECString::Format(ECString *dest, const wchar_t *format, ...)
{
    wchar_t buf[1024];
    va_list args;
    va_start(args, format);
    const int capacity = _countof(buf);
    unsigned count = capacity;
    wchar_t *out = buf;
    int n = _vscwprintf(format, args);
    va_end(args);
    if (n > capacity - 1)
    {
        count = n + 1;
        out = new wchar_t[count];
    }
    va_start(args, format);
    int written = _vswprintf_c_l(out, count, format, 0, args);
    va_end(args);
    if (written >= 0)
    {
        dest->Assign(out);
        if (out != buf)
            delete[] out;
    }
}

// FUNCTION: 0x004C30F0
ECBase::ECString ECBase::ECString::Left(unsigned n) const
{
    ECString result;
    unsigned count = length();
    if (n < count)
        count = n;
    result.assign(substr(0, count));
    return result;
}

// FUNCTION: 0x004C31A0
ECBase::ECString ECBase::ECString::Right(unsigned n) const
{
    ECString result;

    unsigned len = size();
    if (n >= len)
        n = len;
    result.assign(substr(len - n));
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
        result.assign(substr(offset, count));
    }
    return result;
}

// FUNCTION: 0x004C3310
ECBase::ECString ECBase::ECString::Trim(const wchar_t *chars) const
{
    size_type first = find_first_not_of(chars);
    size_type last = find_last_not_of(chars);
    return CheckedSubstring(first, last - first + 1);
}

// FUNCTION: 0x004C3360
ECBase::ECString ECBase::ECString::operator+(const ECBase::ECString &right) const
{
    ECString result;
    result.reserve(size() + right.size());
    result.assign(*this);
    result.BaseString::append(right);
    return result;
}

// FUNCTION: 0x004C3420
ECBase::ECString ECBase::ECString::operator+(const wchar_t *text) const
{
    if (!text)
        text = s_emptyChars;
    size_t len = wcslen(text);
    ECString result;
    result.reserve(size() + len);
    result.assign(*this);
    result.BaseString::append(text);
    return result;
}

// FUNCTION: 0x004C3510
ECBase::ECString ECBase::ECString::operator+(long n) const
{
    return *this + ECString(n, 0);
}

// FUNCTION: 0x004C3580
ECBase::ECString ECBase::ECString::operator+(unsigned long n) const
{
    return *this + ECString(n, 0);
}

// FUNCTION: 0x004C35F0
ECBase::ECString ECBase::operator+(const wchar_t *text, const ECBase::ECString &s)
{
    if (!text)
        text = ECString::s_emptyChars;
    ECString result;
    const PoolString &suffix = s;
    result.assign(text + suffix);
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
    for (size_type i = 0; i < size(); ++i)
    {
        wchar_t c = (*this)[i];
        UpperAscii(c);
        result[i] = c;
    }
    return result;
}

// FUNCTION: 0x004C38E0
ECBase::ECString &ECBase::ECString::ToUpperAscii(ECString &out) const
{
    out.resize(size());
    for (size_type i = 0; i < size(); ++i)
    {
        wchar_t c = (*this)[i];
        UpperAscii(c);
        out[i] = c;
    }
    return out;
}

// FUNCTION: 0x004C3970
ECBase::ECString ECBase::ECString::ToLowerAscii() const
{
    ECString result;
    result.resize(size());
    for (size_type i = 0; i < size(); ++i)
    {
        wchar_t c = (*this)[i];
        LowerAscii(c);
        result[i] = c;
    }
    return result;
}

// FUNCTION: 0x004C3A50
ECBase::ECString &ECBase::ECString::ToLowerAscii(ECString &out) const
{
    out.resize(size());
    for (size_type i = 0; i < size(); ++i)
    {
        wchar_t c = (*this)[i];
        LowerAscii(c);
        out[i] = c;
    }
    return out;
}

// FUNCTION: 0x004C3AE0
ECBase::PoolCharString ECBase::ECString::ToNarrow() const
{
    PoolCharString result;
    const int n = size();
    result.resize(n);
    const wchar_t *p = c_str();
    for (int i = 0; i < n; ++i)
        result[i] = p[i];
    return result;
}

// FUNCTION: 0x004C3BC0
ECBase::ECString ECBase::ECString::ToIdentifier() const
{
    ECString result;
    wchar_t buffer[64];
    const int capacity = _countof(buffer);
    int count = 0;
    unsigned n = size();
    for (unsigned i = 0; i < n; ++i)
    {
        if (iswalnum((*this)[i]) || (*this)[i] == L'_')
        {
            buffer[count++] = (*this)[i];
            if (count > capacity - 2)
                break;
        }
    }
    buffer[count] = 0;
    result.Assign(buffer);
    return result;
}

// FUNCTION: 0x004C3CF0
bool ECBase::ECString::RemoveInvalidCharacters(bool lowercase, bool addAtDot, bool addPunctuation)
{
    bool removed = false;
    if (empty())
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
        if (lowercase && (*this)[i] >= L'A' && (*this)[i] <= L'Z')
            (*this)[i] = (*this)[i] + (L'a' - L'A');
        if (!wcschr(allowed, (*this)[i]))
        {
            for (unsigned j = i; j < n; ++j)
                (*this)[j] = (*this)[j + 1];
            --i;
            --n;
            removed = true;
        }
    }
    if (removed)
        resize(n);
    return removed;
}

// FUNCTION: 0x004C3F90
void ECBase::ECString::Resize(size_type n)
{
    resize(n);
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

// FUNCTION: 0x004C4BC0
std::wostream &ECBase::ECString::WriteTo(std::wostream &stream) const
{
    return stream << *this;
}

// FUNCTION: 0x004C4BE0
std::wistream &ECBase::ECString::ReadFrom(std::wistream &stream)
{
    if ((stream >> *this).fail())
        BaseString::assign(L"", size_type(0));
    return stream;
}

wchar_t ECBase::ECString::s_emptyChars[2];

// FUNCTION: 0x00ACEC30 `dynamic initializer for 'g_emptyString''
// FUNCTION: 0x00AD57B0 `dynamic atexit destructor for 'g_emptyString''
ECBase::ECString g_emptyString;

// FUNCTION: 0x004C4C20
void ECBase::ECString::Split(const wchar_t *delims, ECDynArray<ECString> *parts) const
{
    size_type start = 0;
    size_type found = find_first_of(delims, start);
    while (found != npos)
    {
        if (start < found)
            parts->push_back(CheckedSubstring(start, found - start));
        start = found + 1;
        found = find_first_of(delims, start);
    }
    if (start < size())
        parts->push_back(CheckedSubstring(start, npos));
}
