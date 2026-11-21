#include <string.h>

namespace DirtySDK {
extern unsigned char DAT_00AE5B50[];

__forceinline int DecodedLength(unsigned char* value, unsigned char delim, int count)
{
    while (*value != delim) {
        unsigned char ch = *value;
        if (ch < 0x20)
            return count;
        if (ch == '%' && value[1] >= 0x20 && value[2] >= 0x20)
            value += 2;
        ++value;
        ++count;
    }
    return count;
}

__forceinline int DecodeBuffer(unsigned char* value, unsigned char* dest, int maxLen, unsigned char delim)
{
    int i = 1;
    if (1 < maxLen) do {
        unsigned char ch = *value;
        if (ch == delim || ch < 0x20)
            break;
        if (ch == '%' && value[1] == '%') {
            *dest = '%';
            value += 2;
            ++dest;
        } else if (ch == '%' && value[1] >= 0x20 && value[2] >= 0x20) {
            *dest = (DAT_00AE5B50[value[1]] << 4) | DAT_00AE5B50[value[2]];
            value += 3;
            ++dest;
        } else {
            *dest = ch;
            ++value;
            ++dest;
        }
        ++i;
    } while (i < maxLen);
    *dest = 0;
    return i - 1;
}

// FUNCTION: 0x004444F0
int TagFieldGetString(unsigned char* value, unsigned char* dest, int maxLen, unsigned char* def)
{
    if (!value) {
        if (!def)
            return -1;
        if (!dest)
            return strlen((const char*)def);
        int i = 1;
        if (1 < maxLen) do {
            if (!*def)
                break;
            *dest++ = *def++;
            ++i;
        } while (i < maxLen);
        *dest = 0;
        return i - 1;
    }
    unsigned char delim;
    if (*value == '"') {
        delim = '"';
        ++value;
    } else {
        delim = ' ';
    }
    if (!dest)
        return DecodedLength(value, delim, 0);
    if (maxLen < 1)
        return -1;
    return DecodeBuffer(value, dest, maxLen, delim);
}
}
