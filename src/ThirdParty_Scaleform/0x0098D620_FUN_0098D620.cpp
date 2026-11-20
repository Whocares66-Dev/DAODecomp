struct FUN_0098D620 {
    int unk00[8]; int unk20; int unk24;
    void Forward(unsigned, unsigned, unsigned, unsigned);
};
void __fastcall FUN_0098CD20(FUN_0098D620*, int, unsigned, unsigned, unsigned, unsigned, int, int);
// Forwards four arguments and the stored values at +0x24 and +0x20.
// FUNCTION: 0x0098D620
void FUN_0098D620::Forward(unsigned a, unsigned b, unsigned c, unsigned d) {
    FUN_0098CD20(this, a, a, b, c, d, unk24, unk20);
}
