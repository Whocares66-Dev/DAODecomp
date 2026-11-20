struct Stub9DBE60 {
    int unk0; unsigned unk4, unk8;
    bool Check() const;
    void FUN_009DC3F0(unsigned);
};
struct Entry { int unk0; unsigned short unk4; unsigned short unk6; };
struct FUN_00973DE0_Type {
    Entry *unk0, *unk4;
    int unk8;
    Stub9DBE60 unkC;
    char pad18[0x40];
    unsigned unk58;
    void FUN_009B0550();
    void FUN_009725B0();
};
// Advances the current entry and updates the stream offset.
// FUNCTION: 0x009725B0
void FUN_00973DE0_Type::FUN_009725B0() {
    Entry* p = unk0;
    if (p && p < unk4) {
        if (!unk58) unk58 = p->unk4 >> 12;
        unk0 = ++p;
        if ((p->unk4 & 0xf000) > 0 && unk58 > 0 && !unkC.Check()) {
            unkC.FUN_009DC3F0(unk58);
            unk58 = 0;
        }
        FUN_009B0550();
    }
}

