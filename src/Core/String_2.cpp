#include <sstream>
#include "ECBase/ECString.h"
#include <windows.h>
#include <string>
#include <ctype.h>

class String {
public:
    static void TextToInt(const ECBase::ECString& text, int* value);
};

static __forceinline unsigned int CrcOf(const ECBase::ECString& s)
{
    return Crc32Wide(s.c_str(), (int)s.size());
}

// From src/Core/0x00413170_String_TextToInt.cpp
// FUNCTION: 0x00413170
void String::TextToInt(const ECBase::ECString& text, int* value)
{
    std::wstringstream stream;
    text.WriteTo(stream);
    stream >> *value;
}

// From src/Core/0x00458520_String_FromFloat.cpp
// FUNCTION: 0x00458520
void __cdecl FromFloat(float* value, void* textOut)
{
    std::wstringstream ss;
    ss << *value;
    ((ECBase::ECString*)textOut)->Assign(ss.str().c_str());
}

#include <sstream>

// From src/Core/0x0052BEC0_String_StripPathAndExtension.cpp
// FUNCTION: 0x0052BEC0
void __cdecl StripPathAndExtension(ECBase::ECString* s)
{
    unsigned int dot = s->rfind(L'.');
    if ((int)dot > 0) {
        *s = s->CheckedSubstring(0, dot);
    }
    int slash = (int)s->rfind(L'\\') + 1;
    if (slash > 0) {
        *s = s->CheckedSubstring((unsigned int)slash, 0xffffffff);
    }
}

// From src/Core/0x005CC6F0_String_LowerCaseCrc32.cpp
// FUNCTION: 0x005CC6F0
unsigned int ECBase::ECString::LowerCaseCrc32()
{
    return CrcOf(ToLowerAscii());
}

// From src/Core/0x00851E00_String_EqualsNoCase.cpp
// FUNCTION: 0x00851E00
int EqualsNoCase(const std::wstring* a, const std::wstring* b)
{
    if (a->size() != b->size())
        return -1;
    std::wstring::const_iterator i = a->begin();
    std::wstring::const_iterator j = b->begin();
    if (a->size() != b->size())
        return -1;
    while (i != a->end()) {
        if (j == b->end())
            return 0;
        if (toupper(*i) != toupper(*j))
            return -1;
        ++i;
        ++j;
    }
    return 0;
}
