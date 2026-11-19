#include <stdarg.h>

int __vswprintf(wchar_t* buffer, const wchar_t* format, va_list args);

// FUNCTION: 0x004BF090
int swprintf(wchar_t* buffer, const wchar_t* format, ...)
{
    va_list args;
    va_start(args, format);
    return __vswprintf(buffer, format, args);
}
