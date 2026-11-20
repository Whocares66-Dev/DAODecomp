#include <stdarg.h>
#include <stddef.h>
int __cdecl __vsnprintf_s(char* dst, size_t size, size_t maxCount, const char* format, va_list args);
// Forwards formatting arguments to the secure CRT formatter.
// FUNCTION: 0x0090B0D0
int __cdecl FUN_0090B0D0(char* dst, size_t size, const char* format, ...)
{
    va_list args;
    va_start(args, format);
    return __vsnprintf_s(dst, size, (size_t)-1, format, args);
}
