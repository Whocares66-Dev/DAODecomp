#include <errno.h>
extern "C" unsigned long* __cdecl __doserrno();
extern "C" void __cdecl _invalid_parameter(const wchar_t*, const wchar_t*, const wchar_t*, unsigned int, unsigned int);
extern "C" int __cdecl __lock_fhandle(int);
extern "C" void __cdecl _unlock_fhandle(int);
extern "C" long __cdecl _lseek_nolock(int, long, int);
struct ioinfo { int handle; unsigned char osfile; char pad[59]; };
extern unsigned int DAT_00C4C97C;
extern ioinfo* DAT_00C4C980[];
#pragma optimize("s", on)
// FUNCTION: 0x008F538D
long __cdecl _lseek(int fd, long offset, int origin)
{
    if (fd == -2) { *__doserrno() = 0; errno = 9; return -1; }
    int valid = (fd >= 0) && ((unsigned)fd < DAT_00C4C97C);
    if (!valid) {
        *__doserrno() = 0; errno = 9; _invalid_parameter(0,0,0,0,0); return -1;
    }
    int flag = DAT_00C4C980[fd >> 5][fd & 31].osfile & 1;
    if (!flag) {
        *__doserrno() = 0; errno = 9; _invalid_parameter(0,0,0,0,0); return -1;
    }
    long result;
    __lock_fhandle(fd);
    __try {
        if (DAT_00C4C980[fd >> 5][fd & 31].osfile & 1)
            result = _lseek_nolock(fd, offset, origin);
        else { errno = 9; *__doserrno() = 0; result = -1; }
    } __finally { _unlock_fhandle(fd); }
    goto done;
done: return result;
}


