struct Context; struct Value; struct State; void __fastcall FUN_00980BF0(State*) throw(); struct ScaleformObject { int a,b,c; ~ScaleformObject() throw(); ScaleformObject* FUN_00982CD0(ScaleformObject*) throw(); }; inline ScaleformObject::~ScaleformObject() throw() { FUN_00980BF0((State*)this); }
struct Interface { virtual void f0(); virtual void f1(); virtual void f2(); virtual void f3(); virtual void f4(); virtual bool f5(void*, Value*, Value*); };
struct State { int a,b; unsigned char c; void FUN_00980BA0(void*, unsigned char) throw(); };
struct State; void __fastcall FUN_00980BA0(State*, void*, void*, unsigned char) throw();
void __fastcall FUN_00980BF0(State*) throw();
struct Value { unsigned char tag; unsigned char pad[15]; void FUN_00983360(); bool FUN_00983070(Context*, Interface*, Value*); ScaleformObject* FUN_00982CD0(ScaleformObject*) throw(); Value* FUN_00982A50(const Value*); };
struct GASFnCall { virtual ~GASFnCall() throw(); Value* result; Interface* object; State state; void* context; int count,index; GASFnCall(Value* r, Interface* o, void* c, int n, int i) throw(); };
inline GASFnCall::GASFnCall(Value* r, Interface* o, void* c, int n, int i) throw() : result(r), object(o) { state.FUN_00980BA0(0,0); context=c; count=n; index=i; }
inline GASFnCall::~GASFnCall() throw() { FUN_00980BF0(&state); }
struct Wrapper { void FUN_00980CD0(const GASFnCall&, int) throw(); };
struct Stack { Value* current; Value* base; Value* end; int unkC,unk10,blocks; void FUN_00925520(); void FUN_00926290(); };
struct Context { int pad[2]; Stack stack; bool FUN_00938450(Interface*, Value*, Value*) throw(); };
void* __fastcall FUN_0099AD70(Interface*);

typedef void (__thiscall *RefAdd)(void*); typedef void (__fastcall *RefRelease)(void*, int); struct RefOps { RefAdd add; RefRelease release; };
struct Ref { char pad[8]; RefOps* ops; char padC[0x60]; Interface iface; };
struct RefPtr { Ref* p; ~RefPtr() throw() { if (p) p->ops->release(p,0); } };
// Retrieves a member and invokes a function-valued result.
// FUNCTION: 0x00938450
bool Context::FUN_00938450(Interface* object, Value* name, Value* result) throw() {
 bool ok = object->f5(this, name, result);
 if (ok && result->tag == 9) {
  Ref* ref = (Ref*)FUN_0099AD70(object);
  if (ref) { ref->ops->add(ref); }
  result->FUN_00983070(this,ref ? &ref->iface : object,result);
  if (ref) ref->ops->release(ref,0);
 } else if (result->tag == 12) {
  ScaleformObject temp;
  result->FUN_00982CD0(&temp);
  Stack* s = &stack;
  ++s->current;
  if (s->current >= s->end) s->FUN_00925520();
  if (s->current) s->current->FUN_00982A50(name);
  RefPtr holder; holder.p = (Ref*)FUN_0099AD70(object); Ref* ref = holder.p; if (ref) ref->ops->add(ref);
  result->FUN_00983360(); result->tag=0;
  Interface* target = ref ? &ref->iface : object;
  int index = (s->current - s->base) + s->blocks * 32 - 32;
  ((Wrapper*)&temp)->FUN_00980CD0(GASFnCall(result,target,this,1,index),0);
  if (s->current->tag >= 5) s->current->FUN_00983360();
  --s->current;
  if (s->current < s->base) s->FUN_00926290();
  ok = true;
 }
 return ok;
}









