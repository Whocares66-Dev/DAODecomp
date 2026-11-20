#include <math.h>
#pragma pack(push, 4)
struct Value {
    unsigned char type;
    char pad[3];
    double number;
    double FUN_00983A20(int* block);
    void FUN_00983360();
};
struct State {
    int unk0;
    Value* unk4;
    int pad8[4];
    int* block;
    Value* FUN_00983430(unsigned offset);
};
#pragma pack(pop)
// Rounds the selected value to the nearest integer and stores it in the result.
// FUNCTION: 0x00930540
void FUN_00930540(State* state) {
    double result = floor(state->FUN_00983430(0)->FUN_00983A20(state->block) + 0.5);
    Value* value = state->unk4;
    if (value->type >= 5) value->FUN_00983360();
    value->type = 3;
    value->number = result;
}
