// FLAGS: /O1 /Ob1 /Oy /GS /EHsc /Gy /GF /MT /GR
#include <windows.h>
extern int DAT_00C4DABC;
extern HANDLE DAT_00C3F5D4;
extern "C" void _lock(int);
extern "C" void _unlock(int);
extern "C" void* __sbh_find_block(void*);
extern "C" void __sbh_free_block(void*, void*);
extern "C" int* _errno();
extern "C" int _get_errno_from_oserr(unsigned long);
void FUN_008E1AB0();
// Frees a block from the small-block heap or the process heap.
// FUNCTION: 0x008E1A5A
void __cdecl free(void* memblock) {
 if (memblock) {
  if (DAT_00C4DABC == 3) {
   _lock(4);
   void* block;
   __try { block = __sbh_find_block(memblock); if (block) __sbh_free_block(block, memblock); }
   __finally { _unlock(4); }
   if (block == 0) {
    if (!HeapFree(DAT_00C3F5D4, 0, memblock)) *_errno() = _get_errno_from_oserr(GetLastError());
   }
   return;
  }
  if (!HeapFree(DAT_00C3F5D4, 0, memblock)) *_errno() = _get_errno_from_oserr(GetLastError());
 }
}


