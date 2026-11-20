#include <math.h>
struct Entry {
    double FUN_00983A20(int);
    void FUN_00983360();
};
struct State {
    int pad0; Entry* value; int pad8[4]; int block;
    Entry* FUN_00983430(unsigned);
};
// Computes the exponential of an argument and stores it as a numeric value.
// FUNCTION: 0x009301A0
void FUN_009301A0(State* self) {
    double x = exp(self->FUN_00983430(0)->FUN_00983A20(self->block));
    Entry* p = self->value;
    if (*(unsigned char*)p >= 5) p->FUN_00983360();
    *(unsigned char*)p = 3;
    *(double*)((char*)p + 4) = x;
}
