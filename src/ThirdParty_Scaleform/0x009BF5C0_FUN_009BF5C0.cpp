struct State;
struct Arg { int FUN_00983CF0(char*); };
struct Value { void __thiscall FUN_00983360(); char unk0; };
struct Event { int type; char unk4; int unk8; int unkC; };
struct Movie;
struct Handler { virtual void unk0(); virtual void Handle(Movie*, Event*); };
struct Movie { char pad[0xcc]; Handler* unkCC; };
struct State { char* FUN_00983430(unsigned); char pad0[4]; Value* unk4; char pad8[0x10]; char* unk18; int unk1C; };
extern Movie* __fastcall FUN_00930D10(char*);


extern void __cdecl FUN_00933510(char*, const char*, ...);
// Clears the return value and dispatches a mouse show event when a handler is installed.
// FUNCTION: 0x009BF5C0
void FUN_009BF5C0(State* state) {
    Value* value = state->unk4;
    value->FUN_00983360();
    value->unk0 = 0;
    Movie* movie = FUN_00930D10(state->unk18);
    if (movie->unkCC) {
        int result = 0;
        if (state->unk1C >= 1)
            result = ((Arg*)state->FUN_00983430(0))->FUN_00983CF0(state->unk18);
        Event event;
        event.unkC = result;
        event.unk4 = 0;
        event.type = 10;
        event.unk8 = 0;
        movie->unkCC->Handle(movie, &event);
    } else {
        FUN_00933510(state->unk18, "Warning: no user event handler interface is installed; Mouse.show failed.\n");
    }
}


