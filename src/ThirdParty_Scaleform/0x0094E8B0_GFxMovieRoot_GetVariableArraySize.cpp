#include <intrin.h>
#include "GASObjectInterface.h"  // verified class header (tools/adopt.py)
struct RefObj { int pad[3]; int unkC; void FUN_009802B0(); };
struct FUN_009804B0Receiver { RefObj* FUN_009804B0(const char*); };
struct FUN_00939720Receiver;
struct Value {
 unsigned char type; unsigned char pad1; unsigned short pad2; int pad[3];
 void FUN_00983360();
 void* FUN_00983120(FUN_00939720Receiver*);
};
struct GASObject { char pad[0x38]; unsigned size; };
// vf2 has a void declaration; this call site consumes its integer ABI result.
__forceinline int GetObjectType(GASObjectInterface* iface) {
 typedef int (__thiscall *GetType)(GASObjectInterface*);
 return (*reinterpret_cast<GetType**>(iface))[2](iface);
}
struct FUN_00939720Receiver {
 char pad[0x78]; struct { char pad[0x23c]; FUN_009804B0Receiver unk23C; } *unk78;
 bool FUN_0093D7E0(RefObj**, Value*, int, int, int, int);
};
struct GFxASCharacter {
 virtual void f00(); virtual void f01(); virtual void f02(); virtual void f03();
 virtual void f04(); virtual void f05(); virtual void f06(); virtual void f07();
 virtual void f08(); virtual void f09(); virtual void f10(); virtual void f11();
 virtual void f12(); virtual void f13(); virtual void f14(); virtual void f15();
 virtual void f16(); virtual void f17(); virtual void f18(); virtual void f19();
 virtual void f20(); virtual void f21(); virtual void f22(); virtual FUN_00939720Receiver* f23();
};
class GFxMovieRoot { public: char pad[0x24]; GFxASCharacter* unk24; unsigned GetVariableArraySize(const char*); };
__forceinline void release(RefObj* r) { int* count = &r->unkC; --*count; _ReadWriteBarrier(); if (*count == 0) r->FUN_009802B0(); }
// FUNCTION: 0x0094E8B0
unsigned GFxMovieRoot::GetVariableArraySize(const char* name) {
 if (!unk24) return 0;
 FUN_00939720Receiver* p = unk24->f23();
 void* context = p->unk78; RefObj* ref = ((FUN_009804B0Receiver*)((char*)context + 0x23c))->FUN_009804B0(name); ++*(volatile int*)&ref->unkC;
 Value value; value.type = 0;
 if (p->FUN_0093D7E0(&ref, &value, 0, 0, 0, 0) && value.type == 6) {
  GASObject* obj = (GASObject*)value.FUN_00983120(p);
  if (obj && GetObjectType(reinterpret_cast<GASObjectInterface*>(reinterpret_cast<char*>(obj) + 0x10)) == 7) {
   unsigned size = obj->size;
   if (value.type >= 5) value.FUN_00983360();
   release(ref); return size;
  }
 }
 if (value.type >= 5) value.FUN_00983360();
 release(ref); return 0;
}



