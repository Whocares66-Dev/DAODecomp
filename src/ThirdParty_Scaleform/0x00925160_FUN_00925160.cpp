#include <windows.h>
extern "C" void _ReadWriteBarrier(void);
#pragma intrinsic(_ReadWriteBarrier)
class GMemory { public: static void __stdcall Free(void*); };
int** __fastcall FUN_0090F280(int**);
struct Ref { char pad0[8]; LONG count; };
struct Obj { char pad0[8]; void **unk8; };
struct Item {
 Obj* unk0;
 Ref* unk4;
 Ref* unk8;
 int unkC, unk10, unk14, unk18, unk1C;
 char unk20;
};
class GArrayData {
public:
 Item* data; unsigned size; unsigned capacity;
 void FUN_00922BC0(unsigned);
 __forceinline void ReleaseStorage(unsigned count) {
  unsigned flags = capacity >> 30;
  if (flags && ((((unsigned char)(flags >> 1) & 1) && count < (capacity & 0x3fffffff)) || ((flags & 1) && !count))) return;
  capacity = (capacity & 0xc0000000) | count;
  _ReadWriteBarrier();
  if (data) GMemory::Free(data);
  data = 0;
 }
 void FUN_00925160(unsigned);
};
// Resizes an array and initializes or releases its elements.
// FUNCTION: 0x00925160
void GArrayData::FUN_00925160(unsigned n) {
 unsigned old = size; size = n;
 if (n < old) {
  for (unsigned i=n; i<old; ++i) {
   Item* p = &data[i]; Ref* r = p->unk8;
   if (InterlockedExchangeAdd(&r->count,-1)-1 == 0) GMemory::Free(r);
   r = p->unk4;
   if (InterlockedExchangeAdd(&r->count,-1)-1 == 0) GMemory::Free(r);
   if (p->unk0) { typedef void (__fastcall *Fn)(Obj*, int); ((Fn)p->unk0->unk8[1])(p->unk0,0); }
  }
 }
 unsigned cap=capacity & 0x3fffffff;
 if (n == 0) ReleaseStorage(0);
 else if (size > cap || size <= (cap >> 1)) FUN_00922BC0(size + (size >> 2));
 _ReadWriteBarrier();
 if (old < n) {
  for (unsigned i=old; i<n; ++i) {
   Item* p=&data[i];
   if (p) { p->unk0=0; FUN_0090F280((int**)&p->unk4); FUN_0090F280((int**)&p->unk8); p->unkC=0; p->unk10=0; p->unk14=0; p->unk18=0; p->unk1C=-1; p->unk20=0; }
  }
 }
}

