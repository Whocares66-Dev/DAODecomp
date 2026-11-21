// FLAGS: /O1 /Ob1 /Oy /GS /EHsc /Gy /GF /MT /GR
#include <stddef.h>
#include <stdarg.h>
int __cdecl _vsprintf_s_l(char* dst, size_t size, const char* format, void* locale, va_list args);
// FUNCTION: 0x008E1EA9
int __cdecl sprintf_s(char* dst, size_t size, const char* format, ...)
{
    va_list args;
    va_start(args, format);
    int result = _vsprintf_s_l(dst, size, format, 0, args);
    va_end(args);
    return result;
}
