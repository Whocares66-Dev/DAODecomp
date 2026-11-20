#include <stddef.h>
#include <string.h>
#include <errno.h>
#include <stdlib.h>

extern "C" {
void __cdecl _invalid_parameter(const wchar_t*, const wchar_t*, const wchar_t*, unsigned int, uintptr_t);
void __cdecl _lock(int);
char * __cdecl _getenv_helper_nolock(const char*);
void __cdecl _unlock(int);
}

#pragma optimize("s", on)
// FUNCTION: 0x009066F2
extern "C" char * __cdecl getenv(const char *option)
{
    char *retval;
    int ok = !!(option != NULL);
    if (!ok) {
        errno = EINVAL;
        _invalid_parameter(0, 0, 0, 0, 0);
        return NULL;
    }
    int ok2 = !!(strnlen(option, 0x7fff) < 0x7fff);
    if (!ok2) {
        errno = EINVAL;
        _invalid_parameter(0, 0, 0, 0, 0);
        return NULL;
    }
    _lock(7);
    __try {
        retval = _getenv_helper_nolock(option);
    }
    __finally {
        _unlock(7);
    }
    return retval;
}
