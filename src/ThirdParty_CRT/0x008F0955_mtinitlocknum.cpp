#include <windows.h>
#include <stdlib.h>
extern int DAT_00c3f5d4;
struct LockEntry { CRITICAL_SECTION *lock; int unk4; };
extern LockEntry DAT_00c15c60[];
extern "C" void _FF_MSGBANNER();
extern "C" void _NMSG_WRITE(int);
extern "C" void __crtExitProcess(int);
extern "C" void* _malloc_crt(unsigned);
extern "C" int* _errno();
extern "C" void _lock(int);
extern "C" void _unlock(int);
extern "C" int __crtInitCritSecAndSpinCount(CRITICAL_SECTION*, unsigned);
#pragma optimize("s", on)
// FUNCTION: 0x008F0955
int _mtinitlocknum(int n) {
 int result = 1;
 if (!DAT_00c3f5d4) { _FF_MSGBANNER(); _NMSG_WRITE(30); __crtExitProcess(255); }
 LockEntry* entry = &DAT_00c15c60[n];
 if (entry->lock) return result;
 CRITICAL_SECTION* p = (CRITICAL_SECTION*)_malloc_crt(24);
 if (!p) { *_errno() = 12; return 0; }
 _lock(10);
 __try {
  if (!entry->lock) {
   if (!__crtInitCritSecAndSpinCount(p,4000)) { free(p); *_errno() = 12; result = 0; }
   else entry->lock = p;
  } else free(p);
 } __finally { _unlock(10); }
 return result;
}


