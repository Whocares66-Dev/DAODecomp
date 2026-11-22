#include <new>
#include "GASObjectInterface.h"  // verified class header (tools/adopt.py)
namespace GMemory { void* __stdcall Alloc(unsigned); }
struct Object; struct State; struct GFxHolder;
struct Dispatch { void (__thiscall *addref)(Object*); void (__fastcall *release)(Object*, int); };
struct Value { union { unsigned char type; unsigned typeword; }; int data; int rest[2]; void FUN_00983360(); double FUN_00983A20(GFxHolder*); };
struct Object { int unk0; unsigned unk4; union { Dispatch* unk8; unsigned marker; }; int unkC; unsigned char iface[4]; void FUN_009B67F0(int); void FUN_009B5E20(State*); };
struct GASArrayObject : Object { GASArrayObject(GFxHolder*) throw(); };
struct GFxHolder { int pad[0x78/4]; char* context; };
struct ObjectValue : GASValue { void FUN_00984200(Object*); };
struct State { int unk0; GASValue* result; GASObjectInterface* object; int pad[3]; GFxHolder* holder; int count; char* FUN_00983430(unsigned); };
template<class T> struct GPtr {
 T* object;
 __forceinline GPtr(T* p) : object(p) { if (p) p->unk8->addref(p); }
 __forceinline GPtr(T* p, bool) : object(p) {}
};
__forceinline GPtr<Object> AllocateArray(State* state) {
 void* p = GMemory::Alloc(0x48);
 Object* result;
 if (p) {
  ((Object*)p)->unk4 = 0x56471e89;
  ((Object*)p)->marker = 0x9fe1234a;
  result = new(p) GASArrayObject(state->holder);
 } else result = 0;
 return GPtr<Object>(result, false);
}
// Constructs an array from the argument state and returns it.
// FUNCTION: 0x009B8740
void FUN_009B8740(State* state) {
 Object* obj;
 if (state->object && ((int (__thiscall *)(GASObjectInterface*))(*(void***)state->object)[2])(state->object) == 7 && !((bool (__thiscall *)(GASObjectInterface*))(*(void***)state->object)[18])(state->object)) {
  obj = state->object ? (Object*)((char*)state->object - 0x10) : 0;
  if (obj) obj->unk8->addref(obj);
 } else {
  obj = AllocateArray(state).object;

 }
 { bool flag = true; Value value; value.type = 4; value.data = 0;
 ((void (__thiscall *)(void*, GFxHolder*, void*, Value*, bool*))(*(void***)obj->iface)[4])(obj->iface, state->holder, state->holder->context + 0x238, &value, &flag);
 if (value.type >= 5) value.FUN_00983360(); }
 if (state->count) {
  if (state->count == 1) { char type = *state->FUN_00983430(0); if (type == 3 || type == 4) {
   obj->FUN_009B67F0((int)((Value*)state->FUN_00983430(0))->FUN_00983A20(state->holder));
  } else obj->FUN_009B5E20(state); } else obj->FUN_009B5E20(state);
 }
 static_cast<ObjectValue*>(state->result)->FUN_00984200(obj);
 obj->unk8->release(obj, 0);
}
