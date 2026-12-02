#include <ctype.h>
#include <sstream>
#include "String/String.h"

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

// FUNCTION: 0x00458470
void __cdecl String::ToFloat(const ECBase::ECString &text, float *value)
{
    std::wstringstream stream;
    text.WriteTo(stream);
    stream >> *value;
}

// FUNCTION: 0x00458520 String::FromFloat
extern __declspec(selectany) void(__cdecl *const g_fromFloatEntry)(float *, ECBase::ECString *) = &String::FromFloat;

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
