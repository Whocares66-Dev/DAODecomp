struct GASEnvironment { char pad[0x78]; };
struct RefObj { char pad[12]; int refs; void FUN_009802B0(); };
struct State;
struct GASValue { int a,b; unsigned char c; GASValue* FUN_00983020(GASValue*, unsigned); int* FUN_00983980(int*, GASEnvironment*, int) const; };
#pragma pack(push, 4)
struct Value { unsigned char type; union { unsigned char b; double d; int i; } data; int unkC; void FUN_00983360(); void FUN_00983480(const Value*); };
#pragma pack(pop)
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
struct State { int unk0; Value* result; Object* object; char pad[12]; GASEnvironment* env; int count; GASValue* FUN_00983430(unsigned); };
void __fastcall FUN_00980BF0(GASValue*);
GASValue* __fastcall FUN_00983430(State*, void*, unsigned);
void __fastcall FUN_00983480(Value*, void*, const Value*);
__forceinline unsigned char perform(Object* obj, void* context, State* state, GASValue* local, Value* value, int** str) {
 return state->object->vf54(context, state->FUN_00983430(0)->FUN_00983980((int*)str, state->env, -1), local, value);
}
// Evaluates arguments and returns a boolean result.
// FUNCTION: 0x0099B080
void FUN_0099B080(State* state) {
 if (state->count >= 2) {
  GASValue local;
  state->FUN_00983430(1)->FUN_00983020(&local, (unsigned)state->env);
  if (local.a) {
   Value value; value.type = 0;
   if (state->count >= 3) value.FUN_00983480((Value*)state->FUN_00983430(2));

   int* str;
   unsigned char result = perform(state->object, (char*)state->env + 0x78, state, &local, &value, &str);
   Value* out = state->result;
   out->FUN_00983360();
   out->data.b = result;
   out->type = 2;
   RefObj* ref = (RefObj*)str;
   if (--ref->refs == 0) ref->FUN_009802B0();
   if (value.type >= 5) value.FUN_00983360();
  } else {
   Value* out = state->result; out->FUN_00983360(); out->type = 2; out->data.b = 0;
  }
  FUN_00980BF0(&local);
 } else {
  Value* out = state->result; out->FUN_00983360(); out->type = 2; out->data.b = 0;
 }
}



