#include <math.h>
#pragma pack(push, 4)
struct State {
    unsigned char type;
    char pad1[3];
    State* state;
    int unk8[4];
    int unk18;
    int unk1c;
    unsigned position;
    double FUN_00983A20(int);
    void FUN_00983360();
};
#pragma pack(pop)
char* __fastcall FUN_00983430(State*, void*, unsigned);
// Computes the cosine of an argument and stores it in the result value.
// FUNCTION: 0x00930150
void FUN_00930150(State* self) {
    typedef char* (__thiscall *Lookup)(State*, unsigned);
    double result = cos(((State*)((Lookup)FUN_00983430)(self, 0))->FUN_00983A20(self->unk18));
    State* state = self->state;
    if (state->type >= 5) state->FUN_00983360();
    state->type = 3;
    *(double*)&state->state = result;
}
