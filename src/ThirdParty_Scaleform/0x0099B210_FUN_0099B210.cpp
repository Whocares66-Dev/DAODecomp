#pragma pack(push, 4)
struct RefObj { void* unk0; int unk4, unk8, unkC; void FUN_009802B0(); };
struct GASValue { unsigned char type, flags; short pad; unsigned char data; int unk8, unkC; void FUN_00983360(); void FUN_00983980(RefObj**, void*, int); };
struct State;
struct GASObject { virtual void f0(); virtual void f1(); virtual void f2(); virtual void f3(); virtual void f4(); virtual void f5(); virtual void f6(); virtual void f7(void*, RefObj**, GASValue*); virtual void f8(); virtual void f9(); virtual void f10(); virtual bool f11(void*, RefObj**, int); };
struct State { int unk0; GASValue* result; GASObject* object; int pad[3]; char* block; int count; };
#pragma pack(pop)
char* __fastcall FUN_00983430(State*, void*, unsigned);
// Tests a property and writes the boolean result.
// FUNCTION: 0x0099B210
void FUN_0099B210(State* state) {
 if (state->count >= 1) {
  RefObj* ref;
  ((GASValue* (__thiscall *)(State*, unsigned))FUN_00983430)(state, 0)->FUN_00983980(&ref, state->block, -1);
  RefObj** refp = &ref;
  char* block = state->block + 0x78;
  bool result = state->object->f11(block, refp, 0);
  if (result) {
   GASValue value;
   value.type = 0; value.flags = 0;
   state->object->f7(state->block + 0x78, refp, &value);
   if (value.flags & 1) result = false;
   if (value.type >= 5) value.FUN_00983360();
  }
  GASValue* out = state->result;
  out->FUN_00983360(); out->data = result; out->type = 2;
  RefObj* released = ref;
  if (--released->unkC == 0) released->FUN_009802B0();
 } else {
  GASValue* out = state->result;
  out->FUN_00983360(); out->type = 2; out->data = 0;
 }
}

