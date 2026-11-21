#include <stdio.h>
#include <stdarg.h>
#include <errno.h>
extern "C" void __cdecl _invalid_parameter(const wchar_t*,const wchar_t*,const wchar_t*,unsigned int,uintptr_t);
extern "C" void __cdecl _lock_file(FILE*);
extern "C" void __cdecl _unlock_file(FILE*);
extern "C" int __cdecl _stbuf(FILE*);
extern "C" void __cdecl _ftbuf(int, FILE*);
extern "C" int __cdecl _output_l(FILE*,const char*,void*,va_list);
struct ioentry { char pad[36]; unsigned char flags; char tail[27]; };
extern ioentry DAT_00C161A8;
extern ioentry* DAT_00C4C980[];
#define IOINFO(f) ((_fileno(f) == -1 || _fileno(f) == -2) ? &DAT_00C161A8 : &DAT_00C4C980[_fileno(f) >> 5][_fileno(f) & 31])
#pragma optimize("s", on)
// FUNCTION: 0x008E723C
extern "C" int __cdecl fprintf(FILE* stream, const char* format, ...)
{
    int result = 0;
    FILE* local;
    int valid = stream != 0;
    if (!valid) {
        * _errno() = 22;
        _invalid_parameter(0,0,0,valid,0);
        return -1;
    }
    valid = format != 0;
    if (!valid) { *_errno() = 22; _invalid_parameter(0,0,0,0,0); return -1; }
    local = stream;
    _lock_file(local);
    __try {
        if (!(local->_flag & 0x40) && ((IOINFO(local)->flags & 0x7f) || (IOINFO(local)->flags & 0x80))) {
            *_errno() = 22;
            _invalid_parameter(0,0,0,0,0);
            result = -1;
        }
        if (result == 0) {
            int n = _stbuf(local);
            va_list args;
            va_start(args, format);
            result = _output_l(local,format,0,args);
            _ftbuf(n,local);
        }
    } __finally { _unlock_file(local); }
    return result;
}

