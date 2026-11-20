#include <windows.h>
#include <stdarg.h>
#include <stddef.h>
int __cdecl __vsnprintf_s(char*, size_t, size_t, const char*, va_list);
class GFxLog {
public:
    void FUN_0090CED0(int, const char*, va_list);
};
// Formats a message and sends it to the debugger.
// FUNCTION: 0x0090CED0
void GFxLog::FUN_0090CED0(int unused, const char* format, va_list args)
{
    char buffer[2048];
    buffer[0] = 0;
    if (__vsnprintf_s(buffer, sizeof(buffer), -1, format, args) == -1)
        buffer[2047] = 0;
    OutputDebugStringA(buffer);
}
