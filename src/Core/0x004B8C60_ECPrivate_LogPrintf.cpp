#include <windows.h>
#include <stdio.h>
#include <stdarg.h>

int __vswprintf(wchar_t* buffer, const wchar_t* format, va_list args);
size_t _fwrite(const void* buffer, size_t size, size_t count, FILE* stream);
int _fflush(FILE* stream);

namespace ECPrivate {

// FUNCTION: 0x004B8C60
void LogPrintf(const wchar_t* fmt, ...)
{
    static FILE* s_file;
    wchar_t buf[2048];
    if (fmt != 0) {
        va_list args;
        va_start(args, fmt);
        size_t count = __vswprintf(buf, fmt, args);
        if (s_file != 0 && count > 0) {
            _fwrite(buf, 2, count, s_file);
            _fflush(s_file);
            return;
        }
        OutputDebugStringW(buf);
    }
}

}
