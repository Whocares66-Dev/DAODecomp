#include <math.h>
#pragma pack(push, 4)
struct Value { unsigned char type; double value; void FUN_00983360(); double FUN_00983A20(void* p); };
struct State { int unk0; Value* value; int pad0[4]; void* unk18; void* FUN_00983430(unsigned zero); };
#pragma pack(pop)
__forceinline double Convert(State* state, void* arg) { return ((Value*)state->FUN_00983430(0))->FUN_00983A20(arg); }
// Stores the absolute value of the converted argument in the result.
// FUNCTION: 0x0092FFD0
void FUN_0092FFD0(State* state) {
    double number = fabs(Convert(state, state->unk18));
    Value* value = state->value;
    if (value->type >= 5) value->FUN_00983360();
    value->type = 3;
    value->value = number;
}
