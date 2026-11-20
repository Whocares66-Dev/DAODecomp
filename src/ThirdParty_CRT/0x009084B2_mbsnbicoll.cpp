#include <stddef.h>
int __cdecl _mbsnbicoll_l(unsigned char*, unsigned char*, size_t, void*);
#pragma optimize("s", on)
// FUNCTION: 0x009084B2
int __cdecl _mbsnbicoll(unsigned char* s1, unsigned char* s2, size_t count) {
    return _mbsnbicoll_l(s1, s2, count, 0);
}

