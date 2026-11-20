extern "C" int * _errno();
extern "C" unsigned long * __doserrno();
extern "C" void _invalid_parameter(const wchar_t*, const wchar_t*, const wchar_t*, unsigned, unsigned);
extern "C" int __lock_fhandle(int);
extern "C" void _unlock_fhandle(int);
extern "C" int _write_nolock(int, const void*, unsigned);
struct ioinfo { int handle; unsigned char flags; char pad[59]; };
extern unsigned DAT_00c4c97c;
extern ioinfo* DAT_00c4c980[];
#pragma optimize("s", on)
// FUNCTION: 0x008F35DD
int __cdecl _write(int fd, const void* buffer, unsigned count) {
    int result;
    if (fd == -2) { *__doserrno() = 0; *_errno() = 9; return -1; }
    int valid = fd >= 0 && (unsigned)fd < DAT_00c4c97c;
    if (!valid) {
        *__doserrno() = 0; *_errno() = 9; _invalid_parameter(0,0,0,0,0); return -1;
    }
    int expr = DAT_00c4c980[fd >> 5][fd & 31].flags & 1;
    if (!expr) {
        *__doserrno() = 0; *_errno() = 9; _invalid_parameter(0,0,0,0,0); return -1;
    }
    __lock_fhandle(fd);
    __try {
        if (DAT_00c4c980[fd >> 5][fd & 31].flags & 1) result = _write_nolock(fd, buffer, count);
        else { *_errno() = 9; *__doserrno() = 0; result = -1; }
    } __finally { _unlock_fhandle(fd); }
    return result;
}




