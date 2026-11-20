#include <stdarg.h>
int __cdecl _woutput_l(void);
int __cdecl _vswprintf_helper(int (__cdecl *)(void), wchar_t*, unsigned int, wchar_t*, void*, va_list);
#pragma optimize("s", on)
// FUNCTION: 0x008E78E7
int __cdecl FUN_008E78E7(wchar_t* dst, unsigned int maxCount, wchar_t* format, void* locale, va_list args)
{
    int result = _vswprintf_helper(_woutput_l, dst, maxCount, format, locale, args);
    if (result < 0) result = -1;
    return result;
}
