// FLAGS: /O1 /Ob1 /Oy /GS /EHsc /Gy /GF /MT /GR
#include <windows.h>
#include <stdlib.h>
struct ioinfo { intptr_t osfhnd; unsigned char osfile; unsigned char pipech; char pad[2]; int lockinitflag; CRITICAL_SECTION lock; char rest[28]; };
extern ioinfo* DAT_00C4C980[];
extern int DAT_00C4C97C;
extern "C" int _mtinitlocknum(int);
extern "C" void _lock(int);
extern "C" void _unlock(int);
extern "C" int __crtInitCritSecAndSpinCount(CRITICAL_SECTION*, unsigned long);
extern "C" void* _calloc_crt(size_t, size_t);
extern "C" int __lock_fhandle(int);
// FUNCTION: 0x00904E1B
int __cdecl _alloc_osfhnd() {
 ioinfo* p; int fh = -1; int i = 0; int failed = 0;
 if (!_mtinitlocknum(11)) return -1;
 _lock(11);
 __try {
  for (i = 0; i < 64; ++i) {
   if (DAT_00C4C980[i]) {
    p = DAT_00C4C980[i];
    for (; p < DAT_00C4C980[i] + 32; ++p) {
     if (!(p->osfile & 1)) {
      if (!p->lockinitflag) {
       _lock(10);
       __try {
        if (!p->lockinitflag) {
         if (!__crtInitCritSecAndSpinCount(&p->lock, 4000)) failed = 1;
         else ++p->lockinitflag;
        }
       } __finally { _unlock(10); }
      }
      if (!failed) {
       EnterCriticalSection(&p->lock);
       if (p->osfile & 1) {
        LeaveCriticalSection(&p->lock);
        continue;
       }
      }
      if (!failed) {
       p->osfile = 1; p->osfhnd = -1;
       fh = (p - DAT_00C4C980[i]) + i * 32;
       break;
      }
     }
    }
    if (fh != -1) break;
   } else {
    p = (ioinfo*)_calloc_crt(32, 64);
    if (p) {
     DAT_00C4C980[i] = p; DAT_00C4C97C += 32;
     for (; p < DAT_00C4C980[i] + 32; ++p) {
      p->osfile = 0; p->osfhnd = -1; p->pipech = 10; p->lockinitflag = 0;
     }
     fh = i * 32; DAT_00C4C980[fh >> 5][fh & 31].osfile = 1;
     if (!__lock_fhandle(fh)) fh = -1;
    }
    break;
   }
  }
 } __finally { _unlock(11); }
 return fh;
}

