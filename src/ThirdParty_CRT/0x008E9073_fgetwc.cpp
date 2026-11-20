#include <stdio.h>
#include <wchar.h>
#include <errno.h>
extern "C" void __cdecl _lock_file(FILE*);
extern "C" void __cdecl _unlock_file(FILE*);
extern "C" wint_t __cdecl _fgetwc_nolock(FILE*);
extern "C" void __cdecl _invalid_parameter(const wchar_t*, const wchar_t*, const wchar_t*, unsigned int, unsigned int);
#pragma optimize("s", on)
// FUNCTION: 0x008E9073
extern "C" wint_t __cdecl fgetwc(FILE* stream)
{
    int valid = stream != 0;
    if (valid == 0) {
        *_errno() = 22;
        _invalid_parameter(0, 0, 0, 0, 0);
        return WEOF;
    }
    _lock_file(stream);
    wint_t result;
    __try { result = _fgetwc_nolock(stream); }
    __finally { _unlock_file(stream); }
    return result;
}

