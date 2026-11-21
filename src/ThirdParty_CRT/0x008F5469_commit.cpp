#include <windows.h>
#include <errno.h>

extern "C" intptr_t __cdecl _get_osfhandle(int);
extern "C" void __cdecl _invalid_parameter(const wchar_t*, const wchar_t*, const wchar_t*,
                                           unsigned int, unsigned int);
extern "C" unsigned long* __cdecl __doserrno();
extern "C" int __cdecl __lock_fhandle(int);
extern "C" void __cdecl _unlock_fhandle(int);

struct ioinfo {
    intptr_t handle;
    unsigned char flags;
    char pad5[59];
};

extern unsigned int DAT_00C4C97C;
extern ioinfo* DAT_00C4C980[];
enum { FOPEN = 1 };

#pragma optimize("s", on)
// FUNCTION: 0x008F5469
int __cdecl _commit(int fd)
{
    if (fd == -2) {
        errno = EBADF;
        return -1;
    }

    int in_range = fd >= 0 && (unsigned)fd < DAT_00C4C97C;
    if (!in_range) {
        errno = EBADF;
        _invalid_parameter(0, 0, 0, 0, 0);
        return -1;
    }

    int open_flag = DAT_00C4C980[fd >> 5][fd & 31].flags & FOPEN;
    if (!open_flag) {
        errno = EBADF;
        _invalid_parameter(0, 0, 0, 0, 0);
        return -1;
    }

    int result;
    __lock_fhandle(fd);
    __try {
        // Another thread may have closed the descriptor before we acquired its lock.
        if (DAT_00C4C980[fd >> 5][fd & 31].flags & FOPEN) {
            if (!FlushFileBuffers((HANDLE)_get_osfhandle(fd))) {
                result = GetLastError();
            } else {
                result = 0;
            }
            if (result) {
                *__doserrno() = result;
                errno = EBADF;
                result = -1;
            }
        } else {
            errno = EBADF;
            result = -1;
        }
    } __finally {
        _unlock_fhandle(fd);
    }
    return result;
}
