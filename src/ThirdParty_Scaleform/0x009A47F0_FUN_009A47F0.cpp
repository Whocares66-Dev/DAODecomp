struct ResultObj { unsigned char state; unsigned char pad[3]; unsigned char value;  };
struct StateArg;
struct RefThingCtor { int FUN_00983240(int value); };
struct StateArg { int pad0; ResultObj* output; int owner; int pad1[3]; int value18; int count; RefThingCtor* FUN_00983430(int offset); };
int __cdecl FUN_009A43C0(int value, int owner, int converted);
void __fastcall FUN_00983360(ResultObj* self);
// FUNCTION: 0x009A47F0
void FUN_009A47F0(StateArg* state)
{
    if (state->count >= 1) {
        unsigned char result = (unsigned char)FUN_009A43C0(state->value18, state->owner,
            state->FUN_00983430(0)->FUN_00983240(state->value18));
        ResultObj* out = state->output;
        FUN_00983360(out);
        out->value = result;
        out->state = 2;
    }
}
