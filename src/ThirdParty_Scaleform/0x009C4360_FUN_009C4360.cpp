#include <new>
namespace GMemory { void* __stdcall Alloc(unsigned); }
struct RefThingCtor;
struct Object;
struct Env;
struct Obj;
struct ScaleformContext { Obj* FUN_00935650(RefThingCtor*); };
struct Value { void FUN_00983360(); char unk0; };
struct GASValue { void FUN_00984200(Object*); };
struct State;
char* __fastcall FUN_00983430(State*, void*, unsigned);

struct GASObjectInterface { virtual void f0(); virtual void f1(); virtual int f2(); virtual void f3(); virtual void f4(); virtual void f5(); virtual void f6(); virtual void f7(); virtual void f8(); virtual void f9(); virtual void f10(); virtual void f11(); virtual void f12(); virtual void f13(); virtual void f14(); virtual void f15(); virtual void f16(); virtual void f17(); virtual bool f18(); };
struct RefGASObjectInterface { virtual void AddRef(); virtual void Release(); };
struct GASTransformObject { int unk0; unsigned unk4; unsigned unk8; GASTransformObject(Env*, Obj*) throw(); void FUN_009C3870(Obj*); };
struct State { int unk0; GASValue* result; GASObjectInterface* object; int unkC[3]; ScaleformContext* context; int count; };
__forceinline GASTransformObject* reuseTransform(GASObjectInterface* iface) {
 GASTransformObject* p = iface ? (GASTransformObject*)((char*)iface-16) : 0;
 if(p) (*(void (__thiscall ***)(GASTransformObject*))((char*)p+8))[0](p);
 return p;
}
// Creates or reuses a transform object for the supplied value.
// FUNCTION: 0x009C4360
void FUN_009C4360(State* state) {
 if (state->count >= 1) {
  Obj* value = state->context->FUN_00935650((RefThingCtor*)((char* (__thiscall *)(State*, unsigned))FUN_00983430)(state, 0));
  if (!value) { Value* result = (Value*)state->result; result->FUN_00983360(); result->unk0 = 0; return; }
  GASTransformObject* obj;
  if (state->object && state->object->f2() == 20 && !state->object->f18()) {
   obj = reuseTransform(state->object);
  } else {
   GASTransformObject* mem = (GASTransformObject*)GMemory::Alloc(0x48);
   if (mem) { mem->unk4 = 0x56471e89; mem->unk8 = 0x9fe1234a; mem = new(mem) GASTransformObject((Env*)state->context, 0); } else mem = 0;
   obj = mem;

  }
  obj->FUN_009C3870(value);
  state->result->FUN_00984200((Object*)obj);
  if (obj) (*(void (__fastcall ***)(GASTransformObject*, int))((char*)obj + 8))[1](obj, 0);
 }
}

