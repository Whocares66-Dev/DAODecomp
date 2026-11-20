#include <stdio.h>
#include <errno.h>
#include <stdlib.h>

extern "C" void __cdecl _invalid_parameter(const wchar_t *, const wchar_t *, const wchar_t *, unsigned int, uintptr_t);
extern "C" int __cdecl _fclose_nolock(FILE *stream);
extern "C" void __cdecl _lock_file(FILE *stream);
extern "C" void __cdecl _unlock_file(FILE *stream);

#pragma optimize("s", on)
// FUNCTION: 0x008E2B86
extern "C" int __cdecl fclose(FILE *stream)
{
    int result = EOF;

    int ok = !!(stream != NULL);
    if (!ok) {
        errno = EINVAL;
        _invalid_parameter(0, 0, 0, 0, 0);
        return EOF;
    }
    if (stream->_flag & 0x40) {
        stream->_flag = 0;
    }
    else {
        _lock_file(stream);
        __try {
            result = _fclose_nolock(stream);
        }
        __finally {
            _unlock_file(stream);
        }
    }
    return result;
}
