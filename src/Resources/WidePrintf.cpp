#include <stdarg.h>

extern "C" int __cdecl _vswprintf(wchar_t *buffer, const wchar_t *format, va_list args);

// FUNCTION: 0x004BF090
inline __declspec(noinline) int swprintf(wchar_t *buffer, const wchar_t *format, ...)
{
    va_list args;
    va_start(args, format);
    return _vswprintf(buffer, format, args);
}

int dao_emit_swprintf(wchar_t *buffer, const wchar_t *format)
{
    return swprintf(buffer, format);
}
