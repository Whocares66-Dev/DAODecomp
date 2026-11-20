#include <stdarg.h>
#include <stddef.h>

struct localeinfo_struct;
typedef struct localeinfo_struct* _locale_t;

int __cdecl _vsnprintf_s_l(char* dst, size_t size, size_t maxCount,
                           const char* format, _locale_t loc, va_list args);

// Forwards a bounded formatted write to the locale-aware CRT implementation.
#pragma optimize("y", off)
#pragma optimize("s", on)
// FUNCTION: 0x008E75E0
int __cdecl __vsnprintf_s(char* dst, size_t size, size_t maxCount,
                          const char* format, va_list args)
{
    return _vsnprintf_s_l(dst, size, maxCount, format, 0, args);
}
