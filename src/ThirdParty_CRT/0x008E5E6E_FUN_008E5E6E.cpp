// Formats into a buffer with the C locale: forwards to _vsnprintf_l with a null locale.
#include <stddef.h>
#include <stdarg.h>

int __cdecl _vsnprintf_l(char* buffer, size_t count, const char* format, void* locale, va_list args);

#pragma optimize("s", on)
// FUNCTION: 0x008E5E6E
int __cdecl FUN_008E5E6E(char* buffer, size_t count, const char* format, va_list args)
{
    return _vsnprintf_l(buffer, count, format, 0, args);
}
#pragma optimize("", on)
