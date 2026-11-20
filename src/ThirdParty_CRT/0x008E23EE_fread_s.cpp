#include <stdio.h>
#include <string.h>
#include <errno.h>
#include <stdlib.h>
extern "C" void __cdecl _invalid_parameter(const wchar_t*, const wchar_t*, const wchar_t*, unsigned, unsigned);
extern "C" void __cdecl _lock_file(FILE*);
extern "C" void __cdecl _unlock_file(FILE*);
extern "C" size_t __cdecl _fread_nolock_s(void*, size_t, size_t, size_t, FILE*);
#pragma optimize("s", on)
// FUNCTION: 0x008E23EE
extern "C" size_t __cdecl fread_s(void* dst, size_t dstSize, size_t elementSize, size_t count, FILE* file)
{
    size_t result = 0;
    if (!elementSize || !count) return 0;
        if (!file) {
            if (dstSize != (size_t)-1) memset(dst, 0, dstSize);
            * _errno() = 22;
            _invalid_parameter(0, 0, 0, 0, 0);
            return 0;
        }
        _lock_file(file);
        __try {
            result = _fread_nolock_s(dst, dstSize, elementSize, count, file);
        } __finally {
            _unlock_file(file);
        }
    return result;
}





