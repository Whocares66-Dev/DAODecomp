#include <stddef.h>
#include <stdarg.h>

int __cdecl _vswprintf_s_l(wchar_t* buffer, size_t count, const wchar_t* format, void* locale, va_list args);

#pragma optimize("s", on)
// Forwards secure wide formatting to the locale-aware function with a null locale.
// FUNCTION: 0x008E7996
int __cdecl FUN_008E7996(wchar_t* buffer, size_t count, const wchar_t* format, va_list args)
{
    return _vswprintf_s_l(buffer, count, format, 0, args);
}
#pragma optimize("", on)
