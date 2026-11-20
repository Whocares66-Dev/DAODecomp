#include <math.h>
struct Value { double FUN_00983A20(unsigned value); void FUN_00983360(); };
struct State {
 int unk0;
 unsigned char* target;
 int pad8[4];
 unsigned index;
 char* FUN_00983430(unsigned offset);
};
// Calculates atan of a value and stores it in the context's buffer.
// FUNCTION: 0x009300B0
void FUN_009300B0(State* self) {
    double result = atan(((Value*)self->FUN_00983430(0))->FUN_00983A20(self->index));
    unsigned char* target = self->target;
    if (*target >= 5) {
        ((Value*)target)->FUN_00983360();
    }
    *target = 3;
    *(volatile double*)(target + 4) = result;
}
