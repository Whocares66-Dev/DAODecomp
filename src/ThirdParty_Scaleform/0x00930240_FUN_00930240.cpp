#include <math.h>
#pragma pack(push, 4)
struct Value {
    unsigned char type;
    char pad[3];
    double number;
    double FUN_00983A20(int);
    void FUN_00983360();
};
struct State {
    int unk0;
    Value* unk4;
    int unk8[4];
    int unk18;
    Value* FUN_00983430(unsigned);
};
#pragma pack(pop)
// Computes the logarithm of the selected argument and stores it in the result.
// FUNCTION: 0x00930240
void FUN_00930240(State* state) {
    double result = log(state->FUN_00983430(0)->FUN_00983A20(state->unk18));
    Value* value = state->unk4;
    if (value->type >= 5) value->FUN_00983360();
    value->type = 3;
    value->number = result;
}
