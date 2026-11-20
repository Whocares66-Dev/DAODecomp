#include <stdio.h>
#include <errno.h>
#include <stdlib.h>

extern "C" void __cdecl _invalid_parameter(const wchar_t *, const wchar_t *, const wchar_t *, unsigned int, uintptr_t);
extern "C" size_t __cdecl _fwrite_nolock(const void *, size_t, size_t, FILE *);
extern "C" void __cdecl _lock_file(FILE *stream);
extern "C" void __cdecl _unlock_file(FILE *stream);

#pragma optimize("s", on)
// FUNCTION: 0x008E2964
extern "C" size_t __cdecl fwrite(const void *buffer, size_t size, size_t count, FILE *stream)
{
    size_t retval;

    if (size == 0 || count == 0) {
        return 0;
    }
    int ok = !!(stream != NULL);
    if (!ok) {
        errno = EINVAL;
        _invalid_parameter(0, 0, 0, 0, 0);
        return 0;
    }
    _lock_file(stream);
    __try {
        retval = _fwrite_nolock(buffer, size, count, stream);
    }
    __finally {
        _unlock_file(stream);
    }
    return retval;
}
