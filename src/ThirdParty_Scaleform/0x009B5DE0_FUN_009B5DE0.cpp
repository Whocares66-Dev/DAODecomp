#include <intrin.h>
int __cdecl atoi(const char *string);
// Returns -1 unless the wrapped string is entirely decimal digits.
// FUNCTION: 0x009B5DE0
int FUN_009B5DE0(char*** param)
{
    char* string = **param;
    char* p = **param;
    _ReadWriteBarrier();
    char c = *p;
    for (;;) {
        if (c == '\0') goto done;
        if (c < '0') goto bad;
        _ReadWriteBarrier();
        if (c > '9') goto bad;
        c = p[1];
        ++p;
        if (c != '\0') continue;
        goto done;
    }
bad:
    if (*p != '\0') return -1;
done:
    return atoi(string);
}
