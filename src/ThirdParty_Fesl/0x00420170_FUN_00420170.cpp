// FLAGS: /O2 /Ob1 /Oy /Gy /arch:SSE2 /GF /MT /GR
#include <intrin.h>
#include <stdio.h>
#include <string.h>
#include <Fesl/Allocator.h>
#include <DirtySDK/TagField.h>

extern Fesl::Allocator* DAT_00c1d9e0;
extern int __cdecl FUN_0041FEB0(char*, int, char*);

static const unsigned char s_hexHi[] =
    "0000000000000000111111111111111122222222222222223333333333333333"
    "4444444444444444555555555555555566666666666666667777777777777777"
    "88888888888888889999999999999999aaaaaaaaaaaaaaaabbbbbbbbbbbbbbbb"
    "ccccccccccccccccddddddddddddddddeeeeeeeeeeeeeeeeffffffffffffffff";

static const unsigned char s_hexLo[] =
    "0123456789abcdef0123456789abcdef0123456789abcdef0123456789abcdef"
    "0123456789abcdef0123456789abcdef0123456789abcdef0123456789abcdef"
    "0123456789abcdef0123456789abcdef0123456789abcdef0123456789abcdef"
    "0123456789abcdef0123456789abcdef0123456789abcdef0123456789abcdef";

// Percent-encodes and writes a key=value tag field into dst using a temporary FESL-allocated buffer.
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
    int res = FUN_0041FEB0(dst, dstSize, tmp);
    if (!DAT_00c1d9e0)
        printf("no FESL allocator defined\n");
    DAT_00c1d9e0->vf08_Free(tmp, 2);
    return res;
}

int Fesl_Call_00420170(char* dst, int dstSize, const char* key, const char* val, int valSize)
{
    return FUN_00420170(dst, dstSize, key, val, valSize);
}
