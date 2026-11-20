#include <stdio.h>
#include <errno.h>
extern "C" void __cdecl _invalid_parameter(const wchar_t*, const wchar_t*, const wchar_t*, unsigned int, unsigned int);
typedef int (__cdecl *Output)(FILE*, const void*, void*, void*);
#pragma optimize("s", on)
#pragma optimize("y", off)
// Counts formatted output using a temporary stream.
// FUNCTION: 0x008E76AC
int __cdecl FUN_008E76AC(Output output, const void* format, void* args, void* locale)
{
    if (!format) {
        *_errno() = 22;
        _invalid_parameter(0, 0, 0, 0, 0);
        return -1;
    }
    FILE stream;
    stream._cnt = 0x7fffffff;
    stream._flag = 0x42;
    stream._base = 0;
    stream._ptr = 0;
    return output(&stream, format, args, locale);
}

