#include <intrin.h>
#include <stdio.h>
#include <wchar.h>
extern "C" int* __cdecl _errno();
extern "C" void __cdecl _invalid_parameter(const wchar_t*, const wchar_t*, const wchar_t*, unsigned int, unsigned int);
extern "C" void __cdecl _lock_file(FILE*);
extern "C" void __cdecl _unlock_file(FILE*);
extern "C" wint_t __cdecl _ungetwc_nolock(wint_t, FILE*);
#pragma optimize("s", on)
// FUNCTION: 0x008E94E7
extern "C" wint_t __cdecl ungetwc(wint_t c, FILE* stream) {
    int valid = stream != 0; _ReadWriteBarrier(); if (!valid) {
        *_errno() = 22;
        _invalid_parameter(0, 0, 0, 0, 0);
        return WEOF;
    }
    wint_t result;
    _lock_file(stream);
    __try { result = _ungetwc_nolock(c, stream); }
    __finally { _unlock_file(stream); }
    return result;
}


