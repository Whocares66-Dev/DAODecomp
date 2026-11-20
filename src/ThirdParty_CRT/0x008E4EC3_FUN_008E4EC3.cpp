#include <stdarg.h>

extern "C" int __cdecl _vsprintf_l(char*, const char*, void*, va_list);

#pragma optimize("s", on)

// Forwards formatted output with the default locale.
// FUNCTION: 0x008E4EC3
int __cdecl FUN_008E4EC3(char* dest, const char* format, va_list args)
{
    return _vsprintf_l(dest, format, 0, args);
}
