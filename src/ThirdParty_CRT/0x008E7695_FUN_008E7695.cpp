#include <stddef.h>
#include <stdarg.h>

extern "C" int __cdecl _vswprintf_l(wchar_t*, const wchar_t*, void*, va_list);

#pragma optimize("s", on)

// Forwards wide formatted output with the default locale.
// FUNCTION: 0x008E7695
int __cdecl FUN_008E7695(wchar_t* dest, const wchar_t* format, va_list args)
{
    return _vswprintf_l(dest, format, 0, args);
}

