#include <intrin.h>
#include <stdlib.h>
extern "C" int __cdecl printf(const char*, ...);
struct Allocator { virtual void f0(); virtual void f1(); virtual void f2(); virtual void f3(); virtual void f4(); virtual void f5(); virtual void f6(); virtual void f7(); virtual void Free(void*, int); };
extern Allocator* DAT_00C1D9E0;
struct Quad { int a,b,c,d; };
struct Block { int a; int b; void* c; };
struct Item { int x[21]; Block* block; int last; };
// Clears a range of Fesl records and releases their allocated buffers.
// FUNCTION: 0x0042E7F0
void __stdcall FUN_0042E7F0(Item* first, Item* end) {
 if (first < end) {
 int* p = &first->x[10];
 do {
  Block* b = *(Block**)(p + 11);
  if (b) {
   if (!DAT_00C1D9E0) printf("no FESL allocator defined\n");
   DAT_00C1D9E0->Free(b->c, 1);
   b->b = 0; b->a = 0; b->c = 0;
   if (!DAT_00C1D9E0) printf("no FESL allocator defined\n");
   if (DAT_00C1D9E0) DAT_00C1D9E0->Free(b, 0); else free(b);
  }
  p[-9]=0; first->x[0]=0; p[4]=0; p[5]=0;
  p[10]=0; *(Block**)(p+11)=0; p[9]=0; p[-2]=0; p[-1]=0;
  _ReadWriteBarrier(); *(Quad*)p = Quad(); _ReadWriteBarrier();
  p[-8]=0; p[-7]=0; _ReadWriteBarrier(); *(Quad*)(p-6) = Quad(); _ReadWriteBarrier(); p[12]=0;
  ++first; p += 23;
 } while (first < end);
 }
}




