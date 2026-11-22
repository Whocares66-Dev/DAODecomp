#include "GASEnvironment.h"  // verified class header (tools/adopt.py)
struct RefObj { char pad[12]; int refs; void FUN_009802B0(); };
struct CallState;
struct GASValue { int a,b; unsigned char c; GASValue* FUN_00983020(GASValue*, unsigned); int* FUN_00983980(int*, GASEnvironment*, int) const; };
struct Dispatch { void* pad[21]; unsigned char (__thiscall *call)(void*, void*, int*, GASValue*, Value*); };
struct Object {
 virtual void vf00();
 virtual void vf04();
 virtual void vf08();
 virtual void vf0C();
 virtual void vf10();
 virtual void vf14();
 virtual void vf18();
 virtual void vf1C();
 virtual void vf20();
 virtual void vf24();
 virtual void vf28();
 virtual void vf2C();
 virtual void vf30();
 virtual void vf34();
 virtual void vf38();
 virtual void vf3C();
 virtual void vf40();
 virtual void vf44();
 virtual void vf48();
 virtual void vf4C();
 virtual void vf50();
 virtual unsigned char vf54(void*, int*, GASValue*, Value*);
};
struct CallState { int unk0; Value* result; Object* object; char pad[12]; GASEnvironment* env; int count; GASValue* FUN_00983430(unsigned); };
void __fastcall FUN_00980BF0(GASValue*);
GASValue* __fastcall FUN_00983430(CallState*, void*, unsigned);
void __fastcall FUN_00983480(Value*, void*, const Value*);
__forceinline unsigned char perform(Object* obj, void* context, CallState* state, GASValue* local, Value* value, int** str) {
 Dispatch* dispatch = *(Dispatch**)state->object;
 return dispatch->call(state->object, context, state->FUN_00983430(0)->FUN_00983980((int*)str, state->env, -1), local, value);
}
// Evaluates arguments and returns a boolean result.
// FUNCTION: 0x0099B080
void FUN_0099B080(CallState* state) {
 if (state->count >= 2) {
  GASValue local;
  state->FUN_00983430(1)->FUN_00983020(&local, (unsigned)state->env);
  if (local.a) {
   struct { int a, b, c, d; } storage; Value& value = *reinterpret_cast<Value*>(&storage); value.type = 0;
   if (state->count >= 3) ((void (__thiscall *)(Value*, const Value*))FUN_00983480)(&value, (Value*)state->FUN_00983430(2));

   int* str;
   unsigned char result = perform(state->object, &state->env->unk78, state, &local, &value, &str);
   Value* out = state->result;
   out->FUN_00983360();
   out->pad[3] = result;
   out->type = 2;
   RefObj* ref = (RefObj*)str;
   if (--ref->refs == 0) ref->FUN_009802B0();
   if (value.type >= 5) value.FUN_00983360();
  } else {
   Value* out = state->result; out->FUN_00983360(); out->type = 2; out->pad[3] = 0;
  }
  FUN_00980BF0(&local);
 } else {
  Value* out = state->result; out->FUN_00983360(); out->type = 2; out->pad[3] = 0;
 }
}



