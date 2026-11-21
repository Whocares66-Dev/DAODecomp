#include <ctype.h>
// Parses a bounded decimal string into a float.
// FUNCTION: 0x00985520
bool FUN_00985520(float* out, const unsigned short* p, int len) {
    if (!len) return false;
    const unsigned short* end = p + len;
    int digit;
    double value = 0.0;
    double sign = 1.0;
    if (*p == '-') { sign = -1.0; ++p; }
    else if (*p == '+') ++p;
    while (p < end && *p != '.' && *p != ',') {
        digit = *p;
        digit = isdigit(digit);
        if (!digit) return false;
        digit = *p;
        value = value * 10.0 + (digit - '0');
        ++p;
    }
    if (p < end && (*p == '.' || *p == ',')) {
        double fraction = 0.0;
        ++p;
        while (p < end) {
            digit = *p;
        digit = isdigit(digit);
        if (!digit) return false;
        digit = *p;
            fraction = (fraction + (digit - '0')) * 0.1;
            ++p;
        }
        value += fraction;
    }
    *out = (float)(value * sign);
    return true;
}

