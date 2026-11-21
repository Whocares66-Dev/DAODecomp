// FLAGS: /O1 /Ob1 /Oy /GS /EHsc /Gy /GF /MT /GR
struct FILE { int dummy; };
#include <errno.h>
extern "C" void __cdecl _invalid_parameter(const wchar_t*, const wchar_t*, const wchar_t*, unsigned int, unsigned int);
extern "C" FILE* __cdecl _getstream();
extern "C" FILE* __cdecl _wopenfile(const wchar_t*, const wchar_t*, int, FILE*);
extern "C" void __cdecl _unlock_file(FILE*);
#define VALIDATE(expr) { int valid = !!(expr); if (!valid) { errno=EINVAL; _invalid_parameter(0,0,0,0,0); return 0; } }
// FUNCTION: 0x008E6FF5
FILE* __cdecl _wfsopen(const wchar_t* filename, const wchar_t* mode, int shflag)
{
    FILE* result = 0;
    VALIDATE(filename != 0);
    VALIDATE(mode != 0);
    VALIDATE(*mode != 0);
    FILE* stream = _getstream();
    if (!stream) { errno = EMFILE; return 0; }
    __try {
        if (!*filename) { errno = EINVAL; return 0; }
        result = _wopenfile(filename, mode, shflag, stream);
    } __finally {
        _unlock_file(stream);
    }
    return result;
}
