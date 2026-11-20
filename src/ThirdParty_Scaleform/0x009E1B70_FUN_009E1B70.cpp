#include <intrin.h>
struct State9E1B70 {
    unsigned value00; float value04; unsigned value08[7]; unsigned value24;
    unsigned value28[10]; unsigned value50[8];
    State9E1B70();
};
// Initializes the Scaleform state block with its default limits.
// FUNCTION: 0x009E1B70
State9E1B70::State9E1B70() {
    State9E1B70* p = this;
    p->value04 = 1.0f;
    p->value00 = 0;
    p->value08[0] = 0; p->value08[1] = 0; p->value08[2] = 0; p->value08[3] = 0;
    p->value08[4] = 0; p->value08[5] = 0; p->value08[6] = 0;
    p->value24 = 0x400;
    p->value28[0] = 0; p->value28[1] = 0; p->value28[2] = 0; p->value28[3] = 0;
    p->value28[4] = 0; p->value28[5] = 0;
    _ReadWriteBarrier();
p->value50[0] = 0x7fffffff; p->value50[1] = 0x7fffffff;
    p->value50[2] = 0x80000001; p->value50[3] = 0x80000001;
    p->value50[4] = 0; p->value50[5] = 0; p->value50[6] = 0; p->value50[7] = 0;
    p->value28[6] = 0x7fffffff; p->value28[7] = 0x7fffffff;
    p->value28[8] = 0; p->value28[9] = 0;
}

