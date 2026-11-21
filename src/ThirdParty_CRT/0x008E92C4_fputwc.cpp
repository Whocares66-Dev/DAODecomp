#include <stdio.h>
#include <wchar.h>
#include <errno.h>
extern "C" void __cdecl _lock_file(FILE*);
extern "C" void __cdecl _unlock_file(FILE*);
extern "C" wint_t __cdecl _fputwc_nolock(wchar_t, FILE*);
extern "C" void __cdecl _invalid_parameter(const wchar_t*, const wchar_t*, const wchar_t*, unsigned int, unsigned int);
#pragma optimize("s", on)
// FUNCTION: 0x008E92C4
extern "C" wint_t __cdecl fputwc(wchar_t ch, FILE* file)
{
    int valid = file != 0;
    if (valid == 0) {
        *_errno() = EINVAL;
        _invalid_parameter(0, 0, 0, 0, 0);
        return WEOF;
    }
    FILE* stream = file;
    _lock_file(stream);
    wint_t result;
    __try {
        result = _fputwc_nolock(ch, stream);
    } __finally {
        _unlock_file(stream);
    }
    return result;
}
