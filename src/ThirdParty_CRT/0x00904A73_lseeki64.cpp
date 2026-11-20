#include <windows.h>
#include <errno.h>
#include <stdlib.h>
extern "C" void __cdecl _invalid_parameter(const wchar_t*, const wchar_t*, const wchar_t*, unsigned int, uintptr_t);
extern "C" unsigned long * __cdecl __doserrno();
extern "C" int __cdecl __lock_fhandle(int);
extern "C" void __cdecl _unlock_fhandle(int);
extern "C" __int64 __cdecl _lseeki64_nolock(int, __int64, int);
struct ioentry { intptr_t handle; unsigned char flags; char pad[59]; };
extern unsigned int DAT_00C4C97C;
extern ioentry* DAT_00C4C980[];
#pragma optimize("s", on)
__forceinline int validate(int expr) {
    if (!expr) { *__doserrno() = 0; *_errno() = 9; _invalid_parameter(0,0,0,0,0); return 0; }
    return expr;
}
// FUNCTION: 0x00904A73
__int64 __cdecl _lseeki64(int fd, __int64 offset, int origin) {
    __int64 result = -1;
    if (fd == -2) { *__doserrno() = 0; * _errno() = 9; return -1; }
    if (!validate(fd >= 0 && (unsigned)fd < DAT_00C4C97C)) return -1;
    if (!validate(DAT_00C4C980[fd >> 5][fd & 31].flags & 1)) return -1;
    __lock_fhandle(fd);
    __try {
        if (DAT_00C4C980[fd >> 5][fd & 31].flags & 1)
            result = _lseeki64_nolock(fd, offset, origin);
        else { *_errno() = 9; *__doserrno() = 0; result = -1; }
    } __finally { _unlock_fhandle(fd); }
    return result;
}





