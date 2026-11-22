// FLAGS: /O1 /Ob1 /Oy /GS /EHsc /Gy /GF /MT /GR
#include <windows.h>
extern "C" void* __cdecl _calloc_crt(size_t, size_t);
extern "C" int __cdecl __crtInitCritSecAndSpinCount(CRITICAL_SECTION*, unsigned long);
struct ioinfo { HANDLE handle; unsigned char flags, text; char pad6[2]; int lockinit; CRITICAL_SECTION lock; unsigned char unicode, pipe1, pipe2; char pad27[13]; char unk34; char pad35[3]; int unk38; char pad3c[4]; };
extern int DAT_00c4c97c;
extern ioinfo* DAT_00c4c980[];
// FUNCTION: 0x008F466B
int __cdecl _ioinit() {
 STARTUPINFOA si;
 __try { GetStartupInfoA(&si); } __except(EXCEPTION_EXECUTE_HANDLER) { return -1; }
 ioinfo* p = (ioinfo*)_calloc_crt(32,64);
 if (!p) return -1;
 DAT_00c4c980[0] = p; DAT_00c4c97c = 32;
 for (; p < DAT_00c4c980[0]+32; ++p) { p->flags=0; p->handle=(HANDLE)-1; p->text=10; p->lockinit=0; p->unicode=0; p->pipe1=10; p->pipe2=10; p->unk38=0; p->unk34=0; }
 if (si.cbReserved2 && si.lpReserved2) {
  int count=*(int*)si.lpReserved2; unsigned char* flags=si.lpReserved2+4; HANDLE* handles=(HANDLE*)(flags+count);
  if(count>=2048) count=2048;
  int block=1;
  while(DAT_00c4c97c<count) {
   p=(ioinfo*)_calloc_crt(32,64); if(!p) { count=DAT_00c4c97c; break; }
   DAT_00c4c980[block]=p; DAT_00c4c97c+=32;
   for(;p<DAT_00c4c980[block]+32;++p) { p->flags=0; p->handle=(HANDLE)-1; p->text=10; p->lockinit=0; p->unicode &= 0x80; p->pipe1=10; p->pipe2=10; p->unk38=0; p->unk34=0; }
   ++block;
  }
  for(int i=0;i<count;++i,++flags,++handles) {
   if(*handles!=(HANDLE)-1 && *handles!=(HANDLE)-2 && (*flags&1) && ((*flags&8) || GetFileType(*handles))) {
    p=DAT_00c4c980[i>>5]+(i&31); p->handle=*handles; p->flags=*flags;
    if(!__crtInitCritSecAndSpinCount(&p->lock,4000)) return -1; ++p->lockinit;
   }
  }
 }
 for(int i=0;i<3;++i) {
  p=DAT_00c4c980[0]+i;
  if(p->handle!=(HANDLE)-1 && p->handle!=(HANDLE)-2) p->flags|=0x80;
  else {
   p->flags=0x81;
   HANDLE h=GetStdHandle(i==0 ? STD_INPUT_HANDLE : i==1 ? STD_OUTPUT_HANDLE : STD_ERROR_HANDLE);
   DWORD type;
   if(h==(HANDLE)-1 || !h || !(type=GetFileType(h))) { p->flags|=0x40; p->handle=(HANDLE)-2; }
   else { p->handle=h; type &= 0xff; if(type==2) p->flags|=0x40; else if(type==3) p->flags|=8;
    if(!__crtInitCritSecAndSpinCount(&p->lock,4000)) return -1; ++p->lockinit;
   }
  }
 }
 SetHandleCount(DAT_00c4c97c); return 0;
}
