#include <intrin.h>
#include <string.h>
extern unsigned char DAT_00ae1108[];
extern char DAT_00bf1482;
// Replaces or appends a categorized line in a buffer.
// FUNCTION: 0x0041FEB0
int __cdecl FUN_0041FEB0(unsigned char* buffer, int size, unsigned char* text)
{
    if (!buffer) return -1;
    unsigned char first;
    if (!text || (first = *text) <= 32) return -1;
    unsigned char* p = buffer;
    unsigned char* end;
    unsigned char* output;
    if (first == '~') {
        if (!*p) goto ready;
        do { ++p; } while (*p);
        if (p == buffer || p[-1] < 32 || p[-1] == DAT_00bf1482 || p >= buffer + size - 1) goto ready;
        *p++ = DAT_00bf1482;
        *p = 0;
        _ReadWriteBarrier();
        end = p;
        output = p;
        goto found;
    }
    bool matched = false;
    if (!*p) goto ready;
    do {
        if (*p <= 32) {
            ++p;
            continue;
        }
        if (DAT_00ae1108[*p] == 1) goto ready;
        _ReadBarrier();
        unsigned char a = DAT_00ae1108[*p];
        unsigned char b = DAT_00ae1108[first];
        if (a == b) {
            unsigned char* q = text;
            int offset = p - q;
            do {
                if (a < 2) break;
                a = DAT_00ae1108[q[offset + 1]];
                b = DAT_00ae1108[q[1]];
                ++q;
            } while (a == b);
        }
        if ((unsigned)b + (unsigned)a == 2) {
            matched = true;
            break;
        }
        do { ++p; } while (*p >= 32);
    } while (*p);
    if (!matched) {
        if (p != buffer && p[-1] >= 32 && (unsigned)p[-1] != (int)DAT_00bf1482 && p < buffer + size - 1) {
            *p++ = DAT_00bf1482;
            *p = 0;
        }
ready:
        end = p;
        output = p;
        goto found;
    }
    end = p;
    output = p;
    while (*end >= 32) ++end;
    if (*end > 0) ++end;
found:
    int count = 0;
    while (text[count] >= 32) ++count;
    ++count;
    int delta = count - (end - p);
    p = end;
    while (*p) ++p;
    ++p;
    if (delta > 0 && buffer + size - p < delta) return -1;
    if (!delta) {
        if (!memcmp(output, text, count)) return 0;
    } else {
        if (delta > 0) memmove(end + delta, end, p - end);
        if (delta < 0) memmove(output, output - delta, p - (output - delta));
    }
    memcpy(output, text, count);
    if (!output[count] && DAT_00bf1482 != 10) {
        output[count - 1] = 0;
        return count;
    }
    output[count - 1] = (volatile char&)DAT_00bf1482;
    return count;
}

