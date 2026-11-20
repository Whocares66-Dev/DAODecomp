#include <math.h>
#pragma pack(push, 4)
struct Entry { unsigned char type; char pad[3]; double value; void FUN_00983360(); };
struct State { int pad0; Entry* current; int pad8[4]; int arg; char* FUN_00983430(unsigned); };
struct Value { double FUN_00983A20(int arg); };
#pragma pack(pop)
// Rounds a value up and stores it in the current entry.
// FUNCTION: 0x00930100
void FUN_00930100(State* self) {
    double rounded = ceil(((Value*)self->FUN_00983430(0))->FUN_00983A20(self->arg));
    Entry* current = self->current;
    if (current->type >= 5) current->FUN_00983360();
    current->type = 3;
    current->value = rounded;
}
