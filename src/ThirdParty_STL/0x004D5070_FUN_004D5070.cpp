struct Unk004D5070 {
    unsigned unk0, unk4, unk8, unkC;
    Unk004D5070(unsigned a, unsigned b, unsigned c, unsigned d);
};
// Initializes a four-word range and clears it when its bounds are invalid.
// FUNCTION: 0x004D5070
Unk004D5070::Unk004D5070(unsigned a, unsigned b, unsigned c, unsigned d) {
    unk0 = a; unk4 = b; unk8 = c; unkC = d;
    if (!a || !b || !c || !d || c > a + b || c <= a || d > a + b || d <= a) {
        unk0 = 0; unk4 = 0; unk8 = 0; unkC = 0;
    }
}
