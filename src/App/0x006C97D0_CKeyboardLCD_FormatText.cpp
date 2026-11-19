#include <stdarg.h>
#include <stddef.h>

int _vswprintf_s(wchar_t* buffer, size_t sizeOfBuffer, const wchar_t* format, va_list argptr);

class CKeyboardLCD {
public:
    static void FormatText(wchar_t* buffer, const wchar_t* format, ...);
};

// FUNCTION: 0x006C97D0
void CKeyboardLCD::FormatText(wchar_t* buffer, const wchar_t* format, ...)
{
    va_list args;
    va_start(args, format);
    _vswprintf_s(buffer, 0x100, format, args);
}
