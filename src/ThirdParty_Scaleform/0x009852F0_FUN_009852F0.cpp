#include <ctype.h>
__forceinline bool IsDigit(int c) { return isdigit(c) != 0; }
// Parses a signed decimal integer from a bounded character sequence.
// FUNCTION: 0x009852F0
bool FUN_009852F0(int* out, const char* text, unsigned length)
{
    if (!length) return false;
    int value = 0;
    int sign = 1;
    if (*text == '-') { sign = -1; ++text; --length; }
    else if (*text == '+') { ++text; --length; }
    for (unsigned i = 0; i < length; ++i) {
        if (!IsDigit(*text)) return false;
        value = value * 10 + *text - '0';
        ++text;
    }
    *out = sign * value;
    return true;
}
