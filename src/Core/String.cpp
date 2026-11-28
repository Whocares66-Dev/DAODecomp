#include <ctype.h>
#include <sstream>
#include "String/String.h"

template <>
std::basic_stringstream<wchar_t, std::char_traits<wchar_t>, std::allocator<wchar_t> >::basic_stringstream(
    ios_base::openmode);
template <>
std::basic_stringstream<wchar_t, std::char_traits<wchar_t>, std::allocator<wchar_t> >::~basic_stringstream();
template <>
std::wstring std::basic_stringstream<wchar_t, std::char_traits<wchar_t>, std::allocator<wchar_t> >::str() const;
template <>
std::basic_ostream<wchar_t, std::char_traits<wchar_t> > &std::basic_ostream<
    wchar_t, std::char_traits<wchar_t> >::operator<<(long);

static __forceinline unsigned int CrcOf(const ECBase::ECString &s)
{
    return Crc32Wide(s.c_str(), (int)s.size());
}

// FUNCTION: 0x00413170
void __cdecl String::TextToInt(const ECBase::ECString &text, int *value)
{
    std::wstringstream stream;
    text.WriteTo(stream);
    stream >> *value;
}

// FUNCTION: 0x00413220
void __cdecl String::IntToText(int *value, ECBase::ECString *out)
{
    std::wstringstream stream(std::ios_base::in | std::ios_base::out);
    stream.operator<<(static_cast<long>(*value));
    out->Assign(stream.str().c_str());
}

// FUNCTION: 0x00458470
void __cdecl String::ToFloat(const ECBase::ECString &text, float *value)
{
    std::wstringstream stream;
    text.WriteTo(stream);
    stream >> *value;
}

// FUNCTION: 0x00458520
void __cdecl String::FromFloat(float *value, ECBase::ECString *textOut)
{
    std::wstringstream ss;
    ss << *value;
    textOut->Assign(ss.str().c_str());
}

// FUNCTION: 0x0052BEC0
void __cdecl String::StripPathAndExtension(ECBase::ECString *s)
{
    unsigned int dot = s->rfind(L'.');
    if ((int)dot > 0)
    {
        *s = s->CheckedSubstring(0, dot);
    }
    int slash = (int)s->rfind(L'\\') + 1;
    if (slash > 0)
    {
        *s = s->CheckedSubstring((unsigned int)slash, 0xffffffff);
    }
}

// FUNCTION: 0x005CC6F0
unsigned int ECBase::ECString::LowerCaseCrc32()
{
    return CrcOf(ToLowerAscii());
}

// FUNCTION: 0x00851E00
int __cdecl String::EqualsNoCase(const ECBase::PoolString *a, const ECBase::PoolString *b)
{
    if (a->size() != b->size())
        return -1;
    ECBase::PoolString::const_iterator i = a->begin();
    ECBase::PoolString::const_iterator j = b->begin();
    if (a->size() != b->size())
        return -1;
    while (i != a->end())
    {
        if (j == b->end())
            return 0;
        if (toupper(*i) != toupper(*j))
            return -1;
        ++i;
        ++j;
    }
    return 0;
}
