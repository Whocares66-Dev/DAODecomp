#include <new>
namespace GMemory { void* __stdcall Alloc(unsigned); }
struct GASEnvironment;
struct RefObj { int pad[3]; int refs; void FUN_009802B0(); };
struct GASObject;
#pragma pack(push,4)
struct Value {
 unsigned char type; unsigned char pad1; unsigned short pad2;
 union { double num; unsigned char boolean; RefObj* ref; } data;
 int padC;
 void FUN_00983480(const Value*);
 void FUN_00983360();
};
#pragma pack(pop)
struct GASValue : Value {
 __forceinline bool IsNumber() const { return type == 3 || type == 4; }
 bool FUN_00982F20(GASEnvironment*);
 double FUN_00983A20(GASEnvironment*);
 int* FUN_00983980(int*, GASEnvironment*, int) const;
 void FUN_00984200(GASObject*);
};
struct FUN_00980D20 { void Run(int**, int*); };
struct GASEnvironment { int pad[30]; int* unk78; void FUN_00933A40(void*, int); };
struct GASRefVTable { void (__thiscall *AddRef)(GASObject*); void (__fastcall *Release)(GASObject*, int); };
struct GASObject { int pad; int unk4; GASRefVTable* unk8; int padC; FUN_00980D20 unk10; int pad14[7]; GASObject(GASEnvironment*) throw(); };
struct State { int pad; GASValue* result; char* object; int padC[3]; GASEnvironment* env; int count; GASValue* FUN_00983430(unsigned); };
void __fastcall FUN_00980BF0(void*);
GASValue* __fastcall FUN_00933A40(GASEnvironment*, void*, void*, int);
// Converts the first argument to a value, or constructs an object as fallback.
// FUNCTION: 0x0099CDA0
void FUN_0099CDA0(State* s) {
 State* self = s;
 struct { int state[3]; Value out, number, boolean, string; } locals;
 Value& out = locals.out;
 if (self->count >= 1) {
  GASValue* v = self->FUN_00983430(0);
  out.type = 0;
  if (v->IsNumber()) {
   Value& tmp = locals.number; tmp.data.num = v->FUN_00983A20(self->env); tmp.type = 3;
   out.FUN_00983480(&tmp); if (tmp.type >= 5) tmp.FUN_00983360();
  } else if (v->type == 2) {
   Value& tmp = locals.boolean; tmp.data.boolean = v->FUN_00982F20(self->env); tmp.type = 2;
   out.FUN_00983480(&tmp); if (tmp.type >= 5) tmp.FUN_00983360();
  } else if (v->type == 5) {
   RefObj* converted; int* convertedPtr = v->FUN_00983980((int*)&converted, self->env, -1);
   Value& tmp = locals.string; tmp.type = 5; RefObj* ref = *(RefObj**)convertedPtr; tmp.data.ref = ref; ++ref->refs;
   out.FUN_00983480(&tmp); if (tmp.type >= 5) tmp.FUN_00983360();
   ref = converted; --ref->refs; if (ref->refs == 0) ref->FUN_009802B0();
  } else if (v->type == 6 || v->type == 7) out.FUN_00983480(v);
  if (out.type) { self->result->FUN_00983480(&out); if (out.type >= 5) out.FUN_00983360(); return; }
 }
 GASObject* obj;
 if (self->object) {
  obj = (GASObject*)(self->object - 16);
  if (obj) obj->unk8->AddRef(obj);
 } else {
  GASObject* created = (GASObject*)GMemory::Alloc(0x30);
  if (created) { created->unk4 = 0x56471e89; created->unk8 = (GASRefVTable*)0x9fe1234a; created = new(created) GASObject(self->env); } else created = 0;
  obj = created;
 }
 self->env->FUN_00933A40(locals.state, 1);
 obj->unk10.Run(&self->env->unk78, locals.state);
 self->result->FUN_00984200(obj);
 FUN_00980BF0(locals.state);
 if (obj) obj->unk8->Release(obj, 0);
}
