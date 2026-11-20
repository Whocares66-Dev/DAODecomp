#include <string.h>
struct Outer {
    virtual void f0();
    virtual void f1();
    virtual ~Outer();
    int unk4, unk8, unkC, unk10;
    Outer* FUN_00A0D980(Outer*);
};
struct Array {
    Outer* unk0;
    int unk4;
    unsigned unk8;
    void FUN_00A0A120(unsigned);
};
// Removes an element, shifting subsequent values and clearing the last slot.
// FUNCTION: 0x00A0A120
void Array::FUN_00A0A120(unsigned index) {
    Outer* p = unk0 + index;
    while (p != unk0 + unk8 - 1) {
        p->FUN_00A0D980(p + 1);
        ++p;
    }
    --unk8;
    Outer* last = unk0 + unk8;
    if (last) last->~Outer();
    memset(unk0 + unk8, 0, sizeof(Outer));
}



