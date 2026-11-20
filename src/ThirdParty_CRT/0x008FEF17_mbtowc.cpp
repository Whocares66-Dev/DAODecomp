#include <stddef.h>

int __cdecl _mbtowc_l(wchar_t* dst, const char* src, size_t count, void* locale);

#pragma optimize("s", on)
// FUNCTION: 0x008FEF17
int __cdecl mbtowc(wchar_t* dst, const char* src, size_t count)
{
    return _mbtowc_l(dst, src, count, 0);
}
#pragma optimize("", on)
