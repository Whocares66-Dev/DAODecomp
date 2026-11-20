struct S {
    volatile int unk0;
    int unk4;
    volatile int unk8, unkC, unk10;
    int unk14;
    volatile int unk18, unk1C, unk20;
    int pad24[3];
    volatile unsigned char unk30;
    S* FUN_009DC460(int, int, int);
    void FUN_009DC2F0();
};
// Initializes three input fields, resets state, and invokes the setup routine.
// FUNCTION: 0x009DC460
S* S::FUN_009DC460(int p1, int p2, int p3) {
    int x = p1; int y = p2; int z = p3;
    unk0 = x; unk4 = y; unk8 = z;
    unkC = -1; unk10 = 0; unk14 = -1;
    unk18 = 0; unk1C = 0; unk20 = 0;
    unk30 = 0;
    FUN_009DC2F0();
    return this;
}
