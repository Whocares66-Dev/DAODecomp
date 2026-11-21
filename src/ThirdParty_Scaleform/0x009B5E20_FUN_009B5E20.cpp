struct RefObj { char pad[12]; int refs; void FUN_009802B0(); };
struct Text { RefObj* ref; };
struct GASValue { unsigned char type; int unk4; int unk8; int unkC; void FUN_00983360(); Text* FUN_00983980(Text*, void*, int, GASValue*); };
struct State { char pad[0x18]; void* context; int count; GASValue* FUN_00983430(unsigned); };
struct Interface { virtual void f0(); virtual void f1(); virtual void f2(); virtual void f3(); virtual void f4(void*, Text*, void*); };
struct Object { char pad[0x10]; Interface iface; };
// Converts each argument to a reference and passes it to the interface.
// FUNCTION: 0x009B5E20
void __fastcall FUN_009B5E20(Object* self, void*, State* args) {
 GASValue value; value.type = 0; Text text;
 State* state = args; bool flag;
 for (int i = 0; i < state->count; ++i) {
  if (value.type >= 5) value.FUN_00983360();
  value.type = 4; value.unk4 = i;
  flag = false;
  self->iface.f4(state->context, value.FUN_00983980(&text, state->context, -1, state->FUN_00983430(i)), &flag);
  RefObj* ref = text.ref; ref->refs += -1; if (ref->refs == 0) ref->FUN_009802B0();
 }
 if (value.type >= 5) value.FUN_00983360();
}

