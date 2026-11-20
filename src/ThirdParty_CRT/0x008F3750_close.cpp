extern "C" int* _errno();
extern "C" unsigned long* __doserrno();
extern "C" void _invalid_parameter(const wchar_t*,const wchar_t*,const wchar_t*,unsigned int,unsigned int);
extern "C" int __lock_fhandle(int);
extern "C" void _unlock_fhandle(int);
extern "C" int _close_nolock(int);
struct ioinfo { int handle; unsigned char flags; char pad[59]; };
extern unsigned int DAT_00c4c97c;
extern ioinfo* DAT_00c4c980[];
#pragma optimize("s", on)
__forceinline int validate(int value) { if (!value) { *__doserrno()=0; *_errno()=9; _invalid_parameter(0,0,0,0,0); return 0; } return 1; }
// FUNCTION: 0x008F3750
int __cdecl _close(int fd) {
 if (fd == -2) { *__doserrno() = 0; *_errno() = 9; return -1; }
 if (!validate(fd >= 0 && (unsigned)fd < DAT_00c4c97c)) return -1;
 if (!validate(DAT_00c4c980[fd >> 5][fd & 31].flags & 1)) return -1;
 int result;
 __lock_fhandle(fd);
 __try {
  if (DAT_00c4c980[fd >> 5][fd & 31].flags & 1) result = _close_nolock(fd);
  else { *_errno() = 9; result = -1; }
 } __finally { _unlock_fhandle(fd); }
 return result;
}





