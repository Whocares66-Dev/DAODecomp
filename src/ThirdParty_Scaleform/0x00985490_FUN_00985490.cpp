#include <ctype.h>
__forceinline bool IsDigit(int c) { return isdigit(c) != 0; }
// Parses a signed decimal integer from a bounded UTF-16 string.
// FUNCTION: 0x00985490
bool FUN_00985490(int* out, unsigned short* text, unsigned count) {
    if (!count) return false;
    unsigned short* p = text;
    unsigned short first = *p;
    int value = 0;
    int sign = 1;
    if (first == '-') { sign = -1; ++p; --count; }
    else if (first == '+') { ++p; --count; }
    unsigned i = 0;
    while (i < count) {
        if (!IsDigit(*p)) return false;
        value = (*p - '0') + value * 10;
        ++p;
        ++i;
    }
    *out = sign * value;
    return true;
}
