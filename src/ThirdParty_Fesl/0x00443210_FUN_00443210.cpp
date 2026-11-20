#include <intrin.h>
struct FeslAllocator {
 int unk0; int* unk4;
 void FUN_0041CEC0(void*, int);
 __forceinline void release(int* p, int* const& end) {
  if (p != unk4) FUN_0041CEC0(p, (end-p)*4);
 }
};
struct FeslList;
void __fastcall FUN_00425620(FeslList*);
// The two list vtables begin at AE59E0 and AE59E8 belongs to the containing object.
struct FeslList {
 virtual ~FeslList() throw() { FUN_004428E0(); FUN_00425620((FeslList*)((char*)this+0x20)); }
 virtual void FUN_00442BF0();
 int pad04[10];
 void FUN_004428E0();
};
// The buffer vtable at AE52EC has its deleting destructor first.
struct FeslBuffer {
 virtual ~FeslBuffer() throw() {
  _ReadWriteBarrier();
  int* p = unk4;
  unk8 = p;
  if (p) unk10.release(p,unkC);
 }
 int* unk4; int* unk8; int* unkC; FeslAllocator unk10;
 int pad18[10];
};
// Base destructor at 41E4A0 installs AE1944.
struct FeslBase { virtual ~FeslBase() throw(); };
// Intermediate base vtable at AE5960.
struct FeslInterface : FeslBase {
 virtual ~FeslInterface() throw() {}
};
struct FeslObject : FeslInterface {
 FeslList unk4;
 int unk30;
 int pad34[35];
 FeslBuffer unkC0;
 FeslList unk100;
 virtual ~FeslObject() throw();
};
// Clears both lists before destroying them and releasing the buffer.
// FUNCTION: 0x00443210
FeslObject::~FeslObject() throw() {
 FeslList* __restrict a = &unk100;
 a->FUN_004428E0();
 FeslList* __restrict b = &unk4;
 b->FUN_004428E0();
 unk30 = 0;
}
