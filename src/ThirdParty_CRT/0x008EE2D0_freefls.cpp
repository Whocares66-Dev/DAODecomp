// FLAGS: /O1 /Ob1 /Oy /GS /EHsc /Gy /GF /MT /GR
#include <windows.h>
#include <stdlib.h>
struct PTD { char pad[0x24]; void* p24; int p28; void* p2c; int p30; void* p34; int p38; void* p3c; int p40; void* p44; void* p48; char pad4c[0x10]; void* p5c; char pad60[8]; LONG* p68; int* p6c; };
extern char DAT_00C16120;
extern LONG DAT_00C15640;
extern int DAT_00C15B70;
extern int* PTR_DAT_00C15C48;
void __cdecl _lock(int);
void __cdecl _unlock(int);
void __cdecl __removelocaleref(int*);
void __cdecl __freetlocinfo(int*);
// FUNCTION: 0x008EE2D0
void __stdcall _freefls(PTD* p) {
 if (p) {
  if (p->p24) free(p->p24);
  if (p->p2c) free(p->p2c);
  if (p->p34) free(p->p34);
  if (p->p3c) free(p->p3c);
  if (p->p44) free(p->p44);
  if (p->p48) free(p->p48);
  if (p->p5c != &DAT_00C16120) free(p->p5c);
  _lock(13);
  __try {
   LONG* q = p->p68;
   if (q && InterlockedDecrement(q) == 0 && q != &DAT_00C15640) free(q);
  } __finally { _unlock(13); }
  _lock(12);
  __try {
   int* q = p->p6c;
   if (q) {
    __removelocaleref(q);
    if (q != PTR_DAT_00C15C48 && q != &DAT_00C15B70 && *q == 0) __freetlocinfo(q);
   }
  } __finally { _unlock(12); }
  free(p);
 }
}
