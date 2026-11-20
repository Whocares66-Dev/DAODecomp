#include <stdio.h>
#include <errno.h>
extern "C" void __cdecl _lock_file(FILE*);
extern "C" void __cdecl _unlock_file(FILE*);
extern "C" long __cdecl _ftell_nolock(FILE*);
extern "C" void __cdecl _invalid_parameter(const wchar_t*,const wchar_t*,const wchar_t*,unsigned int, unsigned int);
#pragma optimize("s", on)
// FUNCTION: 0x008E3992
extern "C" long __cdecl ftell(FILE* f) {
 int valid = !!(f != 0); if (!valid) { *_errno() = 22; _invalid_parameter(0,0,0,0,0); return -1; }
 _lock_file(f);
 long result;
 __try { result = _ftell_nolock(f); } __finally { _unlock_file(f); }
 return result;
}

