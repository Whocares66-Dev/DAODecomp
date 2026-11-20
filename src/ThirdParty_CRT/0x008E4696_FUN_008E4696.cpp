#include <stdio.h>
#include <stdarg.h>
#include <errno.h>
#include <stdlib.h>
extern "C" {
int __cdecl _stbuf(FILE *);
void __cdecl _ftbuf(int, FILE *);
int __cdecl _output_l(FILE *, const char *, void *, va_list);
void __cdecl _invalid_parameter(const wchar_t *, const wchar_t *, const wchar_t *, unsigned int, uintptr_t);
void __cdecl _lock_file2(int, void *);
void __cdecl _unlock_file2(int, void *);
}
#pragma optimize("s", on)
// Prints formatted output to stdout under the stream lock.
// FUNCTION: 0x008E4696
extern "C" int __cdecl printf(const char *format, ...)
{
    va_list arglist;
    int buffing;
    int retval;
    int ok = !!(format != NULL);
    if (!ok) {
        errno = EINVAL;
        _invalid_parameter(NULL, NULL, NULL, 0, 0);
        return -1;
    }
    va_start(arglist, format);
    _lock_file2(1, stdout);
    __try {
        buffing = _stbuf(stdout);
        retval = _output_l(stdout, format, NULL, arglist);
        _ftbuf(buffing, stdout);
    }
    __finally {
        _unlock_file2(1, stdout);
    }
    return retval;
}

