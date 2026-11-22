#include "GASFnCall.h"  // verified class header (tools/adopt.py)
struct CallContext; struct Interface; struct Value; struct Log; struct Object; struct Wrapper;
void __fastcall FUN_00925520(CallContext*) throw();
void __fastcall FUN_00926290(CallContext*) throw();
void __fastcall FUN_00980BA0(char*, void*, void*, unsigned char) throw();
void __fastcall FUN_00980BF0(CallContext*) throw();
void __fastcall FUN_00980CD0(Wrapper*, void*, void*, int) throw();
bool __fastcall FUN_00983070(Object*, void*, CallContext*, Interface*, Value*);
void* __fastcall FUN_0099AD70(Interface*) throw();
struct Ref { int pad[3]; int count; };
struct Value { unsigned char tag; Ref* ref; int pad[2]; void FUN_00983360() throw(); Value* FUN_00982CD0(Value*) throw(); bool FUN_00983070(CallContext*, Interface*, Value*) throw(); };
struct Interface { virtual void f0(); virtual void f1(); virtual void f2(); virtual void f3(); virtual void f4(); virtual void f5(); virtual bool f6(CallContext*, void*, Value*) throw(); };
typedef void (__thiscall *AddRef)(void*) throw();
typedef void (__fastcall *Release)(void*, int) throw();
struct Object { int pad[2]; void** vtable; int pad2[24]; Interface iface; };
template<class T> struct GPtr { T* p; GPtr(T* q) throw() : p(q) { if (p) ((AddRef)p->vtable[0])(p); } ~GPtr() throw() { if (p) ((Release)p->vtable[1])(p,0); } };
struct CallContext { Value* current; Value* base; Value* end; int pad[2]; int index; bool FUN_009382C0(Interface*, void*, Value*) throw(); };
struct Wrapper { int pad; Ref** ref; int pad2; ~Wrapper() throw(); void FUN_00980CD0(void*, int) throw(); };
inline Wrapper::~Wrapper() throw() { FUN_00980BF0((CallContext*)this); }
inline GASFnCall::GASFnCall(int v, int i, int c, int count, int n) : unk04(v), unk08(i) { unk0C.FUN_00980BA0(0, 0); unk18=c; unk1C=count; unk20=n; }
inline GASFnCall::~GASFnCall() { unk0C.FUN_00980BF0(); }
// Resolves a value and invokes its callable form when appropriate.
// FUNCTION: 0x009382C0
bool CallContext::FUN_009382C0(Interface* object, void* arg, Value* result) throw() {
 bool ok = object->f6(this,arg,result);
 if (ok && result->tag == 9) {
  Object* p = (Object*)FUN_0099AD70(object);
  if (p) { ((AddRef)p->vtable[0])(p); object = &p->iface; }
  result->FUN_00983070(this, object, result);
  if (p) ((Release)p->vtable[1])(p,0);
 } else if (result->tag == 12) {
  Wrapper wrapper;
  result->FUN_00982CD0((Value*)&wrapper);
  CallContext* s = (CallContext*)((char*)this + 8);
  ++s->current;
  if (s->current >= s->end) FUN_00925520(s);
  Value* dest = s->current; if (dest) { dest->tag=5; Ref* r = *(Ref**)arg; dest->ref=r; ++r->count; }
  GPtr<Object> smart((Object*)FUN_0099AD70(object));
  Object* p = smart.p;
  result->FUN_00983360(); result->tag=0;
  Interface* iface = p ? &p->iface : (Interface* volatile&)object;
  int n = (s->current-s->base) + s->index*32-32;
  { GASFnCall call((int)result,(int)iface,(int)this,1,n); wrapper.FUN_00980CD0(&call,0); }
  if (s->current->tag >= 5) s->current->FUN_00983360();
  --s->current;
  if (s->current < s->base) FUN_00926290(s);
  ok = true;
 }
 return ok;
}








