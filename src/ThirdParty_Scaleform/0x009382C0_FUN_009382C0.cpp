struct State; struct Interface; struct Value; struct Log; struct Object; struct Wrapper;
void __fastcall FUN_00925520(State*) throw();
void __fastcall FUN_00926290(State*) throw();
void __fastcall FUN_00980BA0(char*, void*, void*, unsigned char) throw();
void __fastcall FUN_00980BF0(State*) throw();
void __fastcall FUN_00980CD0(Wrapper*, void*, void*, int) throw();
bool __fastcall FUN_00983070(Object*, void*, State*, Interface*, Value*);
void* __fastcall FUN_0099AD70(Interface*) throw();
struct Ref { int pad[3]; int count; };
struct Value { unsigned char tag; Ref* ref; int pad[2]; void FUN_00983360() throw(); Value* FUN_00982CD0(Value*) throw(); bool FUN_00983070(State*, Interface*, Value*) throw(); };
struct Interface { virtual void f0(); virtual void f1(); virtual void f2(); virtual void f3(); virtual void f4(); virtual void f5(); virtual bool f6(State*, void*, Value*) throw(); };
typedef void (__thiscall *AddRef)(void*) throw();
typedef void (__fastcall *Release)(void*, int) throw();
struct Object { int pad[2]; void** vtable; int pad2[24]; Interface iface; };
template<class T> struct GPtr { T* p; GPtr(T* q) throw() : p(q) { if (p) ((AddRef)p->vtable[0])(p); } ~GPtr() throw() { if (p) ((Release)p->vtable[1])(p,0); } };
struct State { Value* current; Value* base; Value* end; int pad[2]; int index; bool FUN_009382C0(Interface*, void*, Value*) throw(); };
struct Wrapper { int pad; Ref** ref; int pad2; ~Wrapper() throw(); void FUN_00980CD0(void*, int) throw(); };
inline Wrapper::~Wrapper() throw() { FUN_00980BF0((State*)this); }
struct GASFnCall { virtual ~GASFnCall() throw(); Value* value; Interface* iface; struct Inner { int pad[3]; void FUN_00980BA0(void*, unsigned char) throw(); } state; State* context; int count; int index; GASFnCall(Value*, Interface*, State*, int) throw(); };
inline GASFnCall::GASFnCall(Value* v, Interface* i, State* c, int n) throw() : value(v), iface(i) { state.FUN_00980BA0(0, 0); context=c; count=1; index=n; }
inline GASFnCall::~GASFnCall() throw() { FUN_00980BF0((State*)&state); }
// Resolves a value and invokes its callable form when appropriate.
// FUNCTION: 0x009382C0
bool State::FUN_009382C0(Interface* object, void* arg, Value* result) throw() {
 bool ok = object->f6(this,arg,result);
 if (ok && result->tag == 9) {
  Object* p = (Object*)FUN_0099AD70(object);
  if (p) { ((AddRef)p->vtable[0])(p); object = &p->iface; }
  result->FUN_00983070(this, object, result);
  if (p) ((Release)p->vtable[1])(p,0);
 } else if (result->tag == 12) {
  Wrapper wrapper;
  result->FUN_00982CD0((Value*)&wrapper);
  State* s = (State*)((char*)this + 8);
  ++s->current;
  if (s->current >= s->end) FUN_00925520(s);
  Value* dest = s->current; if (dest) { dest->tag=5; Ref* r = *(Ref**)arg; dest->ref=r; ++r->count; }
  GPtr<Object> smart((Object*)FUN_0099AD70(object));
  Object* p = smart.p;
  result->FUN_00983360(); result->tag=0;
  Interface* iface = p ? &p->iface : (Interface* volatile&)object;
  int n = (s->current-s->base) + s->index*32-32;
  { GASFnCall call(result,iface,this,n); wrapper.FUN_00980CD0(&call,0); }
  if (s->current->tag >= 5) s->current->FUN_00983360();
  --s->current;
  if (s->current < s->base) FUN_00926290(s);
  ok = true;
 }
 return ok;
}








