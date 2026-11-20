struct Value { char type; char pad[3]; char data; void FUN_00983360(); };
struct Ref { char pad[12]; int count; void FUN_009802B0(); };
struct Object { char pad[0x78]; };
struct Interface { virtual void f00(); virtual void f04(); virtual void f08(); virtual void f0c(); virtual void f10(); virtual void f14(); virtual void f18(); virtual void f1c(); virtual void f20(); virtual void f24(); virtual void f28(); virtual void f2c(); virtual void f30(); virtual void f34(); virtual void f38(); virtual void f3c(); virtual void f40(); virtual void f44(); virtual void f48(); virtual void f4c(); virtual void f50(); virtual void f54(); virtual char f58(void*, int); };
struct State {  int unk0; Value* value; Interface* interfacePtr; char pad[12]; Object* object; int count; };
char* __fastcall FUN_00983430(State*, void*, unsigned);
struct Result { int FUN_00983980(Ref**, Object*, int); };
// Reads a value through the state's interface and stores the result.
// FUNCTION: 0x0099B190
void FUN_0099B190(State* state) {
 if (state->count >= 1) {
  char* item = (char*)state->object + 0x78;
  
  Ref* ref;
  char b = state->interfacePtr->f58(item, ((Result*)FUN_00983430(state, &ref, 0))->FUN_00983980(&ref, state->object, -1));
  Value* value = state->value;
  value->FUN_00983360();
  value->data = b;
  value->type = 2;
  Ref* r = ref; r->count--; if (r->count == 0) r->FUN_009802B0();
 } else {
  Value* value = state->value;
  value->FUN_00983360();
  value->type = 2;
  value->data = 0;
 }
}







