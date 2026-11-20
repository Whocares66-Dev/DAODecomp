struct State;
struct Event { int type; char flag; int unk8; int value; };
struct Handler { virtual void f0(); virtual void Handle(void*, Event*); };
struct Movie { char pad[0xcc]; Handler* handler; };
struct Value { int FUN_00983CF0(char*); };
struct State { char pad0[4]; char* result; char pad8[0x10]; char* context; int count; Value* FUN_00983430(unsigned); };
void __fastcall FUN_00983360(char*);
Movie* __fastcall FUN_00930D10(char*);


void __cdecl FUN_00933510(char*, const char*);
// Clears the result and dispatches a mouse hide event when a handler is installed.
// FUNCTION: 0x009BF650
void __cdecl FUN_009BF650(State* state) {
 char* result = state->result;
 FUN_00983360(result);
 *result = 0;
 Movie* movie = FUN_00930D10(state->context);
 if (movie->handler) {
  int value = 0;
  if (state->count >= 1) value = state->FUN_00983430(0)->FUN_00983CF0(state->context);
  Event event;
  event.value = value;
  event.flag = 0;
  event.type = 11;
  event.unk8 = 0;
  movie->handler->Handle(movie, &event);
 } else FUN_00933510(state->context, "Warning: no user event handler interface is installed; Mouse.hide failed.\n");
}

