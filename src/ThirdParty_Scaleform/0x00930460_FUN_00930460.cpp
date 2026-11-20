#pragma pack(push, 4)
struct Block;
struct Value { unsigned char type; char pad[3]; double number; void FUN_00983360(); double FUN_00983a20(Block*); };
struct State { int unk0; Value* unk4; int pad[4]; Block* block; Value* FUN_00983430(unsigned); };
#pragma pack(pop)
// Stores the lesser of two numeric values in the result slot.
// FUNCTION: 0x00930460
void FUN_00930460(State* state) {
    double a = state->FUN_00983430(0)->FUN_00983a20(state->block);
    double b = state->FUN_00983430(1)->FUN_00983a20(state->block);
    double result = a < b ? a : b;
    Value* value = state->unk4;
    if (value->type >= 5) value->FUN_00983360();
    value->type = 3;
    value->number = result;
}
