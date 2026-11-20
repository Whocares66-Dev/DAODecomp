// Candidate for 0x00930010 FUN_00930010. Check: python tools/daocheck.py <this file>

#include <math.h>

struct Block;
struct Entry;

#pragma pack(push, 4)
// A value slot: a kind byte, then a double at +4 (packed).
struct Slot {
    unsigned char type;
    double number;
    void FUN_00983360();     // called with this in ecx, no stack arguments
};
#pragma pack(pop)

struct State {
    int pad0;
    Slot* slot;          // +4
    int pad8[4];
    Block* block;        // +0x18
    Entry* FUN_00983430(unsigned offset);   // this in ecx, one stack argument
};

// Stand-in for the object that FUN_00983430 returns (its class is not known).
struct Entry {
    double FUN_00983A20(Block* block);      // this in ecx, one stack argument
};

// Stores acos of the value looked up from the state's block into its slot.
// FUNCTION: 0x00930010
void FUN_00930010(State* param) {
    double r = acos(param->FUN_00983430(0)->FUN_00983A20(param->block));
    Slot* s = param->slot;
    if (s->type >= 5)
        s->FUN_00983360();
    s->type = 3;
    s->number = r;
}
