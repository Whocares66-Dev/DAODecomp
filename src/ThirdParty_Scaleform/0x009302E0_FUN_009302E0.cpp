#include <math.h>

struct Block;
struct Entry;
#pragma pack(push, 4)
struct Slot {
    unsigned char type;
    double number;
    void FUN_00983360();
};
#pragma pack(pop)
struct State {
    int pad0;
    Slot* slot;
    int pad8[4];
    Block* block;
    Entry* FUN_00983430(unsigned offset);
};
struct Entry {
    double FUN_00983A20(Block* block);
};
// Stores the square root of the value looked up from the state's block into its slot.
// FUNCTION: 0x009302E0
void FUN_009302E0(State* param) {
    double r = sqrt(param->FUN_00983430(0)->FUN_00983A20(param->block));
    Slot* s = param->slot;
    if (s->type >= 5)
        s->FUN_00983360();
    s->type = 3;
    s->number = r;
}
