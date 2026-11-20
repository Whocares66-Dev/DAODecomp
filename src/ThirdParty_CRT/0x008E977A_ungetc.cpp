#pragma optimize("s", on)
#include <stdio.h>
#include <errno.h>
#include <intrin.h>
extern "C" void __cdecl _invalid_parameter(const wchar_t *, const wchar_t *, const wchar_t *, unsigned int, unsigned int);
extern "C" void __cdecl _lock_file(FILE *);
extern "C" void __cdecl _unlock_file(FILE *);
extern "C" int __cdecl _ungetc_nolock(int, FILE *);
// FUNCTION: 0x008E977A
extern "C" int __cdecl ungetc(int ch, FILE *stream)
{
    int valid = stream != 0;
    _ReadWriteBarrier();
    if (!valid) {
        *_errno() = 22;
        _invalid_parameter(0, 0, 0, 0, 0);
        return -1;
    }
    int result;
    _lock_file(stream);
    __try {
        result = _ungetc_nolock(ch, stream);
    } __finally {
        _unlock_file(stream);
    }
    return result;
}


