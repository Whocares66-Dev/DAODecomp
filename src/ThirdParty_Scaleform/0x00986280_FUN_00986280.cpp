#include <ctype.h>
extern "C" unsigned int __cdecl _towlower(int c);
// Parses hexadecimal digits into an integer.
// FUNCTION: 0x00986280
bool FUN_00986280(unsigned int* out, const char* s, unsigned int n)
{
    if (n == 0) return false;
    const char* p = s;
    unsigned int v = 0;
    for (unsigned int i = 0; i < n; i++, p++) {
        if (!isxdigit(*p)) return false;
        v <<= 4;
        int ch = *p;
        signed char c = (signed char)_towlower(ch);
        unsigned char lo = (unsigned char)c;
        if ((unsigned char)(lo - '0') <= 9) v |= c & 0xf;
        else if ((unsigned char)(lo - 'a') <= 5) v |= ((c - 1) & 0xf) + 10;
    }
    *out = v;
    return true;
}

