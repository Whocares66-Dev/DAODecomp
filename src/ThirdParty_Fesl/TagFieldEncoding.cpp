// FLAGS: /O2 /Ob1 /Oy /Gy /arch:SSE2 /GF /MT /GR
#include <intrin.h>
#include <stdio.h>
#include <string.h>
#include <Fesl/Allocator.h>
#include <DirtySDK/TagField.h>

extern Fesl::Allocator* DAT_00c1d9e0;
int __cdecl FUN_0041FEB0(unsigned char*, int, unsigned char*);

static const unsigned char s_hexHi[] = "0000000000000000111111111111111122222222222222223333333333333333"
                                       "4444444444444444555555555555555566666666666666667777777777777777"
                                       "88888888888888889999999999999999aaaaaaaaaaaaaaaabbbbbbbbbbbbbbbb"
                                       "ccccccccccccccccddddddddddddddddeeeeeeeeeeeeeeeeffffffffffffffff";

static const unsigned char s_hexLo[] = "0123456789abcdef0123456789abcdef0123456789abcdef0123456789abcdef"
                                       "0123456789abcdef0123456789abcdef0123456789abcdef0123456789abcdef"
                                       "0123456789abcdef0123456789abcdef0123456789abcdef0123456789abcdef"
                                       "0123456789abcdef0123456789abcdef0123456789abcdef0123456789abcdef";

// Percent-encodes and writes a key=value tag field into dst using a temporary FESL-allocated buffer.

extern unsigned char DAT_00ae1108[];
extern char DAT_00bf1482;

// FUNCTION: 0x0041FEB0
int __cdecl FUN_0041FEB0(unsigned char* buffer, int size, unsigned char* text)
{
    if (!buffer)
        return -1;
    unsigned char first;
    if (!text || (first = *text) <= 32)
        return -1;
    unsigned char* p = buffer;
    unsigned char* end;
    unsigned char* output;
    if (first == '~') {
        if (!*p)
            goto ready;
        do {
            ++p;
        } while (*p);
        if (p == buffer || p[-1] < 32 || p[-1] == DAT_00bf1482 || p >= buffer + size - 1)
            goto ready;
        *p++ = DAT_00bf1482;
        *p = 0;
        _ReadWriteBarrier();
        end = p;
        output = p;
        goto found;
    }
    bool matched = false;
    if (!*p)
        goto ready;
    do {
        if (*p <= 32) {
            ++p;
            continue;
        }
        if (DAT_00ae1108[*p] == 1)
            goto ready;
        _ReadBarrier();
        unsigned char a = DAT_00ae1108[*p];
        unsigned char b = DAT_00ae1108[first];
        if (a == b) {
            unsigned char* q = text;
            int offset = p - q;
            do {
                if (a < 2)
                    break;
                a = DAT_00ae1108[q[offset + 1]];
                b = DAT_00ae1108[q[1]];
                ++q;
            } while (a == b);
        }
        if ((unsigned)b + (unsigned)a == 2) {
            matched = true;
            break;
        }
        do {
            ++p;
        } while (*p >= 32);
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
    while (*end >= 32)
        ++end;
    if (*end > 0)
        ++end;
found:
    int count = 0;
    while (text[count] >= 32)
        ++count;
    ++count;
    int delta = count - (end - p);
    p = end;
    while (*p)
        ++p;
    ++p;
    if (delta > 0 && buffer + size - p < delta)
        return -1;
    if (!delta) {
        if (!memcmp(output, text, count))
            return 0;
    } else {
        if (delta > 0)
            memmove(end + delta, end, p - end);
        if (delta < 0)
            memmove(output, output - delta, p - (output - delta));
    }
    memcpy(output, text, count);
    if (!output[count] && DAT_00bf1482 != 10) {
        output[count - 1] = 0;
        return count;
    }
    output[count - 1] = (volatile char&)DAT_00bf1482;
    return count;
}

// FUNCTION: 0x00420170
static int FUN_00420170(char* dst, int dstSize, const char* key, const char* val, int valSize)
{
    if (!DAT_00c1d9e0)
        printf("no FESL allocator defined\n");
    char* tmp = (char*)DAT_00c1d9e0->vf07_Allocate(valSize + 0x200, 2);
    if (!val) {
        DirtySDK::TagFieldDelete((unsigned char*)dst, (const unsigned char*)key);
        return 0;
    }
    char* p = tmp;
    if (!key) {
        *dst = '\0';
    } else {
        for (const char* k = key; *k != 0; ++k)
            *p++ = *k;
        *p++ = '=';
    }
    unsigned int rem = (unsigned int)((tmp - p) + 4);
    const char* s = val;
    while (*s && *s != ' ')
        s++;
    if (*s == ' ') {
        *p++ = '"';
        rem--;
    }
    while (*val && rem > 0) {
        _ReadBarrier();
        unsigned char c = (unsigned char)*val;
        if (c < 0x20 || c == 0x7f || c == '=' || c == '"' || c == ':' || c == '%' || c == '^') {
            if (rem >= 3) {
                *p++ = '%';
                *p++ = s_hexHi[(unsigned char)*val];
                *p++ = s_hexLo[(unsigned char)*val];
            }
            rem -= 3;
        } else {
            *p++ = c;
            rem--;
        }
        val++;
    }
    if (rem <= 0)
        return -1;
    if (*s == ' ')
        *p++ = '"';
    *p = '\0';
    int res = FUN_0041FEB0(reinterpret_cast<unsigned char*>(dst), dstSize, reinterpret_cast<unsigned char*>(tmp));
    if (!DAT_00c1d9e0)
        printf("no FESL allocator defined\n");
    DAT_00c1d9e0->vf08_Free(tmp, 2);
    return res;
}

int Fesl_Call_00420170(char* dst, int dstSize, const char* key, const char* val, int valSize)
{
    return FUN_00420170(dst, dstSize, key, val, valSize);
}