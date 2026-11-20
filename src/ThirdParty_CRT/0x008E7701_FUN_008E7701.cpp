#include <stdarg.h>
int __cdecl _woutput_l(void);
int __cdecl FID_conflict___vscprintf_helper(int (__cdecl *)(void), wchar_t*, int, va_list);
#pragma optimize("s", on)
// Counts formatted wide output using the CRT output helper.
// FUNCTION: 0x008E7701
int __cdecl FUN_008E7701(wchar_t* format, va_list args)
{
    return FID_conflict___vscprintf_helper(_woutput_l, format, 0, args);
}


