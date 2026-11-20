#include <stddef.h>
#include <stdarg.h>

int __cdecl _vsnwprintf_l(wchar_t* buffer, size_t count, const wchar_t* format, void* locale, va_list args);

// Formats wide characters using the default locale.
#pragma optimize("s", on)
// FUNCTION: 0x008E80E4
int __cdecl FUN_008E80E4(wchar_t* buffer, size_t count, const wchar_t* format, va_list args)
{
    return _vsnwprintf_l(buffer, count, format, 0, args);
}
#pragma optimize("", on)
