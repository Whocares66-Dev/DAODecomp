struct FUN_0091FAC0 { int unk0; unsigned unk4; unsigned f(unsigned value); };
// FUNCTION: 0x0091FAC0
unsigned FUN_0091FAC0::f(unsigned value) {
    if (value > unk4) {
        unk4 = 0;
        return *(volatile unsigned*)&unk4;
    }
    unk4 -= value;
    return unk4;
}
