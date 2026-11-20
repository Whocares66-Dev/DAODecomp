extern "C" int* _errno();
extern "C" unsigned long* __doserrno();
extern "C" void _invalid_parameter(const wchar_t*,const wchar_t*,const wchar_t*,unsigned int, unsigned int);
extern "C" int __lock_fhandle(int);
extern "C" void _unlock_fhandle(int);
extern "C" int _read_nolock(int, void*, unsigned int);
extern unsigned int DAT_00C4C97C;
struct IOInfo { long handle; unsigned char flags; char pad[59]; };
extern IOInfo* DAT_00C4C980[];
#pragma optimize("s", on)
#define VALIDATE(expr,err) { int valid = (expr); if(!valid) { *__doserrno()=0; *_errno()=err; _invalid_parameter(0,0,0,0,0); return -1; } }
// FUNCTION: 0x008F2B86
int _read(int fd, void* buffer, unsigned int count) {
 if (fd == -2) { *__doserrno() = 0; *_errno() = 9; return -1; }
 VALIDATE((fd >= 0 && (unsigned)fd < DAT_00C4C97C),9);
 VALIDATE((DAT_00C4C980[fd >> 5][fd & 31].flags & 1),9);
 VALIDATE((count <= 0x7fffffff),22);
 int result;
 __lock_fhandle(fd);
 __try {
  if (DAT_00C4C980[fd >> 5][fd & 31].flags & 1) result = _read_nolock(fd, buffer, count);
  else { *_errno() = 9; *__doserrno() = 0; result = -1; }
 } __finally { _unlock_fhandle(fd); }
 return result;
}
