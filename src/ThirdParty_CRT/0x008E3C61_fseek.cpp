#include <stdio.h>
#include <errno.h>
extern "C" void _ReadWriteBarrier();
#pragma intrinsic(_ReadWriteBarrier)
extern "C" void __cdecl _invalid_parameter(const wchar_t*, const wchar_t*, const wchar_t*, unsigned int, unsigned int);
extern "C" void __cdecl _lock_file(FILE*);
extern "C" void __cdecl _unlock_file(FILE*);
extern "C" int __cdecl _fseek_nolock(FILE*, long, int);
#pragma optimize("s", on)
// FUNCTION: 0x008E3C61
int __cdecl fseek(FILE* stream, long offset, int origin)
{
    int valid = stream != 0;
    _ReadWriteBarrier();
    if (valid == 0) {
        errno = EINVAL;
        _invalid_parameter(0, 0, 0, 0, 0);
        return -1;
    }
    if (origin != 0 && origin != 1 && origin != 2) {
        errno = EINVAL;
        _invalid_parameter(0, 0, 0, 0, 0);
        return -1;
    }
    int result;
    _lock_file(stream);
    __try {
        result = _fseek_nolock(stream, offset, origin);
    } __finally {
        _unlock_file(stream);
    }
    return result;
}




