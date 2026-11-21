#include <intrin.h>
#pragma intrinsic(_ReadWriteBarrier)
#include <stddef.h>
extern int DAT_00AE54AC, DAT_00AE54A4, DAT_00AE52EC, DAT_00AE1A8C;
namespace FESL { void Free(void*, unsigned); }
void __stdcall FUN_0041CEC0(void*, int);
struct Obj0 { virtual ~Obj0(); };
struct Obj2 { virtual void f0(); virtual void f1(); virtual ~Obj2(); };
struct Obj5 { virtual void f0(); virtual void f1(); virtual void f2(); virtual void f3(); virtual void f4(); virtual ~Obj5(); };
namespace Fesl { struct FeslDate { virtual ~FeslDate() {} }; }
struct DateHolder { char pad[0x148]; Fesl::FeslDate date; };
struct Holder { Obj5* a; Obj2* b; Obj2* c; DateHolder* d; void FUN_00433A90(); };
struct Node { int unk0; Obj0* value; Node* next; };
struct FeslObject {
 int* volatile vt; int unk4; Node** buckets; int count; char pad10[0x1c]; int* volatile vt2; int* volatile vt3; int** first; int** last; int** end; struct Allocator { int unk0; int** limit; void FUN_0041CEC0(void*, int); __forceinline void release(int** p, int** e) { if(p != limit) FUN_0041CEC0(p,(e-p)*4); } } allocator; char pad48[0x34]; Holder* holder;
 void FUN_0042C420();
 void FUN_00435250();
};
// Deletes the stored objects and releases the owned resources.
// FUNCTION: 0x00435250
void FeslObject::FUN_00435250() {
 vt=&DAT_00AE54AC; vt2=&DAT_00AE54A4;
 Node** base=*(Node** volatile*)&buckets; Node* n=*base; Node** slot=base;
 if (!n) { slot=base+1; while (!*slot) ++slot; n=*slot; }
 if (n != base[count]) do {
  if (n->value) delete n->value;
  n=n->next;
  while (!n) { ++slot; n=*slot; }
 } while(n != buckets[count]);
 Holder* h=holder;
 if (h) {
  h->FUN_00433A90();
  delete h->d;
  delete h->a; delete h->b; delete h->c;
  FESL::Free(h,0x930);
 }
 vt3=&DAT_00AE52EC; _ReadWriteBarrier();
 last=first;
 if (first != 0) allocator.release(first,end);
 vt2=&DAT_00AE1A8C;
 FUN_0042C420();
}


