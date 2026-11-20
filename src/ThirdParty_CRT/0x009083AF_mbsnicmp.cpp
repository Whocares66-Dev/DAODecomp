#include <stddef.h>

int __cdecl _mbsnicmp_l(const unsigned char* str1, const unsigned char* str2, size_t maxCount, void* locale);

#pragma optimize("s", on)
// FUNCTION: 0x009083AF
int __cdecl _mbsnicmp(const unsigned char* str1, const unsigned char* str2, size_t maxCount)
{
    return _mbsnicmp_l(str1, str2, maxCount, 0);
}
