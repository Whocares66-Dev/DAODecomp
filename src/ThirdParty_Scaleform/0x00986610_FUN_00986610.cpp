#include <ctype.h>
#include <wctype.h>
extern "C" wint_t __cdecl _towlower(wint_t);
// Parses a fixed number of hexadecimal wide characters into an integer.
// FUNCTION: 0x00986610
bool FUN_00986610(unsigned* out, const unsigned short* text, unsigned count)
{
    if (!count) return false;
    unsigned value = 0;
    const unsigned short* p = text;
    for (unsigned i = 0; i < count; ++i, ++p) {
        if (!isxdigit(*p)) return false;
        value <<= 4;
        unsigned short c = *p;
        c = _towlower(c);
        if ((unsigned short)(c - '0') <= 9)
            value |= c & 15;
        else if ((unsigned short)(c - 'a') <= 5)
            value |= ((c - 1) & 15) + 10;
    }
    *out = value;
    return true;
}



